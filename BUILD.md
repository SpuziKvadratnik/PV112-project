# Orbital Observatory

Run these commands in PowerShell from the project directory. The PB009
checkout must already have its x64 Windows packages in `build/vcpkg_installed`.
CMake reads those packages with installation disabled and builds the required
Visitlab modules in this repository.

```powershell
$framework = (Resolve-Path '..\..\..\3. Rocnik 2. Semester (6.)\PB009\framework').Path
cmake -S . -B build-test -G "Visual Studio 18 2026" -A x64 "-DVISITLAB_ROOT=$framework"
cmake --build build-test --config Release --parallel 1
.\build-test\Release\orbital.exe --smoke-test
.\build-test\Release\orbital.exe
```

If you move the project, set `$framework` to the full PB009 framework path.
Reconfigure after moving either directory. CMake writes the resource paths
to `configuration.toml` beside the executable. When built inside the course
template, the course's own CMake helper takes over.

The test opens an OpenGL 4.5 window briefly, links the two GLSL shaders,
clears the framebuffer and checks one pixel for RGB (4, 8, 20). A zero exit
code indicates success. Normal startup keeps the dark blue window open.
No geometry is drawn yet. Clearing the framebuffer does not use a shader.

OpenAI Codex assisted with the build setup, application and shaders,
following the Visitlab PV112 seminar examples.
