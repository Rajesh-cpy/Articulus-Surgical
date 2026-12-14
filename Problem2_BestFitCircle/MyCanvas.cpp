#include "MyCanvas.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <cstddef>
#include <vector>

MyCanvas::MyCanvas() : Canvas("Problem 2 - Best Fit Circle", 900, 700), selectionThreshold(10.0), hasFit(false) {}
void MyCanvas::OnResize(int width, int height)
{
    const float margin = static_cast<float>(std::max(20, std::min(50, std::min(width, height) / 10)));
    const float side = static_cast<float>(std::max(1, std::min(width, height) - 2 * static_cast<int>(margin)));
    grid.Initialize(margin + (width - 2 * margin - side) / 2.0f, margin + (height - 2 * margin - side) / 2.0f, side, side);
    selectionThreshold = side / (grid.GetColumns() - 1) * 0.38;
}
void MyCanvas::OnMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    double wx, wy; if (!MouseToWorld(x, y, wx, wy)) return;
    const int index = grid.FindNearestPoint(static_cast<float>(wx), static_cast<float>(wy), static_cast<float>(selectionThreshold));
    if (index >= 0) { grid.TogglePoint(index); hasFit = false; status.clear(); RequestRedraw(); }
}
void MyCanvas::OnKeyboard(unsigned char key, int, int)
{
    if (key == 'c' || key == 'C') { grid.ClearSelection(); hasFit = false; fit = CircleFitResult(); status.clear(); }
    else if (key == 'g' || key == 'G')
    {
        std::vector<CircleSample> samples;
        const std::vector<GridPoint>& points = grid.GetPoints();
        for (std::size_t i = 0; i < points.size(); ++i) if (points[i].selected) samples.push_back(CircleSample(points[i].x, points[i].y));
        fit = fitter.Fit(samples); hasFit = fit.success; status = fit.success ? "Best-fit circle generated." : fit.errorMessage;
    }
    RequestRedraw();
}
void MyCanvas::OnDisplay()
{
    glClearColor(1, 1, 1, 1); glClear(GL_COLOR_BUFFER_BIT); glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    const std::vector<GridPoint>& points = grid.GetPoints();
    for (std::size_t i = 0; i < points.size(); ++i) DrawGridPoint(points[i].x, points[i].y, points[i].selected);
    if (hasFit) DrawCircle(fit.centerX, fit.centerY, fit.radius, 160, 0.08f, 0.35f, 0.82f, 2.0f);
    if (!status.empty())
    {
        glColor3f(0.15f, 0.15f, 0.15f); glRasterPos2i(12, 18);
        for (std::size_t i = 0; i < status.size(); ++i) glutBitmapCharacter(GLUT_BITMAP_8_BY_13, status[i]);
    }
    glutSwapBuffers();
}
