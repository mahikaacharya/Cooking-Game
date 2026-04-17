#include "kitchenview.h"

#include <QBrush>
#include <QPen>
#include <cmath>
#include <QPainterPath>
#include <QPixmap>
#include <QTransform>
#include <QRandomGenerator>
#include <QResizeEvent>
#include <QPainter>
#include <QtMath>
#include <algorithm>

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
    backgroundItem = scene->addPixmap(scaledBg);
    backgroundItem->setPos(0, 0);
    backgroundItem->setZValue(-10);  // Keep it behind everything else.

    // Place the bowl sprite in the scene.
    QPixmap bowlPixmap(":/bowl.png");
    if (!bowlPixmap.isNull()) {
        const int targetBowlWidth = static_cast<int>(sceneRect().width() * 0.62 * 0.5);
        QPixmap scaledBowl = bowlPixmap.scaled(
            targetBowlWidth,
            targetBowlWidth,
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            );

        const qreal bowlRaisePx = 40.0;
        const QPointF bowlPos(
            (sceneRect().width() - scaledBowl.width()) * 0.5,
            sceneRect().bottom() - scaledBowl.height() - 5.0 - bowlRaisePx
            );

        bowlItem = scene->addPixmap(scaledBowl);
        bowlItem->setPos(bowlPos);
        bowlItem->setZValue(-2);

        //Bowl area
        bowlArea = QRectF(115, 155, 125, 40);
    }
}

/**
 * @brief drawBackground.
 *
 * @param painter Parameter.
 * @param rect Parameter.
 */
void KitchenView::drawBackground(QPainter *painter, const QRectF &rect)
{
    Q_UNUSED(rect);

    // Always stretch the image to fill the entire scene rect
    QPixmap bg(":/scene.png");
    painter->drawPixmap(sceneRect().toRect(), bg);
}

void KitchenView::drawForeground(QPainter *painter, const QRectF &rect)
{
    Q_UNUSED(rect);
    renderFluid(painter);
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

    bowlUpdateTimer = new QTimer(this);
    connect(bowlUpdateTimer, &QTimer::timeout, this, [this]() {
        // 1. Get the raw particle counts from the physics world
        QMap<ToolType, int> counts = getBowlContents();

        // 2. Create the weight map with String keys for the Logic Engine
        QMap<QString, float> weights;

        // --- MAPPING BLOCK: Enum -> String ---
        // Basics & Bread
        weights["Flour"]          = static_cast<float>(counts[ToolType::Flour]);
        weights["Water"]          = static_cast<float>(counts[ToolType::Water]);
        weights["Yeast"]          = static_cast<float>(counts[ToolType::Yeast]);
        weights["Salt"]           = static_cast<float>(counts[ToolType::Salt]);
        weights["Sugar"]          = static_cast<float>(counts[ToolType::Sugar]);
        weights["Butter"]         = static_cast<float>(counts[ToolType::Butter]);
        weights["Eggs"]           = static_cast<float>(counts[ToolType::Egg]);
        weights["Cream Cheese"]   = static_cast<float>(counts[ToolType::CreamCheese]);
        weights["Vanilla Extract"] = static_cast<float>(counts[ToolType::Vanilla]);
        weights["Vinegar"]   = static_cast<float>(counts[ToolType::Vinegar]);
        weights["Oil"]            = static_cast<float>(counts[ToolType::Oil]);
        weights["Mustard"]        = static_cast<float>(counts[ToolType::Mustard]);
        weights["Cream"]          = static_cast<float>(counts[ToolType::Cream]);

        // 3. Emit the completed data package
        emit bowlWeightsChanged(weights);
    });
    bowlUpdateTimer->start(500); // Update twice per second for smoothness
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
    const int handCursorSize = static_cast<int>(cursorSize * (2.0 / 3.0) + 0.5);
    const double hotXRatio = 0.6;
    const double hotYRatio = 0.0;
    const double pressRotation = 300.0;

    auto buildCursorPair = [hotXRatio, hotYRatio, pressRotation](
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
    buildCursorPair(":/cream.png", creamCursor, creamCursorPressed);
    buildCursorPair(":/creamcheese.png", creamCheeseCursor, creamCheeseCursorPressed);
    buildCursorPair(":/eggs.png", eggCursor, eggCursorPressed);
    buildCursorPair(":/mustard.png", mustardCursor, mustardCursorPressed);
    buildCursorPair(":/oil.png", oilCursor, oilCursorPressed);
    buildCursorPair(":/vinegar.png", vinegarCursor, vinegarCursorPressed);
    buildCursorPair(":/vanilla.png", vanillaCursor, vanillaCursorPressed);
    buildCursorPair(":/whisk.png", whiskCursor, whiskCursorPressed);

    QPixmap handPixmap(":/hand.png");
    if (!handPixmap.isNull()) {
        QPixmap scaled = handPixmap.scaled(
            handCursorSize,
            handCursorSize,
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
    mixingPathActive = false;
    mixOrbitPhase = 0.0;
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
     Q_UNUSED(scenePos);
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
    case ToolType::Cream:
    case ToolType::CreamCheese:
    case ToolType::Egg:
    case ToolType::Mustard:
    case ToolType::Oil:
    case ToolType::Vinegar:
    case ToolType::Vanilla:
        return true;
    case ToolType::Whisk:
    case ToolType::None:
        return false;
    }
    return false;
}

/**
 * @brief isFluidTool.
 *
 * @param tool Parameter.
 * @return Result.
 */
bool KitchenView::isFluidTool(ToolType tool) const
{
    switch (tool) {
    case ToolType::Water:
    case ToolType::Egg:
    case ToolType::Mustard:
    case ToolType::Oil:
    case ToolType::Vinegar:
    case ToolType::Vanilla:
        return true;
    case ToolType::None:
    case ToolType::Flour:
    case ToolType::Yeast:
    case ToolType::Butter:
    case ToolType::Sugar:
    case ToolType::Salt:
    case ToolType::Cream:
    case ToolType::CreamCheese:
    case ToolType::Whisk:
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
        return QColor(0, 102, 204);
    case ToolType::Cream:
        return QColor(247, 240, 222);
    case ToolType::CreamCheese:
        return QColor(242, 234, 214);
    case ToolType::Egg:
        return QColor(236, 192, 68);
    case ToolType::Mustard:
        return QColor(185, 148, 68);
    case ToolType::Oil:
        return QColor(244, 226, 140);
    case ToolType::Vinegar:
        return QColor(238, 221, 146);
    case ToolType::Vanilla:
        return QColor(139, 69, 19);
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
    case ToolType::Cream:
        return pressed ? &creamCursorPressed : &creamCursor;
    case ToolType::CreamCheese:
        return pressed ? &creamCheeseCursorPressed : &creamCheeseCursor;
    case ToolType::Egg:
        return pressed ? &eggCursorPressed : &eggCursor;
    case ToolType::Mustard:
        return pressed ? &mustardCursorPressed : &mustardCursor;
    case ToolType::Oil:
        return pressed ? &oilCursorPressed : &oilCursor;
    case ToolType::Vinegar:
        return pressed ? &vinegarCursorPressed : &vinegarCursor;
    case ToolType::Vanilla:
        return pressed ? &vanillaCursorPressed : &vanillaCursor;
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
        previousMixMouseScenePos = lastMouseScenePos;
        lastMixForceCenter = lastMouseScenePos;
        mixingPathActive = false;
        mixOrbitPhase = 0.0;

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
    previousMixMouseScenePos = lastMouseScenePos;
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
        mixingPathActive = false;
        mixOrbitPhase = 0.0;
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

    createIngredientParticle(spawnPos, ingredientColor(currentTool), currentTool);
}
/**
 * @brief createIngredientParticle.
 *
 * @param scenePos Parameter.
 * @param color Parameter.
 */
void KitchenView::createIngredientParticle(const QPointF &scenePos, const QColor &color, ToolType sourceTool)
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

    particleColors.insert(body, color);
    particleTypes.insert(body, sourceTool);

    if (isFluidTool(sourceTool)) {
        fluidParticles.insert(body);
    } else {
        auto *item = scene->addEllipse(-radiusPx, -radiusPx,
                                       radiusPx * 2.0f, radiusPx * 2.0f,
                                       QPen(Qt::NoPen),
                                       QBrush(color));

        item->setPos(scenePos);
        ParticleData pData;
        pData.visualItem = item;
        pData.ingredientType = sourceTool;

        particleItems.insert(body, pData);
    }

    particleQueue.enqueue(body); // Add particle to the back of Queue

    if (particleQueue.size() > MAX_PARTICLES) {
        b2Body* oldestBody = particleQueue.dequeue(); // Get the oldest one

        bool bodyTracked = false;
        // Check if it still exists in our maps in case it fell off screen and was already deleted
        if (particleItems.contains(oldestBody)) {
            KitchenView::ParticleData oldItem = particleItems.take(oldestBody);
            scene->removeItem(oldItem.visualItem);
            delete oldItem.visualItem;
            bodyTracked = true;
        }
        if (fluidParticles.contains(oldestBody)) {
            fluidParticles.remove(oldestBody);
            bodyTracked = true;
        }
        if (particleColors.contains(oldestBody)) {
            particleColors.remove(oldestBody);
            bodyTracked = true;
        }
        if (particleTypes.contains(oldestBody)) {
            particleTypes.remove(oldestBody);
            bodyTracked = true;
        }
        if (bodyTracked) {
            world->DestroyBody(oldestBody);
        }
    }
}

/**
 * @brief Advances the physics simulation by one time step.
 * This method handles the core update loop: applying user-driven forces,
 * stepping the Box2D world, synchronizing the visual sprites with the
 * physical bodies, and cleaning up out-of-bounds particles.
 */
void KitchenView::stepPhysics()
{
    if (!world) {
        return;
    }

    // Apply whisking forces based on user interaction
    applyMixingForces();

    // Step the physics world (standard Box2D update)
    world->Step(kTimeStep, kVelocityIterations, kPositionIterations);

    // Update visual QGraphicsItem positions to match Box2D body positions
    syncGraphics();

    // Remove particles that have fallen out of the scene
    cleanupParticles();

    // Trigger a repaint of the viewport for fluid rendering
    viewport()->update();
}

/**
 * @brief Calculates and applies procedural whisking forces to particles in the bowl.
 * * This function creates a whisk motion that apply near the mouse position.
 * It applies three types of forces to nearby particles:
 * 1. Tangential: Creates a spinning motion.
 * 2. Inward: Pulls particles toward the center of the bowl.
 * 3. Sweep: Pushes particles in the direction the whisk is moving.
 */
void KitchenView::applyMixingForces()
{
    // Optimization: Skip if there are no particles to move
    if (particleColors.isEmpty()) {
        return;
    }

    // Only apply forces if the whisk tool is active and the mouse is held down
    if (currentTool != ToolType::Whisk || !leftMouseDown) {
        mixingPathActive = false;
        return;
    }

    // Ensure the mouse is actually within the bowl region
    if (!bowlArea.contains(lastMouseScenePos)) {
        mixingPathActive = false;
        return;
    }

    // Define the boundaries for the mixing logic
    const QRectF activeArea = bowlArea.adjusted(10.0, 6.0, -10.0, -8.0);
    const QPointF bowlCenter = activeArea.center();

    // Clamp mouse positions to stay within the active mixing zone
    const QPointF clampedMouse(
        std::clamp(lastMouseScenePos.x(), activeArea.left(), activeArea.right()),
        std::clamp(lastMouseScenePos.y(), activeArea.top(), activeArea.bottom())
        );
    const QPointF clampedPreviousMouse(
        std::clamp(previousMixMouseScenePos.x(), activeArea.left(), activeArea.right()),
        std::clamp(previousMixMouseScenePos.y(), activeArea.top(), activeArea.bottom())
        );

    // Initialize tracking variables if the mixing stroke just started
    if (!mixingPathActive) {
        previousMixMouseScenePos = clampedMouse;
        lastMixForceCenter = clampedMouse;
        mixingPathActive = true;
    }

    // Increase rotation speed of the virtual whisk based on mouse movement speed
    const double mouseTravel = QLineF(clampedPreviousMouse, clampedMouse).length();
    mixOrbitPhase += 0.28 + std::min(mouseTravel * 0.02, 0.22);

    // Calculate the mix center
    // mouseBias allows the user to drag the center; orbitOffset adds a procedural figure-8 motion
    const QPointF mouseBias = (clampedMouse - bowlCenter) * 0.35;
    const QPointF orbitOffset(
        std::cos(mixOrbitPhase) * activeArea.width() * 0.18,
        std::sin(mixOrbitPhase * 1.35) * activeArea.height() * 0.20
        );

    QPointF mixCenter = bowlCenter + mouseBias + orbitOffset;
    mixCenter.setX(std::clamp(mixCenter.x(), activeArea.left(), activeArea.right()));
    mixCenter.setY(std::clamp(mixCenter.y(), activeArea.top(), activeArea.bottom()));

    // Calculate the movement vector of the whisk head
    QPointF sweepVelocity = mixCenter - lastMixForceCenter;
    lastMixForceCenter = mixCenter;
    previousMixMouseScenePos = clampedMouse;

    const double sweepSpeed = std::hypot(sweepVelocity.x(), sweepVelocity.y());
    QPointF sweepDirection(0.0, 0.0);
    if (sweepSpeed > 0.001) {
        sweepDirection = sweepVelocity / sweepSpeed;
    }

    // Strength constants for the three components of the whisking force
    const float tangentialStrength = 0.0095f;
    const float inwardStrength = 0.0038f;
    const float sweepStrength = 0.0055f;
    const double whiskReach = activeArea.width() * 0.48; // How far the whisk effect reaches

    // Iterate through all particles and apply forces based on their distance to the mixCenter
    for (auto it = particleColors.cbegin(); it != particleColors.cend(); ++it) {
        b2Body *body = it.key();
        const QPointF pos = worldToScene(body->GetPosition());

        // Skip particles that aren't currently in the bowl's active area
        if (!activeArea.contains(pos)) {
            continue;
        }

        const QPointF radial = pos - mixCenter;
        const double distSq = radial.x() * radial.x() + radial.y() * radial.y();

        // Skip particles exactly at the center to avoid division by zero/extreme forces
        if (distSq < 4.0) {
            continue;
        }

        const double dist = std::sqrt(distSq);
        const double invLen = 1.0 / dist;

        // Tangent vector: Perpendicular to the radius (creates spin)
        const QPointF tangent(-radial.y() * invLen, radial.x() * invLen);

        // Inward vector: Points toward the bowl center (prevents spill)
        const QPointF inward = (bowlCenter - pos) * (1.0 / std::max(QLineF(pos, bowlCenter).length(), 1.0));

        // Calculate falloff: particles further from the whisk feel less force
        const double whiskInfluence = std::clamp(1.0 - dist / whiskReach, 0.18, 1.0);

        // Combine all force components (60.0 is a scaling factor for the physics engine)
        const QPointF forceScene =
            tangent * tangentialStrength * whiskInfluence * 60.0 +
            inward * inwardStrength * whiskInfluence * 60.0 +
            sweepDirection * sweepStrength * whiskInfluence * 60.0;

        // Apply the calculated force to the Box2D body (converted from pixels to meters)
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
        QGraphicsItem *item = it.value().visualItem;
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

    for (auto it = particleColors.cbegin(); it != particleColors.cend(); ++it) {
        const QPointF pos = worldToScene(it.key()->GetPosition());

        if (pos.y() > sceneRect().bottom() + 200.0 ||
            pos.x() < sceneRect().left() - 200.0 ||
            pos.x() > sceneRect().right() + 200.0) {
            deadBodies.append(it.key());
        }
    }

    for (b2Body *body : std::as_const(deadBodies)) {
        if (QGraphicsItem *item = particleItems.take(body).visualItem) {
            scene->removeItem(item);
            delete item;
        }
        fluidParticles.remove(body);
        particleColors.remove(body);
        particleTypes.remove(body);
        world->DestroyBody(body);
    }
}

/**
 * @brief ensureFluidBuffers.
 *
 */
void KitchenView::ensureFluidBuffers()
{
    const QSize targetSize = sceneRect().toAlignedRect().size();
    if (targetSize.isEmpty()) {
        return;
    }

    if (fieldSize == targetSize && fluidSurface.size() == targetSize) {
        return;
    }

    fieldSize = targetSize;
    const int pixelCount = fieldSize.width() * fieldSize.height();

    fluidSurface = QImage(fieldSize, QImage::Format_ARGB32);
    fluidSurface.fill(Qt::transparent);

    fieldAlpha.resize(pixelCount);
    fieldRed.resize(pixelCount);
    fieldGreen.resize(pixelCount);
    fieldBlue.resize(pixelCount);
}

/**
 * @brief stampFluidParticle.
 *
 * @param centerPx Parameter.
 * @param radiusPx Parameter.
 * @param color Parameter.
 */
void KitchenView::stampFluidParticle(const QPointF &centerPx, float radiusPx, const QColor &color)
{
    if (fieldSize.isEmpty() || radiusPx <= 0.0f) {
        return;
    }

    const float influenceRadius = radiusPx * 2.4f;
    const float influenceRadiusSq = influenceRadius * influenceRadius;
    const float baseRadiusSq = radiusPx * radiusPx;

    const int minX = std::max(0, static_cast<int>(std::floor(centerPx.x() - influenceRadius)));
    const int maxX = std::min(fieldSize.width() - 1, static_cast<int>(std::ceil(centerPx.x() + influenceRadius)));
    const int minY = std::max(0, static_cast<int>(std::floor(centerPx.y() - influenceRadius)));
    const int maxY = std::min(fieldSize.height() - 1, static_cast<int>(std::ceil(centerPx.y() + influenceRadius)));

    if (minX > maxX || minY > maxY) {
        return;
    }

    for (int y = minY; y <= maxY; ++y) {
        const float dy = static_cast<float>(y) + 0.5f - static_cast<float>(centerPx.y());
        for (int x = minX; x <= maxX; ++x) {
            const float dx = static_cast<float>(x) + 0.5f - static_cast<float>(centerPx.x());
            const float distSq = dx * dx + dy * dy;
            if (distSq > influenceRadiusSq) {
                continue;
            }

            // Metaball-like falloff
            const float contribution = baseRadiusSq / (distSq + baseRadiusSq * 0.35f);
            const int idx = y * fieldSize.width() + x;
            fieldAlpha[idx] += contribution;
            fieldRed[idx] += contribution * static_cast<float>(color.red());
            fieldGreen[idx] += contribution * static_cast<float>(color.green());
            fieldBlue[idx] += contribution * static_cast<float>(color.blue());
        }
    }
}

/**
 * @brief renderFluid.
 *
 * @param painter Parameter.
 */
void KitchenView::renderFluid(QPainter *painter)
{
    if (fluidParticles.isEmpty()) {
        return;
    }
    ensureFluidBuffers();
    if (fieldSize.isEmpty()) {
        return;
    }

    std::fill(fieldAlpha.begin(), fieldAlpha.end(), 0.0f);
    std::fill(fieldRed.begin(), fieldRed.end(), 0.0f);
    std::fill(fieldGreen.begin(), fieldGreen.end(), 0.0f);
    std::fill(fieldBlue.begin(), fieldBlue.end(), 0.0f);
    fluidSurface.fill(Qt::transparent);

    const float metaballRadiusPx = 8.6f* 0.2f;

    for (b2Body *body : std::as_const(fluidParticles)) {
        if (!particleColors.contains(body)) {
            continue;
        }
        const QPointF pos = worldToScene(body->GetPosition());
        stampFluidParticle(pos, metaballRadiusPx, particleColors.value(body));
    }

    const int width = fieldSize.width();
    const int height = fieldSize.height();

    // fieldAlpha is always >= minThreshold below this, safe to divide
    const float minThreshold = 1.15f;
    const float maxThreshold = 2.35f;

    for (int y = 1; y < height - 1; ++y) {
        QRgb *row = reinterpret_cast<QRgb *>(fluidSurface.scanLine(y));
        for (int x = 1; x < width - 1; ++x) {
            const int idx = y * width + x;
            const float strength = fieldAlpha[idx];
            if (strength < minThreshold) {
                continue;
            }

            const float normalizedStrength =
                qBound(0.0f, (strength - minThreshold) / (maxThreshold - minThreshold), 1.0f);

            // Weighted average colour for this field cell
            float r = fieldRed[idx] / strength;
            float g = fieldGreen[idx] / strength;
            float b = fieldBlue[idx] / strength;

            // Central-difference gradient for cheap specular shading
            const float gx = fieldAlpha[idx + 1]     - fieldAlpha[idx - 1];
            const float gy = fieldAlpha[idx + width]  - fieldAlpha[idx - width];

            //Clamp shade to [0, 1] so r/g/b stay in [0, 255] before the cast,
            // preventing silent luminance clipping from shade values above 1.0
            const float shade = qBound(0.68f, 0.95f + (-gx * 0.13f - gy * 0.24f), 1.0f);
            r *= shade;
            g *= shade;
            b *= shade;

            const int alpha = qBound(0, static_cast<int>(85.0f + normalizedStrength * 135.0f), 255);
            row[x] = qRgba(
                qBound(0, static_cast<int>(r), 255),
                qBound(0, static_cast<int>(g), 255),
                qBound(0, static_cast<int>(b), 255),
                alpha
                );
        }
    }

    painter->drawImage(QPoint(0, 0), fluidSurface);
}

// Calculates the particles of each ingredient inside the bowl.
// Then emits a [key, value] where the key is the ingredient string,
// and the value is the amount of that ingredient inside the bowl.
QMap<KitchenView::ToolType, int> KitchenView::getBowlContents()
{
    QMap<ToolType, int> accumulator;

    // Initialize the scorecard so everything exists with 0
    accumulator[ToolType::Flour] = 0;
    accumulator[ToolType::Water] = 0;
    accumulator[ToolType::Butter] = 0;
    accumulator[ToolType::Salt] = 0;
    accumulator[ToolType::Sugar] = 0;
    accumulator[ToolType::Yeast] = 0;
    accumulator[ToolType::Cream] = 0;
    accumulator[ToolType::CreamCheese] = 0;
    accumulator[ToolType::Egg] = 0;
    accumulator[ToolType::Mustard] = 0;
    accumulator[ToolType::Oil] = 0;
    accumulator[ToolType::Vinegar] = 0;
    accumulator[ToolType::Vanilla] = 0;

    // Make sure this is slightly smaller than bowl graphic
    // so it doesn't count things falling outside
    QRectF measuringZone(0, 0, 360, 260); // Adjust these to fit inside bowlArea

    // Loop through every particle in the simulation
    for (auto it = particleTypes.cbegin(); it != particleTypes.cend(); ++it) {
        b2Body* body = it.key();
        ToolType type = it.value();

        // Where it is on the screen
        const QPointF screenPos = worldToScene(body->GetPosition());

        // If it's inside the measuring zone, add to the count
        if (measuringZone.contains(screenPos)) {
            // Add 10 grams for that particle directly to the enum key
            accumulator[type] += 10;
        }
    }

    return accumulator;
}


// Destroys all active ingredient particles
void KitchenView::clearSimulation()
{
    // Destroy all Box2D bodies and Qt visuals safely
    for (auto it = particleTypes.cbegin(); it != particleTypes.cend(); ++it) {
        b2Body* body = it.key();

        // If it has a solid Qt graphic, remove and delete it
        if (particleItems.contains(body)) {
            QGraphicsItem* item = particleItems.take(body).visualItem;
            if (item) {
                scene->removeItem(item);
                delete item;
            }
        }

        // Destroy the actual physics body
        world->DestroyBody(body);
    }

    // Wipe the memory trackers clean
    particleItems.clear();
    particleTypes.clear();
    particleColors.clear();
    fluidParticles.clear();
    particleQueue.clear();

    // Flush the fluid buffers so the screen immediately updates
    if (!fieldSize.isEmpty()) {
        std::fill(fieldAlpha.begin(), fieldAlpha.end(), 0.0f);
        std::fill(fieldRed.begin(), fieldRed.end(), 0.0f);
        std::fill(fieldGreen.begin(), fieldGreen.end(), 0.0f);
        std::fill(fieldBlue.begin(), fieldBlue.end(), 0.0f);
        fluidSurface.fill(Qt::transparent);
    }

    viewport()->update();
}
