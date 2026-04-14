#include "kitchenview.h"

#include <QBrush>
#include <QPen>
#include <cmath>
#include <QPainterPath>
#include <QPixmap>
#include <QTransform>
#include <QRandomGenerator>
#include <QResizeEvent>

KitchenView::KitchenView(QWidget *parent)
    : QGraphicsView(parent)
{
    setupScene();
    setupWorld();
    setupTimers();
    setupBowl();
    setupCursors();
    updateCursor();

    setMouseTracking(true);
}

KitchenView::~KitchenView()
{
    delete world;
}

/**
 * @brief setupScene.
 *
 */
void KitchenView::setupScene()
{
    scene = new QGraphicsScene(this);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing, true);
    setFrameShape(QFrame::NoFrame);
    setSceneRect(0, 0, 360, 260);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // Draw background as a scene
    QPixmap background(":/scene.png");
    const QSize targetSize = sceneRect().size().toSize();
    QPixmap scaledBg = background.scaled(
        targetSize,
        Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation
        );
    QGraphicsPixmapItem* bgItem = scene->addPixmap(scaledBg);
    bgItem->setPos(0, 0);
    bgItem->setZValue(-1);  // keep it behind everything else

    //Draw the bowl area
    bowlArea = QRectF(130, 160, 100, 50);
    QPen bowlPen(QColor(90, 65, 45), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    const double centerX = bowlArea.center().x();
    const double bottomY = bowlArea.bottom();
    const double halfWidth = bowlArea.width() * 0.5;
    const double height = bowlArea.height();
    const double a = -height / (halfWidth * halfWidth);
    QPainterPath bowlPath;
    const int segments = 32;
    for (int i = 0; i <= segments; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(segments);
        const double x = bowlArea.left() + t * bowlArea.width();
        const double dx = x - centerX;
        const double y = bottomY + a * dx * dx;
        if (i == 0) {
            bowlPath.moveTo(x, y);
        } else {
            bowlPath.lineTo(x, y);
        }
    }
    scene->addPath(bowlPath, bowlPen);
}

/**
 * @brief drawBackground.
 *
 * @param painter Parameter.
 * @param rect Parameter.
 */
void KitchenView::drawBackground(QPainter *painter, const QRectF &rect)
{
    // Always stretch the image to fill the entire scene rect
    QPixmap bg(":/scene.png");
    painter->drawPixmap(sceneRect().toRect(), bg);
}

/**
 * @brief resizeEvent.
 *
 * @param event Parameter.
 */
void KitchenView::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    fitInView(sceneRect(), Qt::KeepAspectRatioByExpanding);
}

/**
 * @brief setupWorld.
 *
 */
void KitchenView::setupWorld()
{
    world = new b2World(b2Vec2(0.0f, 9.8f));
}

/**
 * @brief setupTimers.
 *
 */
void KitchenView::setupTimers()
{
    physicsTimer = new QTimer(this);
    connect(physicsTimer, &QTimer::timeout, this, &KitchenView::stepPhysics);
    physicsTimer->start(16);

    pourTimer = new QTimer(this);
    connect(pourTimer, &QTimer::timeout, this, &KitchenView::spawnIngredientParticles);
    pourTimer->setInterval(50);
}

/**
 * @brief setupBowl.
 *
 */
void KitchenView::setupBowl()
{
    b2BodyDef bodyDef;
    bodyDef.type = b2_staticBody;

    bowlBody = world->CreateBody(&bodyDef);

    const double centerX = bowlArea.center().x();
    const double bottomY = bowlArea.bottom();
    const double halfWidth = bowlArea.width() * 0.5;
    const double height = bowlArea.height();
    const double a = -height / (halfWidth * halfWidth);

    const int segments = 32;
    QVector<b2Vec2> vertices;
    vertices.reserve(segments + 1);

    for (int i = 0; i <= segments; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(segments);
        const double x = bowlArea.left() + t * bowlArea.width();
        const double dx = x - centerX;
        const double y = bottomY + a * dx * dx;
        vertices.append(sceneToWorld(QPointF(x, y)));
    }

    b2ChainShape chain;
    chain.CreateChain(vertices.constData(), vertices.size());
    bowlBody->CreateFixture(&chain, 0.0f);
}

/**
 * @brief setupCursors.
 *
 */
void KitchenView::setupCursors()
{
    const int cursorSize = 70;
    const double hotXRatio = 0.6;
    const double hotYRatio = 0.0;
    const double pressRotation = 300.0;

    auto buildCursorPair = [cursorSize, hotXRatio, hotYRatio, pressRotation](
                               const QString &resourcePath,
                               QCursor &normal,
                               QCursor &pressed) {
        QPixmap pixmap(resourcePath);
        if (pixmap.isNull()) {
            return;
        }

        QPixmap scaled = pixmap.scaled(
            cursorSize,
            cursorSize,
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            );

        const int hotX = static_cast<int>(scaled.width() * hotXRatio);
        const int hotY = static_cast<int>(scaled.height() * hotYRatio);
        normal = QCursor(scaled, hotX, hotY);

        QTransform rotate;
        rotate.rotate(pressRotation);
        QPixmap rotated = scaled.transformed(rotate, Qt::SmoothTransformation);
        const int rotHotX = static_cast<int>(rotated.width() * 0.30);
        const int rotHotY = static_cast<int>(rotated.height() * 0.20);
        pressed = QCursor(rotated, rotHotX, rotHotY);
    };

    buildCursorPair(":/flour.png", flourCursor, flourCursorPressed);
    buildCursorPair(":/yeast.png", yeastCursor, yeastCursorPressed);
    buildCursorPair(":/butter.png", butterCursor, butterCursorPressed);
    buildCursorPair(":/sugar.png", sugarCursor, sugarCursorPressed);
    buildCursorPair(":/salt.png", saltCursor, saltCursorPressed);
    buildCursorPair(":/water.png", waterCursor, waterCursorPressed);
    buildCursorPair(":/whisk.png", whiskCursor, whiskCursorPressed);

    QPixmap handPixmap(":/hand.png");
    if (!handPixmap.isNull()) {
        QPixmap scaled = handPixmap.scaled(
            cursorSize,
            cursorSize,
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            );
        const int hotX = scaled.width() / 2;
        const int hotY = scaled.height() / 2;
        handCursor = QCursor(scaled, hotX, hotY);
    }
}

/**
 * @brief updateCursor.
 *
 */
void KitchenView::updateCursor()
{
    const QCursor *toolCursor = cursorForTool(currentTool, leftMouseDown);
    if (toolCursor && !toolCursor->pixmap().isNull()) {
        setCursor(*toolCursor);
    } else if (isPourTool(currentTool)) {
        setCursor(Qt::CrossCursor);
    } else if (currentTool == ToolType::Whisk) {
        setCursor(Qt::OpenHandCursor);
    } else if (currentTool == ToolType::None) {
        if (!handCursor.pixmap().isNull()) {
            setCursor(handCursor);
        } else {
            setCursor(Qt::OpenHandCursor);
        }
    } else {
        unsetCursor();
    }
}

/**
 * @brief setCurrentTool.
 *
 * @param tool Parameter.
 */
void KitchenView::setCurrentTool(ToolType tool)
{
    currentTool = tool;
    updateCursor();

    if (!isPourTool(currentTool)) {
        stopPouring();
    }
}

/**
 * @brief pixelsToMeters.
 *
 * @param px Parameter.
 * @return Result.
 */
float KitchenView::pixelsToMeters(float px) const
{
    return px / kPixelsPerMeter;
}

/**
 * @brief metersToPixels.
 *
 * @param m Parameter.
 * @return Result.
 */
float KitchenView::metersToPixels(float m) const
{
    return m * kPixelsPerMeter;
}

/**
 * @brief sceneToWorld.
 *
 * @param p Parameter.
 * @return Result.
 */
b2Vec2 KitchenView::sceneToWorld(const QPointF &p) const
{
    return b2Vec2(
        pixelsToMeters(static_cast<float>(p.x())),
        pixelsToMeters(static_cast<float>(p.y()))
        );
}

/**
 * @brief worldToScene.
 *
 * @param p Parameter.
 * @return Result.
 */
QPointF KitchenView::worldToScene(const b2Vec2 &p) const
{
    return QPointF(
        metersToPixels(p.x),
        metersToPixels(p.y)
        );
}

/**
 * @brief isMouseOverBowl.
 *
 * @param scenePos Parameter.
 * @return Result.
 */
bool KitchenView::isMouseOverBowl(const QPointF &scenePos) const
{
    return true;
}

/**
 * @brief isPourTool.
 *
 * @param tool Parameter.
 * @return Result.
 */
bool KitchenView::isPourTool(ToolType tool) const
{
    switch (tool) {
    case ToolType::Flour:
    case ToolType::Yeast:
    case ToolType::Butter:
    case ToolType::Sugar:
    case ToolType::Salt:
    case ToolType::Water:
        return true;
    case ToolType::Whisk:
    case ToolType::None:
        return false;
    }
    return false;
}

/**
 * @brief ingredientColor.
 *
 * @param tool Parameter.
 * @return Result.
 */
QColor KitchenView::ingredientColor(ToolType tool) const
{
    switch (tool) {
    case ToolType::Flour:
        return QColor(248, 248, 240);
    case ToolType::Yeast:
        return QColor(150, 105, 70);
    case ToolType::Butter:
        return QColor(245, 220, 110);
    case ToolType::Sugar:
        return QColor(250, 250, 250);
    case ToolType::Salt:
        return QColor(255, 255, 255);
    case ToolType::Water:
        return QColor(120, 170, 255);
    case ToolType::Whisk:
    case ToolType::None:
        return QColor(248, 248, 240);
    }
    return QColor(248, 248, 240);
}

const QCursor *KitchenView::cursorForTool(ToolType tool, bool pressed) const
{
    switch (tool) {
    case ToolType::Flour:
        return pressed ? &flourCursorPressed : &flourCursor;
    case ToolType::Yeast:
        return pressed ? &yeastCursorPressed : &yeastCursor;
    case ToolType::Butter:
        return pressed ? &butterCursorPressed : &butterCursor;
    case ToolType::Sugar:
        return pressed ? &sugarCursorPressed : &sugarCursor;
    case ToolType::Salt:
        return pressed ? &saltCursorPressed : &saltCursor;
    case ToolType::Water:
        return pressed ? &waterCursorPressed : &waterCursor;
    case ToolType::Whisk:
        return pressed ? &whiskCursorPressed : &whiskCursor;
    case ToolType::None:
        return nullptr;
    }
    return nullptr;
}

/**
 * @brief startPouring.
 *
 */
void KitchenView::startPouring()
{
    if (isPouring) {
        return;
    }

    if (!isPourTool(currentTool)) {
        return;
    }

    if (!isMouseOverBowl(lastMouseScenePos)) {
        return;
    }

    isPouring = true;
    pourTimer->start();
}

/**
 * @brief stopPouring.
 *
 */
void KitchenView::stopPouring()
{
    isPouring = false;
    pourTimer->stop();
}

/**
 * @brief mousePressEvent.
 *
 * @param event Parameter.
 */
void KitchenView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        leftMouseDown = true;
        lastMouseScenePos = mapToScene(event->pos());

        const QCursor *pressedCursor = cursorForTool(currentTool, true);
        if (pressedCursor && !pressedCursor->pixmap().isNull()) {
            setCursor(*pressedCursor);
        }

        if (isPourTool(currentTool) && isMouseOverBowl(lastMouseScenePos)) {
            startPouring();
        }
    }

    QGraphicsView::mousePressEvent(event);
}

/**
 * @brief mouseMoveEvent.
 *
 * @param event Parameter.
 */
void KitchenView::mouseMoveEvent(QMouseEvent *event)
{
    lastMouseScenePos = mapToScene(event->pos());

    if (leftMouseDown && isPourTool(currentTool)) {
        if (isMouseOverBowl(lastMouseScenePos)) {
            startPouring();
        } else {
            stopPouring();
        }
    }

    QGraphicsView::mouseMoveEvent(event);
}

/**
 * @brief mouseReleaseEvent.
 *
 * @param event Parameter.
 */
void KitchenView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        leftMouseDown = false;
        stopPouring();
        updateCursor();
    }

    QGraphicsView::mouseReleaseEvent(event);
}

/**
 * @brief spawnIngredientParticles.
 *
 */
void KitchenView::spawnIngredientParticles()
{
    if (!isPouring || !isPourTool(currentTool)) {
        return;
    }

    if (!isMouseOverBowl(lastMouseScenePos)) {
        stopPouring();
        return;
    }

    const QPointF sourcePos = lastMouseScenePos;

    const double xJitter = QRandomGenerator::global()->generateDouble() * 1.6 - 0.8;
    const double yJitter = QRandomGenerator::global()->generateDouble() * 1.2 - 0.6;

    QPointF spawnPos = sourcePos;
    spawnPos.rx() += xJitter;
    spawnPos.ry() += yJitter;

    createIngredientParticle(spawnPos, ingredientColor(currentTool));
}
/**
 * @brief createIngredientParticle.
 *
 * @param scenePos Parameter.
 * @param color Parameter.
 */
void KitchenView::createIngredientParticle(const QPointF &scenePos, const QColor &color)
{
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = sceneToWorld(scenePos);
    bodyDef.linearDamping = 2.2f;
    bodyDef.angularDamping = 1.6f;

    b2Body *body = world->CreateBody(&bodyDef);

    b2CircleShape shape;
    const float radiusPx = 1.0f;
    shape.m_radius = pixelsToMeters(radiusPx);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 0.2f;
    fixtureDef.friction = 0.8f;
    fixtureDef.restitution = 0.0f;
    body->CreateFixture(&fixtureDef);

    const float horizontalImpulse =
        static_cast<float>(QRandomGenerator::global()->generateDouble() * 0.0016 - 0.0008);

    body->ApplyLinearImpulse(b2Vec2(horizontalImpulse, 0.0f), body->GetWorldCenter(), true);

    auto *item = scene->addEllipse(-radiusPx, -radiusPx,
                                   radiusPx * 2.0f, radiusPx * 2.0f,
                                   QPen(Qt::NoPen),
                                   QBrush(color));

    item->setPos(scenePos);
    particleItems.insert(body, item);

    particleQueue.enqueue(body); // Add particle to the back of Queue

    if (particleQueue.size() > MAX_PARTICLES) {
        b2Body* oldestBody = particleQueue.dequeue(); // Get the oldest one

        // Check if it still exists in our map (in case it fell off screen and was already deleted)
        if (particleItems.contains(oldestBody)) {
            QGraphicsEllipseItem *oldItem = particleItems.take(oldestBody);
            scene->removeItem(oldItem);
            delete oldItem;
            world->DestroyBody(oldestBody);
        }
    }
}
/**
 * @brief stepPhysics.
 *
 */
void KitchenView::stepPhysics()
{
    if (!world) {
        return;
    }

    applyMixingForces();
    world->Step(kTimeStep, kVelocityIterations, kPositionIterations);
    syncGraphics();
    cleanupParticles();
}

/**
 * @brief applyMixingForces.
 *
 */
void KitchenView::applyMixingForces()
{
    if (particleItems.isEmpty()) {
        return;
    }

    if (currentTool != ToolType::Whisk || !leftMouseDown) {
        return;
    }

    const double centerX = bowlArea.center().x();
    const double bottomY = bowlArea.bottom();
    const double halfWidth = bowlArea.width() * 0.5;
    const double height = bowlArea.height();
    const double a = -height / (halfWidth * halfWidth);

    const QPointF mixCenter = lastMouseScenePos;
    if (!bowlArea.contains(mixCenter)) {
        return;
    }

    const float forceStrength = 0.01f;

    for (auto it = particleItems.begin(); it != particleItems.end(); ++it) {
        b2Body *body = it.key();
        const QPointF pos = worldToScene(body->GetPosition());

        if (!bowlArea.contains(pos)) {
            continue;
        }

        const QPointF radial = pos - mixCenter;
        const double distSq = radial.x() * radial.x() + radial.y() * radial.y();
        if (distSq < 4.0) {
            continue;
        }

        const double invLen = 1.0 / std::sqrt(distSq);
        const QPointF tangent(-radial.y() * invLen, radial.x() * invLen);
        const QPointF forceScene = tangent * forceStrength * 60.0;

        body->ApplyForceToCenter(
            b2Vec2(
                pixelsToMeters(static_cast<float>(forceScene.x())),
                pixelsToMeters(static_cast<float>(forceScene.y()))
                ),
            true
            );
    }
}

/**
 * @brief syncGraphics.
 *
 */
void KitchenView::syncGraphics()
{
    for (auto it = particleItems.begin(); it != particleItems.end(); ++it) {
        b2Body *body = it.key();
        QGraphicsEllipseItem *item = it.value();
        item->setPos(worldToScene(body->GetPosition()));
    }
}

/**
 * @brief cleanupParticles.
 *
 */
void KitchenView::cleanupParticles()
{
    QList<b2Body *> deadBodies;

    for (auto it = particleItems.begin(); it != particleItems.end(); ++it) {
        const QPointF pos = worldToScene(it.key()->GetPosition());

        if (pos.y() > sceneRect().bottom() + 200.0 ||
            pos.x() < sceneRect().left() - 200.0 ||
            pos.x() > sceneRect().right() + 200.0) {
            deadBodies.append(it.key());
        }
    }

    for (b2Body *body : deadBodies) {
        QGraphicsEllipseItem *item = particleItems.take(body);
        if (item) {
            scene->removeItem(item);
            delete item;
        }
        world->DestroyBody(body);
    }
}
