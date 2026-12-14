#include "CircleRasterizer.h"
#include <cmath>
#include <cstddef>
#include <limits>

RasterizedCircle CircleRasterizer::Rasterize(const GridModel& grid, double cx, double cy, double radius) const
{
    RasterizedCircle result;
    if (!(radius >= 0.0) || !std::isfinite(radius) || !std::isfinite(cx) || !std::isfinite(cy) || radius == 0.0) return result;
    const std::vector<GridPoint>& points = grid.GetPoints();
    const int columns = grid.GetColumns();
    if (columns < 2 || points.size() <= static_cast<std::size_t>(columns)) return result;
    const double stepX = std::fabs(points[1].x - points[0].x);
    const double stepY = std::fabs(points[static_cast<std::size_t>(columns)].y - points[0].y);
    if (!(stepX > 0.0) || !(stepY > 0.0)) return result;
    // A sector is eligible only when a sample is within roughly half a cell diagonal of the circumference.
    // This keeps empty angular sectors empty instead of filling them with visually unrelated distant points.
    const double maximumRadialError = 0.55 * std::sqrt(stepX * stepX + stepY * stepY);
    std::vector<int> bestIndex(SectorCount, -1);
    std::vector<double> bestError(SectorCount, std::numeric_limits<double>::max());
    const double pi = 3.14159265358979323846;
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const GridPoint& p = points[i];
        const double dx = p.x - cx, dy = p.y - cy;
        const double distance = std::sqrt(dx * dx + dy * dy);
        if (distance == 0.0) continue; // the center has no circumference angle.
        double angle = std::atan2(dy, dx);
        if (angle < 0.0) angle += 2.0 * pi;
        int sector = static_cast<int>(angle * SectorCount / (2.0 * pi));
        if (sector >= SectorCount) sector = 0;
        const double error = std::fabs(distance - radius);
        if (error > maximumRadialError) continue;
        if (error < bestError[sector]) { bestError[sector] = error; bestIndex[sector] = static_cast<int>(i); }
    }
    for (int sector = 0; sector < SectorCount; ++sector)
        if (bestIndex[sector] >= 0) result.pointIndices.push_back(bestIndex[sector]);
    if (!result.pointIndices.empty())
    {
        result.innerRadius = std::numeric_limits<double>::max();
        result.outerRadius = 0.0;
        for (std::size_t i = 0; i < result.pointIndices.size(); ++i)
        {
            const GridPoint& p = grid.GetPoint(result.pointIndices[i]);
            const double dx = p.x - cx, dy = p.y - cy, d = std::sqrt(dx * dx + dy * dy);
            if (d < result.innerRadius) result.innerRadius = d;
            if (d > result.outerRadius) result.outerRadius = d;
        }
    }
    return result;
}
