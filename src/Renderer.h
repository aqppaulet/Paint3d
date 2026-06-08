#pragma once

#include <string>

#include "Camera.h"
#include "EditorTypes.h"
#include "Projection.h"
#include "Scene.h"

namespace lab7 {

struct RenderState {
    int windowWidth = 1280;
    int windowHeight = 720;
    bool wireframeMode = false;
    EditMode editMode = EditMode::Translate;
    int activeAxis = 0;
    std::string statusText;
    int statusTicks = 0;
};

class Renderer {
public:
    void render(const Scene& scene, const Camera& camera, const ProjectionSettings& projection, const RenderState& state);

private:
    void applyProjection(const ProjectionSettings& projection, int width, int height);
    void applyCamera(const Camera& camera);
    void configureLighting();
    void drawGrid();
    void drawGizmo();
    void drawObjects(const Scene& scene, bool wireframeMode);
    void drawOverlayPanel(const Scene& scene, const ProjectionSettings& projection, const RenderState& state);
};

} // namespace lab7
