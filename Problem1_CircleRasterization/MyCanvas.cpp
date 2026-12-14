#include "MyCanvas.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

MyCanvas::MyCanvas() : Canvas("Problem 1 - Circle Rasterization", 900, 700), dragging(false), hasCircle(false), centerX(0), centerY(0), radius(0), innerRadius(0), outerRadius(0) {}
void MyCanvas::OnResize(int width, int height)
{
    const float margin = static_cast<float>(std::max(20, std::min(50, std::min(width, height) / 10)));
    const float side = static_cast<float>(std::max(1, std::min(width, height) - 2 * static_cast<int>(margin)));
    grid.Initialize(margin + (width - 2 * margin - side) / 2.0f, margin + (height - 2 * margin - side) / 2.0f, side, side);
}
void MyCanvas::UpdateRadius(int x, int y)
{
    double wx, wy; if (!MouseToWorld(x, y, wx, wy)) return;
    const double dx = wx - centerX, dy = wy - centerY;
    radius = std::sqrt(dx * dx + dy * dy);
}
void MyCanvas::OnMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) return;
    if (state == GLUT_DOWN)
    {
        if (!MouseToWorld(x, y, centerX, centerY)) return;
        grid.ClearSelection(); hasCircle = false; dragging = true; radius = innerRadius = outerRadius = 0.0;
    }
    else if (state == GLUT_UP && dragging)
    {
        UpdateRadius(x, y); dragging = false; hasCircle = true;
        const RasterizedCircle result = rasterizer.Rasterize(grid, centerX, centerY, radius);
        innerRadius = result.innerRadius; outerRadius = result.outerRadius;
        for (std::size_t i = 0; i < result.pointIndices.size(); ++i) grid.SelectPoint(result.pointIndices[i]);
    }
    RequestRedraw();
}
void MyCanvas::OnMouseMotion(int x, int y) { if (dragging) { UpdateRadius(x, y); RequestRedraw(); } }
void MyCanvas::OnDisplay()
{
    glClearColor(1, 1, 1, 1); glClear(GL_COLOR_BUFFER_BIT); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    const std::vector<GridPoint>& points = grid.GetPoints();
    for (std::size_t i = 0; i < points.size(); ++i) DrawGridPoint(points[i].x, points[i].y, points[i].selected);
    if (dragging || hasCircle) DrawCircle(centerX, centerY, radius, 120, 0.05f, 0.25f, 0.95f, 3.0f);
    if (hasCircle && outerRadius > 0.0) DrawCircle(centerX, centerY, outerRadius, 120, 0.9f, 0.12f, 0.12f, 1.0f);
    if (hasCircle && innerRadius > 0.0) DrawCircle(centerX, centerY, innerRadius, 120, 0.9f, 0.12f, 0.12f, 1.0f);
    glutSwapBuffers();
}
