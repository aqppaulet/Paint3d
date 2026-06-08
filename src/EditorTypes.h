#pragma once

#include <string>

#include "Math3D.h"

namespace lab7 {

enum class EditMode {
    Translate,
    Rotate,
    Scale
};

std::string editModeToString(EditMode mode);
char axisName(int axis);
Vec3 axisVector(int axis);

} // namespace lab7
