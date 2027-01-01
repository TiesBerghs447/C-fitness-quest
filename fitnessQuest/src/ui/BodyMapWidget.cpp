#include "BodyMapWidget.h"
#include "ObjLoader.h"
#include "Statistics.h"
#include "Theme.h"

#include <QMouseEvent>
#include <QOpenGLFramebufferObject>
#include <QPainter>
#include <QFont>
#include <QLinearGradient>
#include <QToolTip>
#include <QWheelEvent>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <exception>

namespace fq
{
namespace
{
// De objecten in body.obj heten zoals de Muscle-waarden (muscleKey). "Bone" is het skelet, en alles
// met een andere naam ("Other") zijn spieren die niet in het enum staan. Die blijven neutraal.
std::optional<Muscle> muscleFromName(const std::string& name)
{
    for (const Muscle muscle : AllMuscles)
    {
        if (name == muscleKey(muscle))
        {
            return muscle;
        }
    }
    return std::nullopt;
}

// Herstel: vandaag getraind is rood, na 1 dag oranje, na 2 dagen geel en na 3 dagen of nooit groen.
// De meeste spieren zijn na 48 tot 72 uur hersteld van een zware training.
QVector3D recoveryColor(const QDate& lastTrained)
{
    const QVector3D red(0.90f, 0.12f, 0.08f);
    const QVector3D yellow(0.95f, 0.80f, 0.20f);
    const QVector3D green(0.20f, 0.70f, 0.30f);
    const float days = lastTrained.isValid() ? static_cast<float>(lastTrained.daysTo(QDate::currentDate())) : 3.0f;
    const float t = std::clamp(days / 3.0f, 0.0f, 1.0f);
    const QVector3D color = t < 0.5f ? red + (yellow - red) * (t * 2.0f) : yellow + (green - yellow) * ((t - 0.5f) * 2.0f);
    const QVector3D muscle(0.62f, 0.28f, 0.25f);
    return color * 0.7f + muscle * 0.3f;
}

// Het model wordt maar één keer van schijf gelezen, ook al staan er meerdere body maps in de app
// (workout, geschiedenis, statistieken). Gooit het een exception, dan probeert de volgende het opnieuw.
const std::map<std::string, Mesh>& sharedModel()
{
    static const std::map<std::string, Mesh> model = ObjLoader::load(":/models/body.obj");
    return model;
}

// Kleur voor de belasting: blauw (0) -> geel (0.5) -> rood (1). Daarna voor 70 % gemengd met
// een spierkleur, zodat het lichaam op vlees blijft lijken en niet op een grafiek.
QVector3D heatColor(double load)
{
    const QVector3D blue(0.20f, 0.35f, 0.80f);
    const QVector3D yellow(0.95f, 0.80f, 0.20f);
    const QVector3D red(0.90f, 0.12f, 0.08f);
    const float t = static_cast<float>(std::clamp(load, 0.0, 1.0));
    const QVector3D heat = t < 0.5f ? blue + (yellow - blue) * (t * 2.0f) : yellow + (red - yellow) * ((t - 0.5f) * 2.0f);
    const QVector3D muscle(0.62f, 0.28f, 0.25f);
    return heat * 0.7f + muscle * 0.3f;
}
}

BodyMapWidget::BodyMapWidget(QWidget* parent)
    : QOpenGLWidget(parent)
    , pulseTimer(new QTimer(this))
    , cameraAnimation(new QVariantAnimation(this))
{
    // Zolang er een spier gekozen is, 30 keer per seconde opnieuw tekenen voor het pulseren.
    clock.start();
    pulseTimer->setInterval(33);
    connect(pulseTimer, &QTimer::timeout, this, qOverload<>(&QWidget::update));
    setMinimumSize(260, 360);
    const BodyMapColors colors = Theme::bodyMapColors();   // achtergrond passend bij het thema
    setBackground(colors.top, colors.bottom, colors.glow);
    cameraAnimation->setDuration(400);
    cameraAnimation->setEasingCurve(QEasingCurve::InOutCubic);
    cameraAnimation->setStartValue(0.0);
    cameraAnimation->setEndValue(1.0);
    // Vereiste 49: useful usage of a lambda function
    // Bij elke stap van de animatie zet de lambda de camera tussen begin en einde (t van 0 naar 1).
    connect(cameraAnimation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
        const float t = value.toFloat();
        target = cameraStart.target + (cameraEnd.target - cameraStart.target) * t;
        distance = cameraStart.distance + (cameraEnd.distance - cameraStart.distance) * t;
        yaw = cameraStart.yaw + (cameraEnd.yaw - cameraStart.yaw) * t;
        pitch = cameraStart.pitch + (cameraEnd.pitch - cameraStart.pitch) * t;
        update();
    });
    setToolTip("Slepen om te draaien, scrollen om te zoomen, klik op een spier om in te zoomen (klik ernaast om terug te gaan)");
}

// De GPU-buffers horen bij de OpenGL-context. Die moet actief zijn (makeCurrent) om ze netjes
// op te ruimen, anders lekt het geheugen van de videokaart.
BodyMapWidget::~BodyMapWidget()
{
    makeCurrent();
    for (Part& part : parts)
    {
        part.vbo.destroy();
        part.vao.reset();
    }
    doneCurrent();
}

void BodyMapWidget::setMuscleLoads(const std::map<Muscle, double>& loads)
{
    muscleLoads = loads;
    update();
    emit loadsChanged();
    if (focused)
    {
        emit muscleClicked(*focused, loadOf(*focused));   // uitleg bijwerken met de nieuwe belasting
    }   // plant een nieuwe paintGL; hier zelf tekenen mag niet (geen actieve context)
}

// Rekent de belasting per spier uit (Statistics) en zet die om naar 0 tot 1 ten opzichte van
// de zwaarst belaste spier. Zo kleurt de spier die het meest deed altijd rood.
void BodyMapWidget::showWorkouts(const std::vector<Workout>& workouts, double bodyWeightKg, int periodDays, double maxLoad)
{
    const std::map<Muscle, MuscleProgress> perMuscle = Statistics().calculateMuscleProgress(workouts, bodyWeightKg);
    if (maxLoad <= 0.0)
    {
        maxLoad = maxMuscleLoad(workouts, bodyWeightKg);
    }
    rawLoads.clear();
    lastTrained.clear();
    std::map<Muscle, double> loads;
    for (const auto& [muscle, progress] : perMuscle)
    {
        rawLoads[muscle] = progress.getTotalLoad();
        lastTrained[muscle] = progress.getLastTrained();
        loads[muscle] = maxLoad > 0.0 ? std::min(1.0, progress.getTotalLoad() / maxLoad) : 0.0;
    }
    setCounts = MuscleAdvice::weightedSets(workouts);

    // Lengte van de periode in weken, voor "sets per week"
    if (periodDays < 0 && !workouts.empty())
    {
        QDate first = workouts.front().getDate();
        for (const Workout& workout : workouts)
        {
            first = std::min(first, workout.getDate());
        }
        periodDays = static_cast<int>(first.daysTo(QDate::currentDate())) + 1;
    }
    weeks = std::max(0, periodDays) / 7.0;
    setMuscleLoads(loads);
}

double BodyMapWidget::maxMuscleLoad(const std::vector<Workout>& workouts, double bodyWeightKg)
{
    double maxLoad = 0.0;
    for (const auto& [muscle, progress] : Statistics().calculateMuscleProgress(workouts, bodyWeightKg))
    {
        maxLoad = std::max(maxLoad, progress.getTotalLoad());
    }
    return maxLoad;
}

void BodyMapWidget::setBackground(const QColor& top, const QColor& bottom, const QColor& glow)
{
    backgroundTop = QVector3D(top.redF(), top.greenF(), top.blueF());
    backgroundBottom = QVector3D(bottom.redF(), bottom.greenF(), bottom.blueF());
    backgroundGlow = QVector3D(glow.redF(), glow.greenF(), glow.blueF());
    lightBackground = bottom.lightnessF() > 0.5;
    update();
}

void BodyMapWidget::setColorMode(ColorMode mode)
{
    colorMode = mode;
    update();
}

MuscleInfo BodyMapWidget::infoOf(Muscle muscle) const
{
    MuscleInfo info;
    info.load = loadOf(muscle);
    const auto sets = setCounts.find(muscle);
    info.sets = sets == setCounts.end() ? 0.0 : sets->second;
    const auto date = lastTrained.find(muscle);
    if (date != lastTrained.end())
    {
        info.lastTrained = date->second;
    }
    return info;
}

double BodyMapWidget::loadOf(Muscle muscle) const
{
    const auto it = muscleLoads.find(muscle);
    return it == muscleLoads.end() ? 0.0 : it->second;
}

void BodyMapWidget::moveCamera(const Camera& end)
{
    cameraAnimation->stop();
    cameraStart = {target, distance, yaw, pitch};
    cameraEnd = end;
    cameraAnimation->start();
}

void BodyMapWidget::showFront()
{
    moveCamera({target, distance, 0.0f, 0.0f});
}

void BodyMapWidget::showBack()
{
    moveCamera({target, distance, 180.0f, 0.0f});
}

// Zoomt in op het midden van de spier. Je klikte hem aan, dus hij is zichtbaar vanaf de kant waar je
// nu kijkt: de camera draait alleen recht naar voor- of achterkant. De andere delen worden donker.
void BodyMapWidget::focusMuscle(Muscle muscle)
{
    const auto part = std::find_if(parts.begin(), parts.end(), [muscle](const Part& p) { return p.muscle == muscle; });
    if (part == parts.end())
    {
        return;
    }
    focused = muscle;
    pulseTimer->start();
    // Naar de dichtstbijzijnde hoek van 0 of 180 graden, zodat het lichaam niet onnodig rondtolt.
    const float straight = std::round(yaw / 180.0f) * 180.0f;
    moveCamera({part->center, std::clamp(part->size * 2.5f, 0.7f, 2.5f), straight, 0.0f});
    emit muscleClicked(muscle, loadOf(muscle));
}

void BodyMapWidget::clearFocus()
{
    focused.reset();
    pulseTimer->stop();
    moveCamera({QVector3D(), 3.2f, yaw, 0.0f});
    emit focusCleared();
}

// Eén keer bij het starten: OpenGL-functies laden, shaders compileren en het model naar de GPU sturen.
void BodyMapWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glClearColor(0.11f, 0.13f, 0.17f, 1.0f);
    glEnable(GL_DEPTH_TEST);   // wat dichterbij is, bedekt wat erachter ligt
    glEnable(GL_CULL_FACE);    // de achterkant van driehoeken overslaan: sneller, en niets te zien

    if (!program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/body.vert")
        || !program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/body.frag")
        || !program.link())
    {
        // Een shader die niet compileert geeft anders alleen een zwart vlak. Toon de reden.
        loadError = "Shaders konden niet geladen worden:\n" + program.log();
        return;
    }
    if (!sceneProgram.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/scene.vert")
        || !sceneProgram.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/scene.frag")
        || !sceneProgram.link())
    {
        loadError = "Shaders konden niet geladen worden:\n" + sceneProgram.log();
        return;
    }
    sceneVao.create();
    loadModel();
}

void BodyMapWidget::loadModel()
{
    const std::map<std::string, Mesh>* meshes = nullptr;
    // Vereiste 48: useful exception handling
    // Een ontbrekend of beschadigd model mag de app niet laten crashen: de statistieken werken
    // gewoon verder en op de plek van het lichaam staat de foutmelding.
    try
    {
        meshes = &sharedModel();
    }
    catch (const std::exception& error)
    {
        loadError = error.what();
        return;
    }

    // Het model in het midden zetten en zo schalen dat het 2 eenheden hoog is, hoe groot het
    // oorspronkelijke bestand ook was (centimeters, meters, ...).
    QVector3D low(FLT_MAX, FLT_MAX, FLT_MAX);
    QVector3D high(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (const auto& [name, mesh] : *meshes)
    {
        for (std::size_t i = 0; i + 5 < mesh.vertices.size(); i += 6)
        {
            const QVector3D p(mesh.vertices[i], mesh.vertices[i + 1], mesh.vertices[i + 2]);
            low = QVector3D(std::min(low.x(), p.x()), std::min(low.y(), p.y()), std::min(low.z(), p.z()));
            high = QVector3D(std::max(high.x(), p.x()), std::max(high.y(), p.y()), std::max(high.z(), p.z()));
        }
    }
    const float height = high.y() - low.y();
    modelMatrix.setToIdentity();
    if (height > 0.0f)
    {
        modelMatrix.scale(2.0f / height);
        modelMatrix.translate(-(low + high) / 2.0f);
    }

    program.bind();
    for (const auto& [name, mesh] : *meshes)
    {
        Part part;
        part.muscle = muscleFromName(name);
        part.bone = name == "Bone";
        part.vertexCount = mesh.vertexCount();

        QVector3D partLow(FLT_MAX, FLT_MAX, FLT_MAX);
        QVector3D partHigh(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        for (std::size_t i = 0; i + 5 < mesh.vertices.size(); i += 6)
        {
            const QVector3D p = modelMatrix.map(QVector3D(mesh.vertices[i], mesh.vertices[i + 1], mesh.vertices[i + 2]));
            partLow = QVector3D(std::min(partLow.x(), p.x()), std::min(partLow.y(), p.y()), std::min(partLow.z(), p.z()));
            partHigh = QVector3D(std::max(partHigh.x(), p.x()), std::max(partHigh.y(), p.y()), std::max(partHigh.z(), p.z()));
        }
        part.center = (partLow + partHigh) / 2.0f;
        const QVector3D extent = partHigh - partLow;
        part.size = std::max({extent.x(), extent.y(), extent.z()});

        // De VAO onthoudt hoe de VBO gelezen moet worden: eerst 3 floats positie, dan 3 floats normaal.
        part.vao = std::make_unique<QOpenGLVertexArrayObject>();
        part.vao->create();
        part.vao->bind();
        part.vbo.create();
        part.vbo.bind();
        part.vbo.allocate(mesh.vertices.data(), static_cast<int>(mesh.vertices.size() * sizeof(float)));
        program.enableAttributeArray("aPosition");
        program.setAttributeBuffer("aPosition", GL_FLOAT, 0, 3, 6 * sizeof(float));
        program.enableAttributeArray("aNormal");
        program.setAttributeBuffer("aNormal", GL_FLOAT, 3 * sizeof(float), 3, 6 * sizeof(float));
        part.vao->release();
        part.vbo.release();

        parts.push_back(std::move(part));
    }
    program.release();
}

void BodyMapWidget::resizeGL(int width, int height)
{
    projection.setToIdentity();
    projection.perspective(35.0f, static_cast<float>(width) / std::max(1, height), 0.1f, 100.0f);
}

void BodyMapWidget::paintGL()
{
    // QPainter (legenda) verandert de OpenGL-instellingen, dus elke keer opnieuw zetten.
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!loadError.isEmpty())
    {
        QPainter painter(this);
        painter.setPen(Qt::white);
        painter.drawText(rect().adjusted(10, 10, -10, -10), Qt::AlignCenter | Qt::TextWordWrap, loadError);
        return;
    }
    drawParts(false);
    drawLegend();
}

// Achtergrond over het hele scherm (zonder diepte, dus alles komt ervoor) en daarna de schaduw
// onder de voeten, half doorzichtig.
void BodyMapWidget::drawScene(const QMatrix4x4& mvp)
{
    sceneProgram.bind();
    sceneProgram.setUniformValue("uTop", backgroundTop);
    sceneProgram.setUniformValue("uBottom", backgroundBottom);
    sceneProgram.setUniformValue("uGlow", backgroundGlow);
    sceneProgram.setUniformValue("uMvp", mvp);
    sceneVao.bind();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    sceneProgram.setUniformValue("uMode", 0);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    sceneProgram.setUniformValue("uMode", 1);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_CULL_FACE);

    sceneVao.release();
    sceneProgram.release();
}

// Kleurbalk linksonder, zodat je ziet wat de kleuren betekenen.
void BodyMapWidget::drawLegend()
{
    const bool recovery = colorMode == ColorMode::Recovery;
    const QRectF bar(12, height() - 26, 110, 8);
    QLinearGradient gradient(bar.topLeft(), bar.topRight());
    for (const double t : {0.0, 0.5, 1.0})
    {
        const QVector3D c = recovery ? recoveryColor(QDate::currentDate().addDays(-static_cast<int>(t * 3.0)))
                                     : heatColor(t);
        gradient.setColorAt(t, QColor::fromRgbF(c.x(), c.y(), c.z()));
    }

    glDisable(GL_DEPTH_TEST);   // anders tekent QPainter achter het lichaam of valt de balk weg (culling)
    glDisable(GL_CULL_FACE);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(gradient);
    painter.drawRoundedRect(bar, 4, 4);
    painter.setPen(lightBackground ? QColor(40, 48, 58) : QColor(220, 225, 235));
    QFont font = painter.font();
    font.setPointSizeF(8.0);
    painter.setFont(font);
    painter.drawText(QPointF(bar.left(), bar.top() - 4), recovery ? "vandaag" : "weinig");
    const QString right = recovery ? "hersteld" : "veel";
    painter.drawText(QPointF(bar.right() - painter.fontMetrics().horizontalAdvance(right), bar.top() - 4), right);
}

// Tekent alle delen. Bij picking krijgt elk deel een eigen vlakke kleur (zijn nummer), zonder
// licht, zodat pickMuscle() kan uitlezen welk deel onder de muis ligt.
void BodyMapWidget::drawParts(bool picking)
{
    QMatrix4x4 view;
    view.translate(0.0f, 0.0f, -distance);
    view.rotate(pitch, 1.0f, 0.0f, 0.0f);
    view.rotate(yaw, 0.0f, 1.0f, 0.0f);
    view.translate(-target);
    const QMatrix4x4 modelView = view * modelMatrix;
    if (!picking)
    {
        drawScene(projection * modelView);
    }

    program.bind();
    program.setUniformValue("uMvp", projection * modelView);
    program.setUniformValue("uModelView", modelView);
    program.setUniformValue("uNormalMatrix", modelView.normalMatrix());
    program.setUniformValue("uPicking", picking);
    program.setUniformValue("uAlpha", 1.0f);
    program.setUniformValue("uGlow", 0.0f);

    const auto draw = [this, picking](std::size_t i) {
        const Part& part = parts[i];
        const QVector3D color = picking ? QVector3D(static_cast<float>(i + 1) / 255.0f, 0.0f, 0.0f) : colorFor(part);
        program.setUniformValue("uColor", color);
        part.vao->bind();
        glDrawArrays(GL_TRIANGLES, 0, part.vertexCount);
        part.vao->release();
    };

    if (picking || !focused)
    {
        for (std::size_t i = 0; i < parts.size(); ++i)
        {
            draw(i);
        }
        program.release();
        return;
    }

    // Ingezoomd: eerst de gekozen spier, vol en pulserend. Daarna de rest als doorzichtig spook
    // eroverheen, met een rasterpatroon in de shader in plaats van blending. Blending van tientallen
    // lagen over elkaar gaf op sommige videokaarten gekleurde vlekjes.
    const float pulse = 0.25f + 0.2f * std::sin(static_cast<float>(clock.elapsed()) / 300.0f);
    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        if (parts[i].muscle == focused)
        {
            program.setUniformValue("uGlow", pulse);
            draw(i);
        }
    }
    program.setUniformValue("uGlow", 0.0f);
    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        if (parts[i].muscle != focused)
        {
            program.setUniformValue("uAlpha", parts[i].bone ? 0.30f : 0.20f);
            draw(i);
        }
    }
    program.release();
}

QVector3D BodyMapWidget::colorFor(const Part& part) const
{
    if (focused && part.muscle != focused)
    {
        // Ingezoomd: alles behalve de gekozen spier als lichtgrijs spook, zodat die opvalt.
        return QVector3D(0.55f, 0.62f, 0.75f);
    }
    if (part.bone)
    {
        return QVector3D(0.85f, 0.82f, 0.74f);   // botkleur
    }
    if (!part.muscle)
    {
        return QVector3D(0.55f, 0.42f, 0.40f);   // gedempte spierkleur voor spieren buiten het enum
    }
    if (colorMode == ColorMode::Recovery)
    {
        return recoveryColor(infoOf(*part.muscle).lastTrained);
    }
    const auto it = muscleLoads.find(*part.muscle);
    return heatColor(it == muscleLoads.end() ? 0.0 : it->second);
}

// Color picking: het model wordt één keer getekend in een onzichtbare framebuffer, met het
// nummer van elk deel als rode kleur. De pixel onder de muis zegt dan welk deel je aanklikt.
std::optional<Muscle> BodyMapWidget::pickMuscle(const QPoint& position)
{
    if (parts.empty() || parts.size() > 254)
    {
        return std::nullopt;
    }
    makeCurrent();
    const qreal ratio = devicePixelRatioF();
    QOpenGLFramebufferObject fbo(size() * ratio, QOpenGLFramebufferObject::Depth);
    fbo.bind();
    glViewport(0, 0, fbo.width(), fbo.height());
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawParts(true);
    const QImage image = fbo.toImage();
    fbo.release();
    glClearColor(0.11f, 0.13f, 0.17f, 1.0f);
    doneCurrent();

    const QPoint pixel = position * ratio;
    if (!image.rect().contains(pixel))
    {
        return std::nullopt;
    }
    const int index = qRed(image.pixel(pixel)) - 1;
    if (index < 0 || index >= static_cast<int>(parts.size()))
    {
        return std::nullopt;
    }
    return parts[static_cast<std::size_t>(index)].muscle;
}

void BodyMapWidget::mousePressEvent(QMouseEvent* event)
{
    lastMouse = event->position().toPoint();
    pressMouse = lastMouse;
}

// Slepen draait het lichaam: horizontaal rond de lengteas, verticaal een beetje kantelen.
void BodyMapWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton)
    {
        const QPoint delta = event->position().toPoint() - lastMouse;
        yaw += delta.x() * 0.5f;
        pitch = std::clamp(pitch + delta.y() * 0.3f, -45.0f, 45.0f);
        lastMouse = event->position().toPoint();
        update();
    }
}

// Een klik zonder slepen is een keuze: toon naam en belasting van de spier.
void BodyMapWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if ((event->position().toPoint() - pressMouse).manhattanLength() > 4)
    {
        return;
    }
    // Klik naast het lichaam of op een bot: terug naar het hele lichaam.
    const auto muscle = pickMuscle(event->position().toPoint());
    if (!muscle)
    {
        if (focused)
        {
            clearFocus();
        }
        return;
    }
    QToolTip::showText(event->globalPosition().toPoint(),
                       QString("%1: %2 %").arg(muscleName(*muscle)).arg(static_cast<int>(loadOf(*muscle) * 100.0 + 0.5)), this);
    focusMuscle(*muscle);
}

void BodyMapWidget::wheelEvent(QWheelEvent* event)
{
    distance = std::clamp(distance - event->angleDelta().y() / 600.0f, 0.5f, 6.0f);
    update();
}
}
