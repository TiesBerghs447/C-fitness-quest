#include <QtTest>
#include <QTemporaryDir>
#include <stdexcept>
#include "Muscle.h"
#include "ObjLoader.h"

// Tests voor de OBJ-lader van de 3D body map: objectnamen, driehoeken, normalen en foute bestanden.
class TstObjLoader : public QObject
{
    Q_OBJECT
private slots:
    void quadBecomesTwoTriangles();
    void objectsWithSameNameAreMerged();
    void missingNormalIsCalculated();
    void wrongIndexThrows();
    void missingFileThrows();
    void bundledModelHasEveryMuscle();
};

// Een vierkant (4 hoeken) wordt 2 driehoeken = 6 hoekpunten van 6 floats.
void TstObjLoader::quadBecomesTwoTriangles()
{
    const auto meshes = fq::ObjLoader::parse("o Chest\n"
                                             "v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\n"
                                             "vn 0 0 1\n"
                                             "f 1//1 2//1 3//1 4//1\n");
    QCOMPARE(meshes.size(), std::size_t(1));
    const fq::Mesh& mesh = meshes.at("Chest");
    QCOMPARE(mesh.vertexCount(), 6);
    QCOMPARE(mesh.vertices[5], 1.0f);   // normaal z van het eerste hoekpunt
}

// Linker- en rechterspier hebben dezelfde naam en worden één Mesh.
void TstObjLoader::objectsWithSameNameAreMerged()
{
    const auto meshes = fq::ObjLoader::parse("v 0 0 0\nv 1 0 0\nv 0 1 0\n"
                                             "o Biceps\nf 1 2 3\n"
                                             "o Body\nf 1 2 3\n"
                                             "o Biceps\nf -3 -2 -1\n");
    QCOMPARE(meshes.size(), std::size_t(2));
    QCOMPARE(meshes.at("Biceps").vertexCount(), 6);
    QCOMPARE(meshes.at("Body").vertexCount(), 3);
}

// Zonder "vn" rekent de lader de normaal van de driehoek uit: hier recht naar voren (z = 1).
void TstObjLoader::missingNormalIsCalculated()
{
    const auto meshes = fq::ObjLoader::parse("v 0 0 0\nv 2 0 0\nv 0 2 0\nf 1 2 3\n");
    const fq::Mesh& mesh = meshes.at("default");
    QCOMPARE(mesh.vertices[3], 0.0f);
    QCOMPARE(mesh.vertices[4], 0.0f);
    QCOMPARE(mesh.vertices[5], 1.0f);
}

void TstObjLoader::wrongIndexThrows()
{
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, fq::ObjLoader::parse("v 0 0 0\nf 1 2 3\n"));
}

void TstObjLoader::missingFileThrows()
{
    QTemporaryDir dir;
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, fq::ObjLoader::load(dir.filePath("bestaat-niet.obj")));
}

// Het model dat met de app meekomt moet een object hebben voor elke spier uit het Muscle-enum.
void TstObjLoader::bundledModelHasEveryMuscle()
{
    const auto meshes = fq::ObjLoader::load(QFINDTESTDATA("../../resources/models/body.obj"));
    for (const fq::Muscle muscle : fq::AllMuscles)
    {
        const char* name = fq::muscleKey(muscle);
        QVERIFY2(meshes.count(name) == 1, name);
        QVERIFY2(meshes.at(name).vertexCount() > 0, name);
    }
    QVERIFY(meshes.count("Bone") == 1);
}

QTEST_APPLESS_MAIN(TstObjLoader)
#include "tst_objloader.moc"
