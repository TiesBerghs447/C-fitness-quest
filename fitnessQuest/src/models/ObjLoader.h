#ifndef OBJLOADER_H
#define OBJLOADER_H

#include <map>
#include <string>
#include <vector>
#include <QString>

namespace fq
{
// Eén 3D-object uit een OBJ-bestand, klaar om naar de GPU te sturen: per hoekpunt zes floats
// achter elkaar (x, y, z, nx, ny, nz). Drie hoekpunten na elkaar vormen één driehoek.
struct Mesh
{
    std::vector<float> vertices;

    int vertexCount() const { return static_cast<int>(vertices.size() / 6); }
};

// Leest Wavefront OBJ-bestanden (tekst): regels "o naam", "v x y z", "vn x y z" en "f ...".
// Vlakken met meer dan drie hoeken worden in driehoeken geknipt. Ontbreken de normalen, dan
// rekent de lader zelf een normaal per driehoek uit.
class ObjLoader
{
public:
    // Elk object krijgt zijn naam als sleutel. Objecten met dezelfde naam (bv. linker- en
    // rechterborstspier, allebei "Chest") worden samengevoegd tot één Mesh.
    static std::map<std::string, Mesh> load(const QString& filePath);
    static std::map<std::string, Mesh> parse(const QString& text);
};
}

#endif // OBJLOADER_H
