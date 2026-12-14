#include "CoordinateMapper.h"
#include <cmath>

CoordinateMapper::CoordinateMapper() : viewportWidth(1), viewportHeight(1), worldLeft(0), worldRight(1), worldBottom(0), worldTop(1) {}
void CoordinateMapper::Configure(int w, int h, double l, double r, double b, double t)
{
    viewportWidth = w > 0 ? w : 1; viewportHeight = h > 0 ? h : 1;
    worldLeft = l; worldRight = r; worldBottom = b; worldTop = t;
}
bool CoordinateMapper::ScreenToWorld(int x, int y, double& wx, double& wy) const
{
    return ScreenToWorld(static_cast<double>(x), static_cast<double>(y), wx, wy);
}
bool CoordinateMapper::ScreenToWorld(double x, double y, double& wx, double& wy) const
{
    if (viewportWidth <= 0 || viewportHeight <= 0 || worldRight == worldLeft || worldTop == worldBottom || !std::isfinite(x) || !std::isfinite(y)) return false;
    // GLUT mouse origin is the top-left; OpenGL world origin follows the projection.
    wx = worldLeft + x * (worldRight - worldLeft) / viewportWidth;
    wy = worldTop - y * (worldTop - worldBottom) / viewportHeight;
    return std::isfinite(wx) && std::isfinite(wy);
}
int CoordinateMapper::GetViewportWidth() const { return viewportWidth; }
int CoordinateMapper::GetViewportHeight() const { return viewportHeight; }
