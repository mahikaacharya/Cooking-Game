#include "kitchenview.h"

#include <QBrush>
#include <QPen>
#include <cmath>
#include <QPainterPath>
#include <QRandomGenerator>
#include <QResizeEvent>

KitchenView::KitchenView(QWidget *parent)
    : QGraphicsView(parent)
{
    setupScene();
    setupWorld();
    setupTimers();
    setupBowl();
    updateCursor();

    setMouseTracking(true);
}

KitchenView::~KitchenView()
{
    delete m_world;
}

void KitchenView::setupScene()
{
    m_scene = new QGraphicsScene(this);
    setScene(m_scene);

    setRenderHint(QPainter::Antialiasing, true);
    setFrameShape(QFrame::NoFrame);
    setBackgroundBrush(QColor(252, 218, 230));

    setSceneRect(0, 0, 360, 260);

    m_bowlArea = QRectF(110, 140, 140, 70);

    QPen bowlPen(QColor(90, 65, 45), 4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);

    const double centerX = m_bowlArea.center().x();
    const double bottomY = m_bowlArea.bottom();
    const double halfWidth = m_bowlArea.width() * 0.5;
    const double height = m_bowlArea.height();
    const double a = -height / (halfWidth * halfWidth);

    QPainterPath bowlPath;
    const int segments = 32;
    for (int i = 0; i <= segments; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(segments);
        const double x = m_bowlArea.left() + t * m_bowlArea.width();
        const double dx = x - centerX;
        const double y = bottomY + a * dx * dx;
        if (i == 0) {
            bowlPath.moveTo(x, y);
        } else {
            bowlPath.lineTo(x, y);
        }
    }

    m_scene->addPath(bowlPath, bowlPen);
}

void KitchenView::setupWorld()
{
    m_world = new b2World(b2Vec2(0.0f, 9.8f));
}

void KitchenView::setupTimers()
{
    m_physicsTimer = new QTimer(this);
    connect(m_physicsTimer, &QTimer::timeout, this, &KitchenView::stepPhysics);
    m_physicsTimer->start(16);

    m_pourTimer = new QTimer(this);
    connect(m_pourTimer, &QTimer::timeout, this, &KitchenView::spawnFlourParticles);
    m_pourTimer->setInterval(30);
}

void KitchenView::setupBowl()
{
    b2BodyDef bodyDef;
    bodyDef.type = b2_staticBody;

    m_bowlBody = m_world->CreateBody(&bodyDef);

    const double centerX = m_bowlArea.center().x();
    const double bottomY = m_bowlArea.bottom();
    const double halfWidth = m_bowlArea.width() * 0.5;
    const double height = m_bowlArea.height();
    const double a = -height / (halfWidth * halfWidth);

    const int segments = 32;
    QVector<b2Vec2> vertices;
    vertices.reserve(segments + 1);

    for (int i = 0; i <= segments; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(segments);
        const double x = m_bowlArea.left() + t * m_bowlArea.width();
        const double dx = x - centerX;
        const double y = bottomY + a * dx * dx;
        vertices.append(sceneToWorld(QPointF(x, y)));
    }

    b2ChainShape chain;
    chain.CreateChain(vertices.constData(), vertices.size());
    m_bowlBody->CreateFixture(&chain, 0.0f);
}

void KitchenView::updateCursor()
{
    if (m_currentTool == ToolType::Flour) {
        setCursor(Qt::CrossCursor);
    } else if (m_currentTool == ToolType::Mix) {
        setCursor(Qt::OpenHandCursor);
    } else {
        unsetCursor();
    }
}

void KitchenView::setCurrentTool(ToolType tool)
{
    m_currentTool = tool;
    updateCursor();

    if (m_currentTool != ToolType::Flour) {
        stopPouring();
    }
}

float KitchenView::pixelsToMeters(float px) const
{
    return px / kPixelsPerMeter;
}

float KitchenView::metersToPixels(float m) const
{
    return m * kPixelsPerMeter;
}

b2Vec2 KitchenView::sceneToWorld(const QPointF &p) const
{
    return b2Vec2(
        pixelsToMeters(static_cast<float>(p.x())),
        pixelsToMeters(static_cast<float>(p.y()))
        );
}

QPointF KitchenView::worldToScene(const b2Vec2 &p) const
{
    return QPointF(
        metersToPixels(p.x),
        metersToPixels(p.y)
        );
}

bool KitchenView::isMouseOverBowl(const QPointF &scenePos) const
{
    return true;
}

void KitchenView::startPouring()
{
    if (m_isPouring) {
        return;
    }

    if (m_currentTool != ToolType::Flour) {
        return;
    }

    if (!isMouseOverBowl(m_lastMouseScenePos)) {
        return;
    }

    m_isPouring = true;
    m_pourTimer->start();
}

void KitchenView::stopPouring()
{
    m_isPouring = false;
    m_pourTimer->stop();
}

void KitchenView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_leftMouseDown = true;
        m_lastMouseScenePos = mapToScene(event->pos());

        if (m_currentTool == ToolType::Flour && isMouseOverBowl(m_lastMouseScenePos)) {
            startPouring();
        }
    }

    QGraphicsView::mousePressEvent(event);
}

void KitchenView::mouseMoveEvent(QMouseEvent *event)
{
    m_lastMouseScenePos = mapToScene(event->pos());

    if (m_leftMouseDown && m_currentTool == ToolType::Flour) {
        if (isMouseOverBowl(m_lastMouseScenePos)) {
            startPouring();
        } else {
            stopPouring();
        }
    }

    QGraphicsView::mouseMoveEvent(event);
}

void KitchenView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_leftMouseDown = false;
        stopPouring();
    }

    QGraphicsView::mouseReleaseEvent(event);
}

void KitchenView::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    fitInView(sceneRect(), Qt::IgnoreAspectRatio);
}

void KitchenView::spawnFlourParticles()
{
    if (!m_isPouring || m_currentTool != ToolType::Flour) {
        return;
    }

    if (!isMouseOverBowl(m_lastMouseScenePos)) {
        stopPouring();
        return;
    }

    const QPointF sourcePos = m_lastMouseScenePos;

    for (int i = 0; i < 2; ++i) {
        const double xJitter = QRandomGenerator::global()->generateDouble() * 1.6 - 0.8;
        const double yJitter = QRandomGenerator::global()->generateDouble() * 1.2 - 0.6;

        QPointF spawnPos = sourcePos;
        spawnPos.rx() += xJitter;
        spawnPos.ry() += yJitter;

        createFlourParticle(spawnPos);
    }
}
void KitchenView::createFlourParticle(const QPointF &scenePos)
{
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = sceneToWorld(scenePos);
    bodyDef.linearDamping = 2.2f;
    bodyDef.angularDamping = 1.6f;

    b2Body *body = m_world->CreateBody(&bodyDef);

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

    auto *item = m_scene->addEllipse(-radiusPx, -radiusPx,
                                     radiusPx * 2.0f, radiusPx * 2.0f,
                                     QPen(Qt::NoPen),
                                     QBrush(QColor(248, 248, 240)));

    item->setPos(scenePos);
    m_particleItems.insert(body, item);
}
void KitchenView::stepPhysics()
{
    if (!m_world) {
        return;
    }

    applyMixingForces();
    m_world->Step(kTimeStep, kVelocityIterations, kPositionIterations);
    syncGraphics();
    cleanupParticles();
}

void KitchenView::applyMixingForces()
{
    if (m_particleItems.isEmpty()) {
        return;
    }

    if (m_currentTool != ToolType::Mix || !m_leftMouseDown) {
        return;
    }

    const double centerX = m_bowlArea.center().x();
    const double bottomY = m_bowlArea.bottom();
    const double halfWidth = m_bowlArea.width() * 0.5;
    const double height = m_bowlArea.height();
    const double a = -height / (halfWidth * halfWidth);

    const QPointF mixCenter = m_lastMouseScenePos;
    if (!m_bowlArea.contains(mixCenter)) {
        return;
    }

    const float forceStrength = 0.012f;

    for (auto it = m_particleItems.begin(); it != m_particleItems.end(); ++it) {
        b2Body *body = it.key();
        const QPointF pos = worldToScene(body->GetPosition());

        if (!m_bowlArea.contains(pos)) {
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

void KitchenView::syncGraphics()
{
    for (auto it = m_particleItems.begin(); it != m_particleItems.end(); ++it) {
        b2Body *body = it.key();
        QGraphicsEllipseItem *item = it.value();
        item->setPos(worldToScene(body->GetPosition()));
    }
}

void KitchenView::cleanupParticles()
{
    QList<b2Body *> deadBodies;

    for (auto it = m_particleItems.begin(); it != m_particleItems.end(); ++it) {
        const QPointF pos = worldToScene(it.key()->GetPosition());

        if (pos.y() > sceneRect().bottom() + 200.0 ||
            pos.x() < sceneRect().left() - 200.0 ||
            pos.x() > sceneRect().right() + 200.0) {
            deadBodies.append(it.key());
        }
    }

    for (b2Body *body : deadBodies) {
        QGraphicsEllipseItem *item = m_particleItems.take(body);
        if (item) {
            m_scene->removeItem(item);
            delete item;
        }
        m_world->DestroyBody(body);
    }
}
