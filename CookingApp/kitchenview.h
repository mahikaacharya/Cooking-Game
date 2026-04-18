/**
 * @file kitchenview.h
 * @brief Declares the interactive kitchen scene view.
 *
 * Defines the graphics view that renders the bowl, particles, and tool behavior.
 */
#ifndef KITCHENVIEW_H
#define KITCHENVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsPixmapItem>
#include <QColor>
#include <QHash>
#include <QPointF>
#include <QRectF>
#include <QTimer>
#include <QCursor>
#include <QVector>
#include <QMouseEvent>
#include <QImage>
#include <QSet>
#include <QSize>
#include <Box2D/Box2D.h>
#include <QQueue>


/**
 * @class KitchenView
 * @brief Graphics view for ingredient interaction and physics simulation.
 *
 * Manages the scene, particle physics, cursors, and user input tools.
 */
class KitchenView : public QGraphicsView
{
    Q_OBJECT

public:
    enum class ToolType
    {
        None,
        Flour,
        Yeast,
        Butter,
        Sugar,
        Salt,
        Water,
        Cream,
        CreamCheese,
        Egg,
        Mustard,
        Oil,
        Vinegar,
        Vanilla,
        Whisk
    };

    struct ParticleData {
        QGraphicsItem* visualItem = nullptr;
        ToolType ingredientType;
    };

    /**
     * @brief Constructs the kitchen view and initializes the scene.
     *
     * @param parent Optional parent widget.
     */
    explicit KitchenView(QWidget *parent = nullptr);

    /**
     * @brief Destroys the kitchen view and releases resources.
     */
    ~KitchenView() override;

    /**
     * @brief Sets the active tool for interaction.
     *
     * @param tool Tool to activate.
     */
    void setCurrentTool(ToolType tool);

    /**
     * @brief Calculates the particles of each ingredient inside the bowl.
     * @return [key, value] where the key is the ingredient, and the value is the amount
     * of that ingredient inside the bowl.
     */
    QMap<KitchenView::ToolType, int> getBowlContents();

    /**
     * @brief Destroys all active ingredient particles, clears trackers, and flushes fluid buffers.
     */
    void clearSimulation();

    void resetWeights() { m_virtualWeights.clear(); }

    QMap<ToolType, float> m_gramsPerParticle;


protected:
    /**
     * @brief Handles mouse press events for pouring or mixing.
     *
     * @param event Mouse press event.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief Handles mouse move events for dragging or pouring.
     *
     * @param event Mouse move event.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

    /**
     * @brief Handles mouse release events and stops active actions.
     *
     * @param event Mouse release event.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

    /**
     * @brief Handles resize events and fits the scene to the view.
     *
     * @param event Resize event.
     */
    void resizeEvent(QResizeEvent *event) override;

    /**
     * @brief Handles the background
     *
     */
    void drawBackground(QPainter *painter, const QRectF &rect) override;

    /**
     * @brief Draws fluid overlays after normal scene elements.
     */
    void drawForeground(QPainter *painter, const QRectF &rect) override;    

private slots:
    /**
     * @brief Advances the physics simulation and syncs graphics.
     */
    void stepPhysics();

    /**
     * @brief Spawns ingredient particles while pouring.
     */
    void spawnIngredientParticles();


signals:
    void bowlWeightsChanged(const QMap<QString, float>& weights);

private:
    static constexpr float kPixelsPerMeter = 30.0f;
    static constexpr float kTimeStep = 1.0f / 60.0f;
    static constexpr int kVelocityIterations = 6;
    static constexpr int kPositionIterations = 2;

    QMap<ToolType, float> m_virtualWeights;

    /**
     * @brief Converts pixels to Box2D meters.
     *
     * @param px Pixel value.
     * @return Value in meters.
     */
    float pixelsToMeters(float px) const;

    /**
     * @brief Converts Box2D meters to pixels.
     *
     * @param m Meter value.
     * @return Value in pixels.
     */
    float metersToPixels(float m) const;

    /**
     * @brief Converts a scene point to a Box2D world vector.
     *
     * @param p Scene point.
     * @return World vector in meters.
     */
    b2Vec2 sceneToWorld(const QPointF &p) const;

    /**
     * @brief Converts a Box2D world vector to a scene point.
     *
     * @param p World vector in meters.
     * @return Scene point in pixels.
     */
    QPointF worldToScene(const b2Vec2 &p) const;

    /**
     * @brief Creates and configures the graphics scene.
     */
    void setupScene();

    /**
     * @brief Initializes the Box2D world.
     */
    void setupWorld();

    /**
     * @brief Configures timers for physics and pouring.
     */
    void setupTimers();

    /**
     * @brief Builds the bowl collision geometry.
     */
    void setupBowl();

    /**
     * @brief Loads and prepares custom cursors.
     */
    void setupCursors();

    /**
     * @brief Updates the current cursor based on tool state.
     */
    void updateCursor();


    /**
     * @brief Indicates whether a tool spawns particles.
     *
     * @param tool Tool to check.
     * @return True if the tool pours particles.
     */
    bool isPourTool(ToolType tool) const;

    /**
     * @brief Indicates whether a tool should render as fluid.
     *
     * @param tool Tool to check.
     * @return True if the tool should use the fluid renderer.
     */
    bool isFluidTool(ToolType tool) const;

    /**
     * @brief Provides the particle color for a tool.
     *
     * @param tool Tool to map to a color.
     * @return Color used for particles.
     */
    QColor ingredientColor(ToolType tool) const;

    /**
     * @brief Returns the appropriate cursor for the tool state.
     *
     * @param tool Tool to map to a cursor.
     * @param pressed Whether the tool is pressed.
     * @return Pointer to the cursor, or nullptr if unavailable.
     */
    const QCursor *cursorForTool(ToolType tool, bool pressed) const;

    /**
     * @brief Checks if the mouse is over the bowl area.
     *
     * @param scenePos Mouse position in scene coordinates.
     * @return True if over the bowl.
     */
    bool isMouseOverBowl(const QPointF &scenePos) const;

    /**
     * @brief Starts pouring particles.
     */
    void startPouring();

    /**
     * @brief Stops pouring particles.
     */
    void stopPouring();

    /**
     * @brief Creates a single ingredient particle at a scene position.
     *
     * @param scenePos Position in scene coordinates.
     * @param color Fill color for the particle.
     * @param sourceTool Tool that spawned the particle.
     */
    void createIngredientParticle(const QPointF &scenePos, const QColor &color, ToolType sourceTool);

    /**
     * @brief Applies mixing forces when the whisk tool is active.
     */
    void applyMixingForces();

    /**
     * @brief Synchronizes graphics items with physics bodies.
     */
    void syncGraphics();

    /**
     * @brief Removes particles that have left the scene bounds.
     */
    void cleanupParticles();

    /**
     * @brief Renders fluid particles as a smooth surface.
     *
     * @param painter Painter used to draw the fluid surface.
     */
    void renderFluid(QPainter *painter);

    /**
     * @brief Ensures fluid buffers have the current scene size.
     */
    void ensureFluidBuffers();

    /**
     * @brief Adds one fluid particle contribution to the fluid field.
     *
     * @param centerPx Fluid particle center in scene pixels.
     * @param radiusPx Particle radius in pixels.
     * @param color Color contribution for the fluid particle.
     */
    void stampFluidParticle(const QPointF &centerPx, float radiusPx, const QColor &color);



private:
    /// A Queue to only allow a maximum amount of particles on the screen (MAX_PARTICLES). This prevents lag.
    QQueue<b2Body*> particleQueue;
    /// The maximum allowedingredient particles shown on screen.
    const int MAX_PARTICLES = 500;

    /// Scene used for rendering the kitchen view.
    QGraphicsScene *scene = nullptr;
    /// Background image item drawn behind all scene elements.
    QGraphicsPixmapItem *backgroundItem = nullptr;
    /// Bowl image item used to align visuals with collision geometry.
    QGraphicsPixmapItem *bowlItem = nullptr;
    /// Box2D world for particle physics simulation.
    b2World *world = nullptr;

    /// Timer driving physics stepping.
    QTimer *physicsTimer = nullptr;
    /// Timer controlling particle pouring cadence.
    QTimer *pourTimer = nullptr;

    /// Currently selected tool for interaction.
    ToolType currentTool = ToolType::None;
    /// Tracks whether the left mouse button is held.
    bool leftMouseDown = false;
    /// Tracks whether particles are actively pouring.
    bool isPouring = false;
    /// Last known mouse position in scene coordinates.
    QPointF lastMouseScenePos;
    /// Previous whisk position used to estimate stirring direction.
    QPointF previousMixMouseScenePos;
    /// Last computed whisk force center inside the bowl.
    QPointF lastMixForceCenter;
    /// Tracks whether the stirring path has been initialized.
    bool mixingPathActive = false;
    /// Phase used to move the whisk around the bowl while mixing.
    qreal mixOrbitPhase = 0.0;

    /// Scene-space rectangle defining the bowl bounds.
    QRectF bowlArea;

    /// Static body representing the bowl collision shape.
    b2Body *bowlBody = nullptr;

    /// Cursor for flour tool (normal state).
    QCursor flourCursor;
    /// Cursor for flour tool (pressed state).
    QCursor flourCursorPressed;
    /// Cursor for yeast tool (normal state).
    QCursor yeastCursor;
    /// Cursor for yeast tool (pressed state).
    QCursor yeastCursorPressed;
    /// Cursor for butter tool (normal state).
    QCursor butterCursor;
    /// Cursor for butter tool (pressed state).
    QCursor butterCursorPressed;
    /// Cursor for sugar tool (normal state).
    QCursor sugarCursor;
    /// Cursor for sugar tool (pressed state).
    QCursor sugarCursorPressed;
    /// Cursor for salt tool (normal state).
    QCursor saltCursor;
    /// Cursor for salt tool (pressed state).
    QCursor saltCursorPressed;
    /// Cursor for water tool (normal state).
    QCursor waterCursor;
    /// Cursor for water tool (pressed state).
    QCursor waterCursorPressed;
    /// Cursor for cream tool (normal state).
    QCursor creamCursor;
    /// Cursor for cream tool (pressed state).
    QCursor creamCursorPressed;
    /// Cursor for cream cheese tool (normal state).
    QCursor creamCheeseCursor;
    /// Cursor for cream cheese tool (pressed state).
    QCursor creamCheeseCursorPressed;
    /// Cursor for egg tool (normal state).
    QCursor eggCursor;
    /// Cursor for egg tool (pressed state).
    QCursor eggCursorPressed;
    /// Cursor for mustard tool (normal state).
    QCursor mustardCursor;
    /// Cursor for mustard tool (pressed state).
    QCursor mustardCursorPressed;
    /// Cursor for oil tool (normal state).
    QCursor oilCursor;
    /// Cursor for oil tool (pressed state).
    QCursor oilCursorPressed;
    /// Cursor for vinegar tool (normal state).
    QCursor vinegarCursor;
    /// Cursor for vinegar tool (pressed state).
    QCursor vinegarCursorPressed;
    /// Cursor for vanilla tool (normal state).
    QCursor vanillaCursor;
    /// Cursor for vanilla tool (pressed state).
    QCursor vanillaCursorPressed;
    /// Cursor for whisk tool (normal state).
    QCursor whiskCursor;
    /// Cursor for whisk tool (pressed state).
    QCursor whiskCursorPressed;
    /// Cursor shown when no tool is selected.
    QCursor handCursor;

    /// Mapping from physics bodies to their visual particle items.
    QMap<b2Body*, ParticleData> particleItems;
    /// Color assigned to each particle body.
    QHash<b2Body *, QColor> particleColors;
    /// Ingredient type assigned to each particle body.
    QHash<b2Body *, ToolType> particleTypes;
    /// Water particles rendered through metaball-like surface extraction.
    QSet<b2Body *> fluidParticles;

    /// Color output buffer for the fluid surface.
    QImage fluidSurface;

    /// Accumulation buffers used by the fluid field renderer.
    QVector<float> fieldAlpha;
    QVector<float> fieldRed;
    QVector<float> fieldGreen;
    QVector<float> fieldBlue;
    QSize fieldSize;

    // This defines the timer variable
    QTimer *bowlUpdateTimer;

    // Also make sure you have this for storing latest data
    QMap<QString, float> m_latestBowlWeights;
};

#endif // KITCHENVIEW_H
