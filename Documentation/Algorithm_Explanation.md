# Algorithm Explanation

## Shared grid and coordinates

`GridModel` initializes 20 rows by 20 columns and stores exactly 400 `GridPoint` records, each with row, column, canvas-space `x`/`y`, and selection state. Coordinates are evenly spaced over a centered square with a margin. Canvas coordinates remain separate from row/column indices. `CoordinateMapper` maps GLUT's top-left-origin mouse pixel coordinates through the current viewport to the OpenGL world projection, whose origin is at bottom left.

## Problem 1: circle rasterization

Mouse-down maps the pixel directly to a floating-point world-space center; it is never snapped to a grid sample. While dragging, the radius is the Euclidean distance from that center to the current mouse position. Releasing runs the rasterizer.

The circle is divided into 72 sectors of 5 degrees. Each grid point other than the center is assigned to the sector of its polar angle around the requested center. A point is eligible only when its radial error is at most 0.55 times the grid cell diagonal. Within each occupied sector, the rasterizer retains the eligible point minimizing `abs(distanceFromCenter - requestedRadius)`. Empty sectors remain empty rather than forcing a distant point. Since each grid point has one polar angle and belongs to one sector, duplicate selections cannot occur.

The inner and outer radii are the minimum and maximum center distances among the selected points. The view draws those circles in red and the exact user-requested circle in thick blue. A zero-radius draw is valid and returns no circumference samples.

## Problem 2: best-fit circle

Clicks toggle the nearest grid sample only when it lies within 38% of one grid interval. This leaves a clear selection threshold and prevents distant clicks from selecting points.

For each selected point, the circle equation is expanded to `x² + y² + A x + B y + C = 0`. The fitter first subtracts the point mean and scales by the largest centered coordinate magnitude, reducing the conditioning problems caused by large offsets or coordinate scales. It accumulates the 3 × 3 normal equations for the linear least-squares parameters and solves the augmented matrix with Gaussian elimination and partial pivoting. Pivots smaller than `1e-12` times the largest matrix coefficient are rejected as singular or ill-conditioned.

The normalized solution is converted back to world coordinates using `centerX = -A/2`, `centerY = -B/2`, and `radius² = (A²+B²)/4 - C`, followed by reversing the normalization. The result is accepted only if all values are finite and the radius is positive. Fewer than three points, coincident points, collinear/ill-conditioned samples, and invalid radii return a failure message and are not drawn.
