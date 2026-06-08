#pragma once

#include <string>

#include "Camera.h"
#include "Projection.h"
#include "Renderer.h"
#include "Scene.h"

namespace lab7 {

class EditorApp {
public:
    void run(int argc, char** argv);

    void display();
    void reshape(int width, int height);
    void keyboard(unsigned char key, int x, int y);
    void specialKeyboard(int key, int x, int y);
    void mouseButton(int button, int state, int x, int y);
    void mouseWheel(int wheel, int direction, int x, int y);
    void mouseMotion(int x, int y);
    void idle();

private:
    void initializeOpenGL();
    void setStatus(const std::string& text);
    void createInitialScene();
    void createObject(ObjectType type);
    void selectNextObject(int direction);
    void duplicateSelectedObject();
    void deleteSelectedObject();
    void applySelectedTransform(float sign);
    void selectObjectAt(int mouseX, int mouseY);
    void saveScene();
    void loadScene();
    RenderState renderState() const;

    Scene scene_;
    Camera camera_;
    ProjectionSettings projection_;
    Renderer renderer_;

    int windowWidth_ = 1280;
    int windowHeight_ = 720;

    bool wireframeMode_ = false;
    EditMode editMode_ = EditMode::Translate;
    int activeAxis_ = 0;

    bool leftMouseDown_ = false;
    bool leftMouseMoved_ = false;
    int mouseDownX_ = 0;
    int mouseDownY_ = 0;
    int lastMouseX_ = 0;
    int lastMouseY_ = 0;

    std::string statusText_;
    int statusTicks_ = 0;
};

} // namespace lab7
