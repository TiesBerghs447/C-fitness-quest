#ifndef BODYMAPWIDGET_H
#define BODYMAPWIDGET_H

#include <QColor>
#include <QElapsedTimer>
#include <QTimer>
#include <QMatrix4x4>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <QPoint>
#include <QVariantAnimation>
#include <QVector3D>
#include <map>
#include <memory>
#include <optional>
#include <vector>

#include "Muscle.h"
#include "MuscleAdvice.h"
#include "Workout.h"

namespace fq
{
// Vereiste 57: usage of OpenGL or other 3D engine
// Anatomisch 3D-lichaam op de statistiekenpagina, getekend met OpenGL. Elke losse spier uit het
// Muscle-enum (47 stuks) heeft een eigen mesh en kleurt van blauw (niet getraind) via geel naar rood
// (het meest getraind). Het skelet en de overige spieren blijven neutraal. Je draait het lichaam met de muis,
// zoomt met het scrollwiel en klikt op een spier om de naam en belasting te zien.
// Vereiste 51: useful Qt class (self made)
// Erft van QOpenGLWidget: Qt maakt de OpenGL-context en roept initializeGL, resizeGL en paintGL aan.
class BodyMapWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit BodyMapWidget(QWidget* parent = nullptr);
    ~BodyMapWidget() override;

    // Belasting per spier van 0.0 tot 1.0 (1.0 = de meest getrainde spier in de periode).
    void setMuscleLoads(const std::map<Muscle, double>& loads);

    // Kleurt het lichaam naar de spieren die in deze workouts getraind zijn.
    // periodDays: lengte van de periode voor sets per week (0 = één workout, -1 = van de eerste
    // workout tot vandaag). maxLoad > 0: vaste schaal, zodat twee lichamen te vergelijken zijn.
    void showWorkouts(const std::vector<Workout>& workouts, double bodyWeightKg, int periodDays = 0, double maxLoad = 0.0);

    // Grootste belasting van één spier in deze workouts (voor een gedeelde schaal bij vergelijken)
    static double maxMuscleLoad(const std::vector<Workout>& workouts, double bodyWeightKg);

    // Kleuren naar belasting (blauw-geel-rood) of naar herstel (rood = net getraind, groen = hersteld)
    enum class ColorMode
    {
        Load,
        Recovery
    };
    void setColorMode(ColorMode mode);

    // Kleuren van de achtergrond (boven, onder en de lichtvlek achter het lichaam), voor het thema
    void setBackground(const QColor& top, const QColor& bottom, const QColor& glow);

    MuscleInfo infoOf(Muscle muscle) const;
    double getWeeks() const { return weeks; }
    const std::map<Muscle, double>& getRawLoads() const { return rawLoads; }

    // Belasting van één spier (0 tot 1), 0 als hij niet getraind is
    double loadOf(Muscle muscle) const;

public slots:
    void showFront();
    void showBack();
    void focusMuscle(Muscle muscle);   // inzoomen op één spier, de rest wordt donker
    void clearFocus();                 // terug naar het hele lichaam

signals:
    void muscleClicked(Muscle muscle, double load);
    void focusCleared();
    void loadsChanged();   // nieuwe belasting, bv. andere periode of een set afgevinkt

protected:
    void initializeGL() override;
    void resizeGL(int width, int height) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    // Eén deel van het model op de GPU: een VAO met een VBO, en bij welke spier het hoort.
    struct Part
    {
        std::unique_ptr<QOpenGLVertexArrayObject> vao;
        QOpenGLBuffer vbo{QOpenGLBuffer::VertexBuffer};
        int vertexCount = 0;
        std::optional<Muscle> muscle;   // leeg = skelet of een spier die niet in het enum staat
        bool bone = false;
        QVector3D center;   // midden van het deel, na modelMatrix
        float size = 0.0f;  // grootste afmeting, om te weten hoe ver de camera moet inzoomen
    };

    std::vector<Part> parts;
    QOpenGLShaderProgram program;
    QOpenGLShaderProgram sceneProgram;   // achtergrond en schaduw
    QOpenGLVertexArrayObject sceneVao;   // leeg: de hoeken komen uit gl_VertexID
    QVector3D backgroundTop{0.16f, 0.19f, 0.25f};
    QVector3D backgroundBottom{0.04f, 0.05f, 0.07f};
    QVector3D backgroundGlow{0.10f, 0.14f, 0.22f};
    bool lightBackground = false;   // donkere tekst in de legenda bij een lichte achtergrond
    QElapsedTimer clock;      // voor het pulseren van de gekozen spier
    QTimer* pulseTimer;
    std::map<Muscle, double> muscleLoads;
    std::map<Muscle, double> rawLoads;        // belasting zonder schaal, voor de balans-controle
    std::map<Muscle, double> setCounts;
    std::map<Muscle, QDate> lastTrained;
    double weeks = 0.0;
    ColorMode colorMode = ColorMode::Load;
    QString loadError;   // niet leeg = het model of de shaders konden niet geladen worden

    QMatrix4x4 projection;
    QMatrix4x4 modelMatrix;   // zet het model in het midden en op de juiste grootte
    float yaw = 0.0f;         // draaien rond de lengteas, in graden
    float pitch = 0.0f;       // voorover of achterover kantelen
    float distance = 3.2f;    // afstand van de camera
    QVector3D target;         // punt waar de camera naar kijkt (0 = midden van het lichaam)
    std::optional<Muscle> focused;   // spier waarop ingezoomd is

    // De camera schuift vloeiend naar een nieuwe plek: van start naar einde in 400 ms.
    QVariantAnimation* cameraAnimation;
    struct Camera
    {
        QVector3D target;
        float distance;
        float yaw;
        float pitch;
    };
    Camera cameraStart{};
    Camera cameraEnd{};
    void moveCamera(const Camera& end);
    QPoint lastMouse;
    QPoint pressMouse;

    void loadModel();
    void drawParts(bool picking);
    void drawScene(const QMatrix4x4& mvp);   // achtergrond en schaduw
    void drawLegend();                       // kleurbalk met uitleg, met QPainter over het beeld
    std::optional<Muscle> pickMuscle(const QPoint& position);
    QVector3D colorFor(const Part& part) const;
};
}

#endif // BODYMAPWIDGET_H
