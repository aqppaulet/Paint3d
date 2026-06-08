#include "Scene.h"

#include <algorithm>

namespace lab7 {

namespace {

float maxScale(Vec3 scale) {
    return std::max(scale.x, std::max(scale.y, scale.z));
}

bool rayIntersectsSphere(Vec3 origin, Vec3 direction, Vec3 center, float radius, float& tHit) {
    Vec3 oc = origin - center;
    float b = 2.0f * dot(oc, direction);
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - 4.0f * c;
    if (discriminant < 0.0f) {
        return false;
    }

    float sqrtDisc = std::sqrt(discriminant);
    float t0 = (-b - sqrtDisc) * 0.5f;
    float t1 = (-b + sqrtDisc) * 0.5f;
    tHit = t0 > 0.0f ? t0 : t1;
    return tHit > 0.0f;
}

} // namespace

SceneObject& Scene::createObject(ObjectType type) {
    SceneObject object;
    object.id = nextObjectId_++;
    object.type = type;
    object.position = defaultPositionForNewObject();
    object.rotation = {0.0f, 0.0f, 0.0f};
    object.scale = {1.0f, 1.0f, 1.0f};
    object.color = paletteColor(object.id - 1);

    objects_.push_back(object);
    selectedIndex_ = static_cast<int>(objects_.size()) - 1;
    return objects_.back();
}

void Scene::createInitialScene() {
    createObject(ObjectType::Cube);
    createObject(ObjectType::Sphere);
    createObject(ObjectType::Torus);
    createObject(ObjectType::Teapot);
    selectedIndex_ = 0;
}

SceneObject* Scene::selectedObject() {
    if (selectedIndex_ < 0 || selectedIndex_ >= static_cast<int>(objects_.size())) {
        return nullptr;
    }
    return &objects_[selectedIndex_];
}

const SceneObject* Scene::selectedObject() const {
    if (selectedIndex_ < 0 || selectedIndex_ >= static_cast<int>(objects_.size())) {
        return nullptr;
    }
    return &objects_[selectedIndex_];
}

int Scene::selectedId() const {
    const SceneObject* object = selectedObject();
    return object ? object->id : -1;
}

SceneObject* Scene::selectNext(int direction) {
    if (objects_.empty()) {
        selectedIndex_ = -1;
        return nullptr;
    }

    selectedIndex_ += direction;
    if (selectedIndex_ < 0) {
        selectedIndex_ = static_cast<int>(objects_.size()) - 1;
    }
    if (selectedIndex_ >= static_cast<int>(objects_.size())) {
        selectedIndex_ = 0;
    }
    return selectedObject();
}

int Scene::selectByRay(Vec3 origin, Vec3 direction) {
    int bestIndex = -1;
    float bestT = 1.0e30f;

    for (int i = 0; i < static_cast<int>(objects_.size()); ++i) {
        const SceneObject& object = objects_[i];
        float radius = objectBaseRadius(object.type) * maxScale(object.scale);
        float tHit = 0.0f;
        if (rayIntersectsSphere(origin, direction, object.position, radius, tHit) && tHit < bestT) {
            bestT = tHit;
            bestIndex = i;
        }
    }

    selectedIndex_ = bestIndex;
    return selectedIndex_;
}

SceneObject* Scene::duplicateSelected() {
    SceneObject* source = selectedObject();
    if (!source) {
        return nullptr;
    }

    SceneObject clone = *source;
    clone.id = nextObjectId_++;
    clone.position = clone.position + Vec3{0.55f, 0.20f, 0.55f};
    clone.color = paletteColor(clone.id - 1);
    objects_.push_back(clone);
    selectedIndex_ = static_cast<int>(objects_.size()) - 1;
    return &objects_.back();
}

bool Scene::deleteSelected(int& removedId) {
    if (objects_.empty() || selectedIndex_ < 0) {
        return false;
    }

    removedId = objects_[selectedIndex_].id;
    objects_.erase(objects_.begin() + selectedIndex_);
    if (objects_.empty()) {
        selectedIndex_ = -1;
    } else if (selectedIndex_ >= static_cast<int>(objects_.size())) {
        selectedIndex_ = static_cast<int>(objects_.size()) - 1;
    }
    return true;
}

bool Scene::applyTransformToSelected(EditMode mode, int axis, float sign) {
    SceneObject* object = selectedObject();
    if (!object) {
        return false;
    }

    Vec3 editAxis = axisVector(axis);
    if (mode == EditMode::Translate) {
        object->position = object->position + editAxis * (0.20f * sign);
    } else if (mode == EditMode::Rotate) {
        object->rotation = object->rotation + editAxis * (5.0f * sign);
    } else {
        Vec3 delta = editAxis * (0.10f * sign);
        object->scale.x = std::max(0.10f, object->scale.x + delta.x);
        object->scale.y = std::max(0.10f, object->scale.y + delta.y);
        object->scale.z = std::max(0.10f, object->scale.z + delta.z);
    }

    return true;
}

void Scene::replaceObjects(const std::vector<SceneObject>& objects, int selectedId) {
    objects_ = objects;

    int maxId = 0;
    for (const SceneObject& object : objects_) {
        maxId = std::max(maxId, object.id);
    }
    nextObjectId_ = maxId + 1;

    selectedIndex_ = -1;
    for (int i = 0; i < static_cast<int>(objects_.size()); ++i) {
        if (objects_[i].id == selectedId) {
            selectedIndex_ = i;
            break;
        }
    }
    if (selectedIndex_ < 0 && !objects_.empty()) {
        selectedIndex_ = 0;
    }
}

Vec3 Scene::defaultPositionForNewObject() const {
    int index = static_cast<int>(objects_.size());
    int column = index % 5;
    int row = index / 5;
    return {(column - 2) * 2.2f, 0.8f, -row * 2.2f};
}

} // namespace lab7
