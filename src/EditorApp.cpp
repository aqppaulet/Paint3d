#include "EditorApp.h"

#include <GL/freeglut.h>

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>

namespace lab7 {

namespace {

constexpr const char* SCENE_FILE = "scene_lab7.txt";
EditorApp* activeApp = nullptr;

void displayCallback() {
    activeApp->display();
}

void reshapeCallback(int width, int height) {
    activeApp->reshape(width, height);
}

void keyboardCallback(unsigned char key, int x, int y) {
    activeApp->keyboard(key, x, y);
}

void specialKeyboardCallback(int key, int x, int y) {
    activeApp->specialKeyboard(key, x, y);
}

void mouseButtonCallback(int button, int state, int x, int y) {
    activeApp->mouseButton(button, state, x, y);
}

void mouseWheelCallback(int wheel, int direction, int x, int y) {
    activeApp->mouseWheel(wheel, direction, x, y);
}

void mouseMotionCallback(int x, int y) {
    activeApp->mouseMotion(x, y);
}

void idleCallback() {
    activeApp->idle();
}

} // namespace

void EditorApp::run(int argc, char** argv) {
    activeApp = this;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth_, windowHeight_);
    glutCreateWindow("Lab 7 - Editor Grafico 3D OpenGL");

    initializeOpenGL();
    createInitialScene();

    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);
    glutSpecialFunc(specialKeyboardCallback);
    glutMouseFunc(mouseButtonCallback);
    glutMouseWheelFunc(mouseWheelCallback);
    glutMotionFunc(mouseMotionCallback);
    glutIdleFunc(idleCallback);

    glutMainLoop();
}

void EditorApp::display() {
    renderer_.render(scene_, camera_, projection_, renderState());

    if (statusTicks_ > 0) {
        --statusTicks_;
    }
}

void EditorApp::reshape(int width, int height) {
    windowWidth_ = std::max(1, width);
    windowHeight_ = std::max(1, height);
    glViewport(0, 0, windowWidth_, windowHeight_);
    glutPostRedisplay();
}

void EditorApp::keyboard(unsigned char key, int, int) {
    switch (key) {
        case 27:
            std::exit(0);
            break;
        case '1':
            createObject(ObjectType::Cube);
            break;
        case '2':
            createObject(ObjectType::Sphere);
            break;
        case '3':
            createObject(ObjectType::Torus);
            break;
        case '4':
            createObject(ObjectType::Teapot);
            break;
        case '\t':
            selectNextObject(1);
            break;
        case 'g':
        case 'G':
            editMode_ = EditMode::Translate;
            setStatus("Modo traslacion");
            break;
        case 'r':
        case 'R':
            editMode_ = EditMode::Rotate;
            setStatus("Modo rotacion");
            break;
        case 's':
        case 'S':
            editMode_ = EditMode::Scale;
            setStatus("Modo escalamiento");
            break;
        case 'x':
        case 'X':
            activeAxis_ = 0;
            setStatus("Eje X activo");
            break;
        case 'y':
        case 'Y':
            activeAxis_ = 1;
            setStatus("Eje Y activo");
            break;
        case 'z':
        case 'Z':
            activeAxis_ = 2;
            setStatus("Eje Z activo");
            break;
        case '+':
        case '=':
            applySelectedTransform(1.0f);
            break;
        case '-':
        case '_':
            applySelectedTransform(-1.0f);
            break;
        case '[':
            projection_.fov = std::max(15.0f, projection_.fov - 2.0f);
            setStatus("FOV reducido");
            break;
        case ']':
            projection_.fov = std::min(110.0f, projection_.fov + 2.0f);
            setStatus("FOV aumentado");
            break;
        case ',':
            projection_.nearPlane = std::max(0.01f, projection_.nearPlane - 0.05f);
            setStatus("Plano cercano reducido");
            break;
        case '.':
            projection_.nearPlane = std::min(projection_.farPlane - 1.0f, projection_.nearPlane + 0.05f);
            setStatus("Plano cercano aumentado");
            break;
        case ';':
            projection_.farPlane = std::max(projection_.nearPlane + 5.0f, projection_.farPlane - 5.0f);
            setStatus("Plano lejano reducido");
            break;
        case '\'':
            projection_.farPlane += 5.0f;
            setStatus("Plano lejano aumentado");
            break;
        case 't':
        case 'T':
            wireframeMode_ = !wireframeMode_;
            setStatus(wireframeMode_ ? "Modo wireframe" : "Modo solido");
            break;
        case 'v':
        case 'V':
            duplicateSelectedObject();
            break;
        case 'm':
        case 'M':
            saveScene();
            break;
        case 'l':
        case 'L':
            loadScene();
            break;
        case 8:
        case 127:
            deleteSelectedObject();
            break;
        default:
            break;
    }
    glutPostRedisplay();
}

void EditorApp::specialKeyboard(int key, int, int) {
    constexpr float cameraStep = 0.35f;

    switch (key) {
        case GLUT_KEY_UP:
            camera_.moveForward(cameraStep);
            setStatus("Camara adelante");
            break;
        case GLUT_KEY_DOWN:
            camera_.moveForward(-cameraStep);
            setStatus("Camara atras");
            break;
        case GLUT_KEY_LEFT:
            camera_.moveRight(-cameraStep);
            setStatus("Camara lateral izquierda");
            break;
        case GLUT_KEY_RIGHT:
            camera_.moveRight(cameraStep);
            setStatus("Camara lateral derecha");
            break;
        case GLUT_KEY_PAGE_UP:
            camera_.moveVertical(cameraStep);
            setStatus("Camara arriba");
            break;
        case GLUT_KEY_PAGE_DOWN:
            camera_.moveVertical(-cameraStep);
            setStatus("Camara abajo");
            break;
        case GLUT_KEY_HOME:
            camera_.zoom(-0.5f);
            setStatus("Zoom acercar");
            break;
        case GLUT_KEY_END:
            camera_.zoom(0.5f);
            setStatus("Zoom alejar");
            break;
        case GLUT_KEY_DELETE:
            deleteSelectedObject();
            break;
        default:
            break;
    }
    glutPostRedisplay();
}

void EditorApp::mouseButton(int button, int state, int x, int y) {
    if (button == 3 && state == GLUT_DOWN) {
        camera_.zoom(-0.45f);
        setStatus("Zoom con rueda");
        glutPostRedisplay();
        return;
    }
    if (button == 4 && state == GLUT_DOWN) {
        camera_.zoom(0.45f);
        setStatus("Zoom con rueda");
        glutPostRedisplay();
        return;
    }

    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    if (state == GLUT_DOWN) {
        leftMouseDown_ = true;
        leftMouseMoved_ = false;
        mouseDownX_ = x;
        mouseDownY_ = y;
        lastMouseX_ = x;
        lastMouseY_ = y;
    } else {
        leftMouseDown_ = false;
        int dx = x - mouseDownX_;
        int dy = y - mouseDownY_;
        if (!leftMouseMoved_ && dx * dx + dy * dy < 25) {
            selectObjectAt(x, y);
        }
    }
    glutPostRedisplay();
}

void EditorApp::mouseWheel(int, int direction, int, int) {
    camera_.zoom(direction > 0 ? -0.45f : 0.45f);
    setStatus("Zoom con rueda");
    glutPostRedisplay();
}

void EditorApp::mouseMotion(int x, int y) {
    if (!leftMouseDown_) {
        return;
    }

    int dx = x - lastMouseX_;
    int dy = y - lastMouseY_;
    int totalDx = x - mouseDownX_;
    int totalDy = y - mouseDownY_;
    if (totalDx * totalDx + totalDy * totalDy >= 25) {
        leftMouseMoved_ = true;
    }

    camera_.orbit(static_cast<float>(-dx) * 0.35f, static_cast<float>(dy) * 0.25f);
    lastMouseX_ = x;
    lastMouseY_ = y;
    glutPostRedisplay();
}

void EditorApp::idle() {
    if (statusTicks_ > 0) {
        glutPostRedisplay();
    }
}

void EditorApp::initializeOpenGL() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
}

void EditorApp::setStatus(const std::string& text) {
    statusText_ = text;
    statusTicks_ = 180;
}

void EditorApp::createInitialScene() {
    scene_.createInitialScene();
    setStatus("Escena inicial lista");
}

void EditorApp::createObject(ObjectType type) {
    SceneObject& object = scene_.createObject(type);

    std::ostringstream message;
    message << "Creado " << typeToString(type) << " #" << object.id;
    setStatus(message.str());
}

void EditorApp::selectNextObject(int direction) {
    SceneObject* object = scene_.selectNext(direction);
    if (!object) {
        setStatus("No hay objetos para seleccionar");
        return;
    }

    std::ostringstream message;
    message << "Seleccionado #" << object->id << " " << typeToString(object->type);
    setStatus(message.str());
}

void EditorApp::duplicateSelectedObject() {
    SceneObject* object = scene_.duplicateSelected();
    if (!object) {
        setStatus("No hay objeto seleccionado para duplicar");
        return;
    }

    std::ostringstream message;
    message << "Duplicado como #" << object->id;
    setStatus(message.str());
}

void EditorApp::deleteSelectedObject() {
    int removedId = -1;
    if (!scene_.deleteSelected(removedId)) {
        setStatus("No hay objeto seleccionado para eliminar");
        return;
    }

    std::ostringstream message;
    message << "Eliminado objeto #" << removedId;
    setStatus(message.str());
}

void EditorApp::applySelectedTransform(float sign) {
    if (!scene_.applyTransformToSelected(editMode_, activeAxis_, sign)) {
        setStatus("Seleccione un objeto antes de editar");
        return;
    }

    std::ostringstream message;
    message << editModeToString(editMode_) << " eje " << axisName(activeAxis_);
    setStatus(message.str());
}

void EditorApp::selectObjectAt(int mouseX, int mouseY) {
    if (scene_.empty()) {
        setStatus("No hay objetos en la escena");
        return;
    }

    float ndcX = (2.0f * static_cast<float>(mouseX) / static_cast<float>(windowWidth_)) - 1.0f;
    float ndcY = 1.0f - (2.0f * static_cast<float>(mouseY) / static_cast<float>(windowHeight_));
    float aspect = static_cast<float>(windowWidth_) / static_cast<float>(windowHeight_);
    float tanHalfFov = std::tan(degToRad(projection_.fov) * 0.5f);

    Vec3 rayOrigin = camera_.eye();
    Vec3 rayDirection = normalize(
        camera_.forward()
        + camera_.right() * (ndcX * tanHalfFov * aspect)
        + camera_.up() * (ndcY * tanHalfFov)
    );

    int selectedIndex = scene_.selectByRay(rayOrigin, rayDirection);
    const SceneObject* object = scene_.selectedObject();
    if (selectedIndex >= 0 && object) {
        std::ostringstream message;
        message << "Seleccionado con mouse #" << object->id << " " << typeToString(object->type);
        setStatus(message.str());
    } else {
        setStatus("Click sin objeto");
    }
}

void EditorApp::saveScene() {
    std::ofstream file(SCENE_FILE);
    if (!file) {
        setStatus("No se pudo guardar scene_lab7.txt");
        return;
    }

    Vec3 target = camera_.target();
    file << "LAB7_SCENE 1\n";
    file << "selected " << scene_.selectedId() << "\n";
    file << "camera "
         << target.x << ' ' << target.y << ' ' << target.z << ' '
         << camera_.distance() << ' ' << camera_.yaw() << ' ' << camera_.pitch() << "\n";
    file << "projection " << projection_.fov << ' ' << projection_.nearPlane << ' ' << projection_.farPlane << "\n";
    file << "objects " << scene_.objects().size() << "\n";

    for (const SceneObject& object : scene_.objects()) {
        file << object.id << ' ' << typeToString(object.type) << ' '
             << object.position.x << ' ' << object.position.y << ' ' << object.position.z << ' '
             << object.rotation.x << ' ' << object.rotation.y << ' ' << object.rotation.z << ' '
             << object.scale.x << ' ' << object.scale.y << ' ' << object.scale.z << ' '
             << object.color.x << ' ' << object.color.y << ' ' << object.color.z << "\n";
    }

    setStatus("Escena guardada en scene_lab7.txt");
}

void EditorApp::loadScene() {
    std::ifstream file(SCENE_FILE);
    if (!file) {
        setStatus("No se encontro scene_lab7.txt");
        return;
    }

    std::string header;
    int version = 0;
    file >> header >> version;
    if (header != "LAB7_SCENE") {
        setStatus("Archivo de escena invalido");
        return;
    }

    std::vector<SceneObject> loadedObjects;
    int selectedId = -1;
    Vec3 target;
    float distance = 10.0f;
    float yaw = 42.0f;
    float pitch = -24.0f;
    std::string label;
    size_t objectCount = 0;

    file >> label >> selectedId;
    if (label != "selected") {
        setStatus("Escena invalida: selected");
        return;
    }

    file >> label >> target.x >> target.y >> target.z >> distance >> yaw >> pitch;
    if (label != "camera") {
        setStatus("Escena invalida: camera");
        return;
    }

    file >> label >> projection_.fov >> projection_.nearPlane >> projection_.farPlane;
    if (label != "projection") {
        setStatus("Escena invalida: projection");
        return;
    }

    file >> label >> objectCount;
    if (label != "objects") {
        setStatus("Escena invalida: objects");
        return;
    }

    for (size_t i = 0; i < objectCount; ++i) {
        SceneObject object;
        std::string typeText;
        file >> object.id >> typeText
             >> object.position.x >> object.position.y >> object.position.z
             >> object.rotation.x >> object.rotation.y >> object.rotation.z
             >> object.scale.x >> object.scale.y >> object.scale.z
             >> object.color.x >> object.color.y >> object.color.z;
        if (!file || !stringToType(typeText, object.type)) {
            setStatus("No se pudo leer un objeto de la escena");
            return;
        }
        loadedObjects.push_back(object);
    }

    scene_.replaceObjects(loadedObjects, selectedId);
    camera_.setState(target, distance, yaw, pitch);
    projection_.fov = std::clamp(projection_.fov, 15.0f, 110.0f);
    projection_.nearPlane = std::clamp(projection_.nearPlane, 0.01f, 20.0f);
    projection_.farPlane = std::max(projection_.nearPlane + 5.0f, projection_.farPlane);

    setStatus("Escena cargada desde scene_lab7.txt");
}

RenderState EditorApp::renderState() const {
    return {
        windowWidth_,
        windowHeight_,
        wireframeMode_,
        editMode_,
        activeAxis_,
        statusText_,
        statusTicks_
    };
}

} // namespace lab7
