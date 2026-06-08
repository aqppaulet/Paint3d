# Lab 7 - Editor Grafico 3D en OpenGL

Proyecto C++ con OpenGL/GLU/FreeGLUT que implementa el laboratorio 7: editor grafico 3D con administracion de objetos, creacion dinamica, seleccion, transformaciones, gizmo de ejes, camara con `gluLookAt`, proyeccion con `gluPerspective` y camara tipo trackball.

## Requisitos cumplidos

- Sistema de objetos con identificador, tipo, posicion, rotacion, escala y color.
- Creacion dinamica de Cubo, Esfera, Toro y Tetera.
- Multiples instancias visibles durante la ejecucion.
- Seleccion por click o con Tab.
- Resaltado visual del objeto seleccionado.
- Traslacion, rotacion y escalamiento por eje.
- Gizmo de referencia X/Y/Z en el origen.
- Camara con `gluLookAt()`.
- Proyeccion con `gluPerspective()`.
- Trackball con mouse para inspeccionar la escena.
- Extras: guardar/cargar escena, duplicar, eliminar, modo solido y modo wireframe.

## Compilar rapido en Windows con MSYS2 UCRT64

Desde PowerShell:

```powershell
cd "C:\Users\PEPEPAREDES\Documents\Codex\2026-06-06\files-mentioned-by-the-user-lab7\outputs\Lab7_OpenGL_Editor3D"
.\build_msys2.ps1
.\Lab7Editor3D.exe
```

## Compilar con CMake

```powershell
cd "C:\Users\PEPEPAREDES\Documents\Codex\2026-06-06\files-mentioned-by-the-user-lab7\outputs\Lab7_OpenGL_Editor3D"
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\Lab7Editor3D.exe
```

## Controles

- `1`: crear cubo.
- `2`: crear esfera.
- `3`: crear toro.
- `4`: crear tetera.
- `Click izquierdo`: seleccionar objeto.
- `Arrastrar click izquierdo`: rotar la escena como trackball.
- `Tab`: cambiar seleccion.
- `G`: modo traslacion.
- `R`: modo rotacion.
- `S`: modo escalamiento.
- `X`, `Y`, `Z`: eje activo.
- `+` y `-`: aplicar la transformacion en el eje activo.
- `Flechas`: mover camara frontal y lateralmente.
- `PageUp` / `PageDown`: mover camara verticalmente.
- `Rueda`, `Home`, `End`: zoom.
- `[` y `]`: modificar FOV.
- `,` y `.`: modificar plano cercano.
- `;` y `'`: modificar plano lejano.
- `T`: alternar modo wireframe/solido.
- `V`: duplicar objeto seleccionado.
- `Delete` o `Backspace`: eliminar seleccionado.
- `M`: guardar escena en `scene_lab7.txt`.
- `L`: cargar escena desde `scene_lab7.txt`.
- `Esc`: salir.

## Archivos

- `src/main.cpp`: punto de entrada minimo.
- `src/EditorApp.*`: eventos de GLUT y flujo principal del editor.
- `src/Renderer.*`: dibujo 3D, gizmo, objetos y panel 2D.
- `src/Scene.*`: administracion, seleccion y transformaciones de objetos.
- `src/SceneObject.*`: tipos de objetos, colores y utilidades.
- `src/Camera.*`: camara orbit/trackball, movimiento y zoom.
- `src/Math3D.h`: operaciones vectoriales basicas.
- `src/Projection.h`: parametros de perspectiva.
- `CMakeLists.txt`: configuracion CMake.
- `build_msys2.ps1`: compilacion directa usando el `g++` instalado en `C:\msys64\ucrt64`.
