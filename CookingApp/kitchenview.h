#ifndef KITCHENVIEW_H
#define KITCHENVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QHash>
#include <QPointF>
#include <QRectF>
#include <QTimer>
#include <QCursor>
#include <QVector>
#include <QMouseEvent>
#include <Box2D/Box2D.h>

class KitchenView : public QGraphicsView
{
    Q_OBJECT

public:
    enum class ToolType
    {
        None,
        Flour,
        Mix,
        Water,
        Salt
    };

    explicit KitchenView(QWidget *parent = nullptr);
    ~KitchenView() override;

    void setCurrentTool(ToolType tool);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void stepPhysics();
    void spawnFlourParticles();

private:
    static constexpr float kPixelsPerMeter = 30.0f;
    static constexpr float kTimeStep = 1.0f / 60.0f;
    static constexpr int kVelocityIterations = 6;
    static constexpr int kPositionIterations = 2;

    float pixelsToMeters(float px) const;
    float metersToPixels(float m) const;
    b2Vec2 sceneToWorld(const QPointF &p) const;
    QPointF worldToScene(const b2Vec2 &p) const;

    void setupScene();
    void setupWorld();
    void setupTimers();
    void setupBowl();
    void setupCursors();
    void updateCursor();

    bool isMouseOverBowl(const QPointF &scenePos) const;
    void startPouring();
    void stopPouring();
    void createFlourParticle(const QPointF &scenePos);
    void applyMixingForces();
    void syncGraphics();
    void cleanupParticles();

private:
    QGraphicsScene *m_scene = nullptr;
    b2World *m_world = nullptr;

    QTimer *m_physicsTimer = nullptr;
    QTimer *m_pourTimer = nullptr;

    ToolType m_currentTool = ToolType::None;
    bool m_leftMouseDown = false;
    bool m_isPouring = false;
    QPointF m_lastMouseScenePos;

    QRectF m_bowlArea;

    b2Body *m_bowlBody = nullptr;

    QCursor m_flourCursor;
    QCursor m_flourCursorPressed;

    QHash<b2Body *, QGraphicsEllipseItem *> m_particleItems;
};

#endif // KITCHENVIEW_H
