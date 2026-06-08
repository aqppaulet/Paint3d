#include "EditorTypes.h"

namespace lab7 {

std::string editModeToString(EditMode mode) {
    switch (mode) {
        case EditMode::Translate: return "Traslacion";
        case EditMode::Rotate: return "Rotacion";
        case EditMode::Scale: return "Escalamiento";
    }
    return "Edicion";
}

char axisName(int axis) {
    return axis == 0 ? 'X' : (axis == 1 ? 'Y' : 'Z');
}

Vec3 axisVector(int axis) {
    if (axis == 0) {
        return {1.0f, 0.0f, 0.0f};
    }
    if (axis == 1) {
        return {0.0f, 1.0f, 0.0f};
    }
    return {0.0f, 0.0f, 1.0f};
}

} // namespace lab7
