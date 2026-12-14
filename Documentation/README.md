# Articulus Circle Assignment

Two independent C++ desktop applications demonstrate circle rasterization on a point grid and algebraic least-squares circle fitting.

## Project layout

- `Problem1_CircleRasterization/` - circle-by-drag UI and angular-sector rasterizer.
- `Problem2_BestFitCircle/` - point selection UI and least-squares circle fitting.
- `Common/` - shared 20 by 20 grid, coordinate mapping, geometry helpers, and FreeGLUT canvas adapter.
- `Documentation/` - algorithms, build/use instructions, and verification results.
- `Screenshots/` - authentic OpenGL framebuffer captures from both applications.
- `Starter_Backup/` - original scaffold state. No company solution, Canvas framework, or GLUT files were present in the supplied workspace.

Each problem has an independent Visual Studio solution/project and compiles the shared source files into its own executable.

## Dependencies and build environment

The projects target Visual Studio 2013 (`v120`) and use FreeGLUT, OpenGL, and GLU. No third-party math library is used. Set `FREEGLUT_ROOT` to an MSVC-compatible FreeGLUT development package with `include/GL/freeglut.h`, `lib` for 32-bit, and `lib/x64` for 64-bit; provide the matching DLL on `PATH` when using dynamic linking. The projects link `freeglut.lib`, `opengl32.lib`, and `glu32.lib`.

For local verification, both apps were compiled with MinGW GCC 6.3 (32-bit) and FreeGLUT 3.8. The FreeGLUT package used for local testing is kept at the workspace root in `_local_dependencies/FreeGLUT-3.8.0`; it is not included in the submission ZIP. The Visual Studio projects need an MSVC-compatible FreeGLUT package.

## Visual Studio build and run

Open either `Project.sln` under its problem directory. Select `Debug` or `Release` and the platform matching the FreeGLUT library, then build and run. Output is placed under that problem's `bin/<platform>/<configuration>/` directory.

From a Visual Studio Developer Command Prompt:

```bat
msbuild Problem1_CircleRasterization\Project.sln /p:Configuration=Release /p:Platform=x64
msbuild Problem2_BestFitCircle\Project.sln /p:Configuration=Release /p:Platform=x64
```

Set `FREEGLUT_ROOT` before building. Choose `Win32` when using 32-bit FreeGLUT.

## Controls

### Problem 1 - Circle Rasterization

Hold the left mouse button, drag from the exact circle center to set the radius, and release. The rasterizer divides the circle into 72 angular sectors and chooses a closest grid point in each sector that lies within 0.55 grid-cell diagonals of the circumference. Starting a new drag clears the previous result.

### Problem 2 - Best Fit Circle

Click near a grid point to toggle it between gray and blue. Press `G` to fit and draw a circle through selected points. Press `C` to clear selections and the fit. A valid fit needs at least three non-collinear points.

## Known limitations

- The Visual Studio 2013 projects are configured, but were not built in this workspace because Visual Studio/MSBuild is unavailable. The MinGW builds and GUI interactions were verified instead.
- The fitting method minimizes algebraic least-squares error, not geometric distance; noisy or partial-arc samples can therefore shift the fitted circle.
- Some angular sectors remain empty when the grid has no sample sufficiently close to the circle. Inner and outer bounds use only selected samples.
