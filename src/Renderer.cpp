#include "Renderer.h"

#include <GL/freeglut.h>
#include <GL/glu.h>

#include <iomanip>
#include <sstream>

namespace lab7 {

namespace {

void drawText2D(float x, float y, const std::string& text) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, c);
    }
}

void drawText3D(float x, float y, float z, const std::string& text) {
    glRasterPos3f(x, y, z);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void drawShape(ObjectType type, bool solid) {
    switch (type) {
        case ObjectType::Cube:
            solid ? glutSolidCube(1.2) : glutWireCube(1.2);
            break;
        case ObjectType::Sphere:
            solid ? glutSolidSphere(0.70, 36, 18) : glutWireSphere(0.70, 24, 12);
            break;
        case ObjectType::Torus:
            solid ? glutSolidTorus(0.22, 0.55, 24, 48) : glutWireTorus(0.22, 0.55, 16, 32);
            break;
        case ObjectType::Teapot:
            solid ? glutSolidTeapot(0.62) : glutWireTeapot(0.62);
            break;
    }
}

void applyObjectTransform(const SceneObject& object, float outlineScale = 1.0f) {
    glTranslatef(object.position.x, object.position.y, object.position.z);
    glRotatef(object.rotation.x, 1.0f, 0.0f, 0.0f);
    glRotatef(object.rotation.y, 0.0f, 1.0f, 0.0f);
    glRotatef(object.rotation.z, 0.0f, 0.0f, 1.0f);
    glScalef(object.scale.x * outlineScale, object.scale.y * outlineScale, object.scale.z * outlineScale);
}

void drawAxisCone(float x, float y, float z, float rotX, float rotY, float rotZ) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);
    glutSolidCone(0.07, 0.26, 16, 6);
    glPopMatrix();
}

} // namespace

void Renderer::render(const Scene& scene, const Camera& camera, const ProjectionSettings& projection, const RenderState& state) {
    glClearColor(0.08f, 0.09f, 0.11f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    applyProjection(projection, state.windowWidth, state.windowHeight);
    applyCamera(camera);
    configureLighting();

    drawGrid();
    drawGizmo();

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    drawObjects(scene, state.wireframeMode);

    drawOverlayPanel(scene, projection, state);
    glutSwapBuffers();
}

void Renderer::applyProjection(const ProjectionSettings& projection, int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = height == 0 ? 1.0f : static_cast<float>(width) / static_cast<float>(height);
    gluPerspective(projection.fov, aspect, projection.nearPlane, projection.farPlane);
}

void Renderer::applyCamera(const Camera& camera) {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    Vec3 eye = camera.eye();
    Vec3 target = camera.target();
    gluLookAt(
        eye.x, eye.y, eye.z,
        target.x, target.y, target.z,
        0.0f, 1.0f, 0.0f
    );
}

void Renderer::configureLighting() {
    GLfloat ambient[] = {0.30f, 0.30f, 0.33f, 1.0f};
    GLfloat diffuse[] = {0.82f, 0.84f, 0.90f, 1.0f};
    GLfloat specular[] = {0.40f, 0.42f, 0.48f, 1.0f};
    GLfloat position[] = {-5.0f, 8.0f, 6.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    glLightfv(GL_LIGHT0, GL_POSITION, position);
}

void Renderer::drawGrid() {
    glDisable(GL_LIGHTING);
    glLineWidth(1.0f);
    glColor3f(0.28f, 0.28f, 0.30f);

    glBegin(GL_LINES);
    for (int i = -12; i <= 12; ++i) {
        if (i != 0) {
            glVertex3f(static_cast<float>(i), 0.0f, -12.0f);
            glVertex3f(static_cast<float>(i), 0.0f, 12.0f);
            glVertex3f(-12.0f, 0.0f, static_cast<float>(i));
            glVertex3f(12.0f, 0.0f, static_cast<float>(i));
        }
    }
    glEnd();
}

void Renderer::drawGizmo() {
    glDisable(GL_LIGHTING);
    glLineWidth(4.0f);

    glBegin(GL_LINES);
    glColor3f(1.0f, 0.15f, 0.12f);
    glVertex3f(0.0f, 0.02f, 0.0f);
    glVertex3f(2.0f, 0.02f, 0.0f);

    glColor3f(0.20f, 0.90f, 0.25f);
    glVertex3f(0.0f, 0.02f, 0.0f);
    glVertex3f(0.0f, 2.0f, 0.0f);

    glColor3f(0.20f, 0.45f, 1.0f);
    glVertex3f(0.0f, 0.02f, 0.0f);
    glVertex3f(0.0f, 0.02f, 2.0f);
    glEnd();

    glColor3f(1.0f, 0.15f, 0.12f);
    drawAxisCone(2.0f, 0.02f, 0.0f, 0.0f, 90.0f, 0.0f);
    drawText3D(2.25f, 0.10f, 0.0f, "X");

    glColor3f(0.20f, 0.90f, 0.25f);
    drawAxisCone(0.0f, 2.0f, 0.0f, -90.0f, 0.0f, 0.0f);
    drawText3D(0.12f, 2.20f, 0.0f, "Y");

    glColor3f(0.20f, 0.45f, 1.0f);
    drawAxisCone(0.0f, 0.02f, 2.0f, 0.0f, 0.0f, 0.0f);
    drawText3D(0.0f, 0.12f, 2.25f, "Z");
}

void Renderer::drawObjects(const Scene& scene, bool wireframeMode) {
    const std::vector<SceneObject>& objects = scene.objects();
    for (int i = 0; i < static_cast<int>(objects.size()); ++i) {
        const SceneObject& object = objects[i];

        glPushMatrix();
        applyObjectTransform(object);
        glColor3f(object.color.x, object.color.y, object.color.z);
        drawShape(object.type, !wireframeMode);
        glPopMatrix();

        if (i == scene.selectedIndex()) {
            glDisable(GL_LIGHTING);
            glLineWidth(3.0f);
            glColor3f(1.0f, 0.92f, 0.18f);
            glPushMatrix();
            applyObjectTransform(object, 1.07f);
            drawShape(object.type, false);
            glPopMatrix();
            glEnable(GL_LIGHTING);
        }
    }
}

void Renderer::drawOverlayPanel(const Scene& scene, const ProjectionSettings& projection, const RenderState& state) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(state.windowWidth), 0.0, static_cast<double>(state.windowHeight));

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.04f, 0.05f, 0.06f, 0.78f);
    glBegin(GL_QUADS);
    glVertex2f(12.0f, static_cast<float>(state.windowHeight - 12));
    glVertex2f(610.0f, static_cast<float>(state.windowHeight - 12));
    glVertex2f(610.0f, static_cast<float>(state.windowHeight - 196));
    glVertex2f(12.0f, static_cast<float>(state.windowHeight - 196));
    glEnd();

    glColor3f(0.96f, 0.96f, 0.96f);
    float y = static_cast<float>(state.windowHeight - 32);
    drawText2D(26.0f, y, "Lab 7 - Editor Grafico 3D en OpenGL");
    y -= 20.0f;

    std::ostringstream line;
    line << "Objetos: " << scene.count()
         << " | Modo: " << editModeToString(state.editMode)
         << " | Eje activo: " << axisName(state.activeAxis)
         << " | Vista: " << (state.wireframeMode ? "Wireframe" : "Solido")
         << " | FOV: " << static_cast<int>(projection.fov);
    drawText2D(26.0f, y, line.str());
    y -= 20.0f;

    const SceneObject* object = scene.selectedObject();
    if (object) {
        std::ostringstream selected;
        selected << std::fixed << std::setprecision(2)
                 << "Seleccion: #" << object->id << " " << typeToString(object->type)
                 << " | Pos(" << object->position.x << ", " << object->position.y << ", " << object->position.z << ")"
                 << " | Rot(" << object->rotation.x << ", " << object->rotation.y << ", " << object->rotation.z << ")"
                 << " | Esc(" << object->scale.x << ", " << object->scale.y << ", " << object->scale.z << ")";
        drawText2D(26.0f, y, selected.str());
    } else {
        drawText2D(26.0f, y, "Seleccion: ninguno");
    }
    y -= 24.0f;

    drawText2D(26.0f, y, "Crear: 1 Cubo, 2 Esfera, 3 Toro, 4 Tetera | Seleccionar: click o Tab");
    y -= 18.0f;
    drawText2D(26.0f, y, "Editar seleccionado: G traslada, R rota, S escala | X/Y/Z eje | +/- aplica");
    y -= 18.0f;
    drawText2D(26.0f, y, "Camara: arrastre izquierdo trackball, rueda zoom, flechas mueven, PageUp/PageDown vertical");
    y -= 18.0f;
    drawText2D(26.0f, y, "Proyeccion: [ ] FOV, , . cercano, ; ' lejano | V duplicar, Del borrar, T wireframe");
    y -= 18.0f;
    drawText2D(26.0f, y, "Archivo: M guardar escena, L cargar escena | Esc salir");

    if (!state.statusText.empty() && state.statusTicks > 0) {
        glColor3f(1.0f, 0.86f, 0.25f);
        drawText2D(26.0f, 26.0f, state.statusText);
    }

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

} // namespace lab7
