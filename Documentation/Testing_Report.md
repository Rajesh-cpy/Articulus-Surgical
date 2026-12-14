# Testing Report

The supplied workspace had no FreeGLUT or Visual Studio/MSBuild. FreeGLUT 3.8 MinGW binaries were downloaded to a workspace-local dependency folder and verified against the publisher's SHA-256. Both application builds used MinGW GCC 6.3.0 (32-bit). Temporary build and dependency files are excluded from the submission ZIP.

| Test | Expected result | Actual result | Status | Notes |
|---|---|---|---|---|
| Shared and algorithm source syntax | C++11 sources parse cleanly | Passed with `g++ -std=c++11 -Wall -Wextra -pedantic -fsyntax-only` | Pass | No warnings. |
| Problem 1 native build | Link app with FreeGLUT, OpenGL, and GLU | `CircleRasterization.exe` compiled successfully | Pass | MinGW GCC 6.3, FreeGLUT 3.8, 32-bit. |
| Problem 2 native build | Link app with FreeGLUT, OpenGL, and GLU | `BestFitCircle.exe` compiled successfully | Pass | MinGW GCC 6.3, FreeGLUT 3.8, 32-bit. |
| Production app launch | Each executable opens a responsive GLUT window | Both apps launched and remained responsive | Pass | Visual Studio launch was not tested. |
| Problem 1 initial grid | 400 gray points | OpenGL framebuffer capture shows 20 by 20 points | Pass | `Screenshots/Problem1_Initial.png`. |
| Problem 1 drag and rasterization | Preserve exact center, update radius, select close sector samples, draw three circles | Drag from `(450,350)` to `(580,350)` produced radius 130, selected 36 points, inner radius 111.648 and outer radius 149.792 | Pass | Captured in `Screenshots/Problem1_Rasterized.png`. |
| Problem 1 reset and zero radius | New drag clears old result; zero radius does not crash | New drag at `(300,400)` cleared prior state and rasterized; zero-radius drag selected 0 points and remained responsive | Pass | Verified by GUI event log from temporary instrumented build. |
| Problem 2 initial grid | 400 gray points | OpenGL framebuffer capture shows 20 by 20 points | Pass | `Screenshots/Problem2_Initial.png`. |
| Problem 2 selection and fit | Toggle grid points; `G` fits selected points | Eight selected points fitted center `(450,350)`, radius `111.648` | Pass | Selection and fit captures are in `Screenshots/`. |
| Problem 2 clear | `C` clears selected points and fitted circle | Blue-pixel count after clear was zero | Pass | Verified from OpenGL framebuffer capture. |
| Problem 2 insufficient selections | Reject fewer than three points without crashing | One-point and zero-point fits both returned “At least three points are required.” | Pass | App remained responsive. |
| Numerical algorithm edge cases | Reject collinear, duplicate-only, non-finite, and nearly collinear inputs | Algorithm harness passed all checks; known circle recovered center `(13,-4)`, radius `7` | Pass | Also checked coordinate mapping, grid bounds, toggle bounds, and zero radius. |
| Visual Studio 2013 build | Build both `.sln` projects | Not run | Not verified | Visual Studio/MSBuild is not installed in this workspace. |

The screenshots were read directly from the applications' OpenGL framebuffers. Temporary framebuffer-capture instrumentation was used only for verification and is not part of the submitted source.
