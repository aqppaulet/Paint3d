#pragma once

#include <string>

#include "Math3D.h"

namespace lab7 {

enum class ObjectType {
    Cube,
    Sphere,
    Torus,
    Teapot
};

struct SceneObject {
    int id = 0;
    ObjectType type = ObjectType::Cube;
    Vec3 position;
    Vec3 rotation;
    Vec3 scale = {1.0f, 1.0f, 1.0f};
    Vec3 color = {1.0f, 1.0f, 1.0f};
};

std::string typeToString(ObjectType type);
bool stringToType(const std::string& text, ObjectType& type);
float objectBaseRadius(ObjectType type);
Vec3 paletteColor(int index);

} // namespace lab7
