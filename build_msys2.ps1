$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$compiler = "C:\msys64\ucrt64\bin\g++.exe"
$includeDir = "C:\msys64\ucrt64\include"
$libDir = "C:\msys64\ucrt64\lib"
$dll = "C:\msys64\ucrt64\bin\libfreeglut.dll"
$output = Join-Path $root "Lab7Editor3D.exe"
$sources = @(
    (Join-Path $root "src\main.cpp"),
    (Join-Path $root "src\Camera.cpp"),
    (Join-Path $root "src\EditorApp.cpp"),
    (Join-Path $root "src\EditorTypes.cpp"),
    (Join-Path $root "src\Renderer.cpp"),
    (Join-Path $root "src\Scene.cpp"),
    (Join-Path $root "src\SceneObject.cpp")
)

if (-not (Test-Path $compiler)) {
    throw "No se encontro g++ en $compiler"
}

& $compiler $sources `
    -std=c++17 -O2 -Wall -Wextra `
    "-I$includeDir" "-L$libDir" `
    -lfreeglut -lglu32 -lopengl32 `
    -o $output

if (Test-Path $dll) {
    Copy-Item $dll (Join-Path $root "libfreeglut.dll") -Force
}

Write-Host "Compilado: $output"
