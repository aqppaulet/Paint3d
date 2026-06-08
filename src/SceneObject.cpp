#include "SceneObject.h"

namespace lab7 {

std::string typeToString(ObjectType type) {
    switch (type) {
        case ObjectType::Cube: return "Cubo";
        case ObjectType::Sphere: return "Esfera";
        case ObjectType::Torus: return "Toro";
        case ObjectType::Teapot: return "Tetera";
    }
    return "Objeto";
}

bool stringToType(const std::string& text, ObjectType& type) {
    if (text == "Cubo" || text == "Cube") {
        type = ObjectType::Cube;
        return true;
    }
    if (text == "Esfera" || text == "Sphere") {
        type = ObjectType::Sphere;
        return true;
    }
    if (text == "Toro" || text == "Torus") {
        type = ObjectType::Torus;
        return true;
    }
    if (text == "Tetera" || text == "Teapot") {
        type = ObjectType::Teapot;
        return true;
    }
    return false;
}

float objectBaseRadius(ObjectType type) {
    switch (type) {
        case ObjectType::Cube: return 1.05f;
        case ObjectType::Sphere: return 0.75f;
        case ObjectType::Torus: return 0.85f;
        case ObjectType::Teapot: return 0.95f;
    }
    return 1.0f;
}

Vec3 paletteColor(int index) {
    static const Vec3 palette[] = {
        {0.90f, 0.25f, 0.22f},
        {0.18f, 0.62f, 0.95f},
        {0.25f, 0.80f, 0.42f},
        {0.95f, 0.72f, 0.20f},
        {0.72f, 0.35f, 0.95f},
        {0.95f, 0.42f, 0.58f},
        {0.22f, 0.84f, 0.80f},
        {0.85f, 0.85f, 0.88f}
    };
    return palette[index % (sizeof(palette) / sizeof(palette[0]))];
}

} // namespace lab7
