#pragma once

#include <vector>

#include "EditorTypes.h"
#include "SceneObject.h"

namespace lab7 {

class Scene {
public:
    SceneObject& createObject(ObjectType type);
    void createInitialScene();

    SceneObject* selectedObject();
    const SceneObject* selectedObject() const;
    int selectedIndex() const { return selectedIndex_; }
    int selectedId() const;

    SceneObject* selectNext(int direction);
    int selectByRay(Vec3 origin, Vec3 direction);
    SceneObject* duplicateSelected();
    bool deleteSelected(int& removedId);
    bool applyTransformToSelected(EditMode mode, int axis, float sign);

    void replaceObjects(const std::vector<SceneObject>& objects, int selectedId);

    const std::vector<SceneObject>& objects() const { return objects_; }
    bool empty() const { return objects_.empty(); }
    int count() const { return static_cast<int>(objects_.size()); }

private:
    Vec3 defaultPositionForNewObject() const;

    std::vector<SceneObject> objects_;
    int nextObjectId_ = 1;
    int selectedIndex_ = -1;
};

} // namespace lab7
