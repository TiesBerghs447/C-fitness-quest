#include "ObjLoader.h"

#include <QFile>
#include <QStringList>
#include <QTextStream>
#include <array>
#include <cmath>
#include <stdexcept>

namespace fq
{
namespace
{
using Vec3 = std::array<float, 3>;

// Een index uit een "f"-regel omzetten naar een plek in de lijst. OBJ telt vanaf 1, en een
// negatieve index telt terug vanaf het laatst gelezen punt.
int toIndex(const QString& part, std::size_t count, int lineNumber)
{
    bool ok = false;
    const int value = part.toInt(&ok);
    const int index = value > 0 ? value - 1 : static_cast<int>(count) + value;
    if (!ok || value == 0 || index < 0 || index >= static_cast<int>(count))
    {
        throw std::runtime_error("OBJ-bestand is beschadigd: verkeerde index op regel "
                                 + std::to_string(lineNumber));
    }
    return index;
}

Vec3 faceNormal(const Vec3& a, const Vec3& b, const Vec3& c)
{
    const Vec3 u{b[0] - a[0], b[1] - a[1], b[2] - a[2]};
    const Vec3 v{c[0] - a[0], c[1] - a[1], c[2] - a[2]};
    Vec3 n{u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
    const float length = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    if (length > 0.0f)
    {
        for (float& value : n)
        {
            value /= length;
        }
    }
    return n;
}
}

// Vereiste 47: useful usage of (modern) file-I/O
// Het 3D-model wordt uit een tekstbestand gelezen. QFile werkt ook met ":/"-paden, dus het
// model kan in de Qt-resource van het programma zelf zitten.
std::map<std::string, Mesh> ObjLoader::load(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        throw std::runtime_error("OBJ-bestand kan niet geopend worden: " + filePath.toStdString());
    }
    return parse(QTextStream(&file).readAll());
}

std::map<std::string, Mesh> ObjLoader::parse(const QString& text)
{
    std::vector<Vec3> positions;
    std::vector<Vec3> normals;
    std::map<std::string, Mesh> meshes;
    std::string current = "default";

    const QStringList lines = text.split('\n');
    for (int lineNumber = 1; lineNumber <= lines.size(); ++lineNumber)
    {
        const QString line = lines[lineNumber - 1].trimmed();
        const QStringList parts = line.split(' ', Qt::SkipEmptyParts);
        if (parts.isEmpty() || parts[0].startsWith('#'))
        {
            continue;
        }

        const QString& type = parts[0];
        if ((type == "o" || type == "g") && parts.size() >= 2)
        {
            current = parts[1].toStdString();
        }
        else if ((type == "v" || type == "vn") && parts.size() >= 4)
        {
            const Vec3 value{parts[1].toFloat(), parts[2].toFloat(), parts[3].toFloat()};
            (type == "v" ? positions : normals).push_back(value);
        }
        else if (type == "f")
        {
            if (parts.size() < 4)
            {
                throw std::runtime_error("OBJ-bestand is beschadigd: vlak met minder dan 3 hoeken op regel "
                                         + std::to_string(lineNumber));
            }

            // Elke hoek is "v", "v/vt", "v//vn" of "v/vt/vn". We bewaren punt en (eventueel) normaal.
            std::vector<int> pointIndex;
            std::vector<int> normalIndex;
            for (int i = 1; i < parts.size(); ++i)
            {
                const QStringList corner = parts[i].split('/');
                pointIndex.push_back(toIndex(corner[0], positions.size(), lineNumber));
                normalIndex.push_back(corner.size() >= 3 && !corner[2].isEmpty()
                                          ? toIndex(corner[2], normals.size(), lineNumber)
                                          : -1);
            }

            // Een vlak met n hoeken wordt een waaier van n - 2 driehoeken rond de eerste hoek.
            Mesh& mesh = meshes[current];
            for (std::size_t i = 1; i + 1 < pointIndex.size(); ++i)
            {
                const std::array<std::size_t, 3> corners{0, i, i + 1};
                const Vec3 flat = faceNormal(positions[pointIndex[0]], positions[pointIndex[i]],
                                             positions[pointIndex[i + 1]]);
                for (std::size_t c : corners)
                {
                    const Vec3& p = positions[pointIndex[c]];
                    const Vec3& n = normalIndex[c] >= 0 ? normals[normalIndex[c]] : flat;
                    mesh.vertices.insert(mesh.vertices.end(), {p[0], p[1], p[2], n[0], n[1], n[2]});
                }
            }
        }
    }
    return meshes;
}
}
