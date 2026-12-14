#include "GridModel.h"
#include <cmath>
#include <cstddef>
#include <limits>

GridPoint::GridPoint() : row(0), column(0), x(0.0f), y(0.0f), selected(false) {}
GridPoint::GridPoint(int r, int c, float px, float py) : row(r), column(c), x(px), y(py), selected(false) {}

GridModel::GridModel() : rows(DefaultRows), columns(DefaultColumns), left(0), bottom(0), width(0), height(0) {}

void GridModel::Initialize(float gridLeft, float gridBottom, float gridWidth, float gridHeight)
{
    InitializeGrid(gridLeft, gridBottom, gridWidth, gridHeight);
}

void GridModel::InitializeGrid(float gridLeft, float gridBottom, float gridWidth, float gridHeight)
{
    left = gridLeft; bottom = gridBottom; width = gridWidth; height = gridHeight;
    points.clear();
    if (rows < 2 || columns < 2 || !(width > 0.0f) || !(height > 0.0f) ||
        !std::isfinite(left) || !std::isfinite(bottom) || !std::isfinite(width) || !std::isfinite(height)) return;
    points.reserve(DefaultPointCount);
    for (int row = 0; row < rows; ++row)
        for (int column = 0; column < columns; ++column)
            points.push_back(GridPoint(row, column,
                left + column * width / static_cast<float>(columns - 1),
                bottom + row * height / static_cast<float>(rows - 1)));
}

void GridModel::Reset() { ClearSelection(); }
void GridModel::ResetGrid() { ClearSelection(); }
int GridModel::GetPointCount() const { return static_cast<int>(points.size()); }
int GridModel::GetRows() const { return rows; }
int GridModel::GetColumns() const { return columns; }
const GridPoint& GridModel::GetPoint(int index) const { return points.at(static_cast<std::size_t>(index)); }
const std::vector<GridPoint>& GridModel::GetPoints() const { return points; }

int GridModel::FindNearestPoint(float x, float y, float maxDistance) const
{
    if (!(maxDistance >= 0.0f) || !std::isfinite(x) || !std::isfinite(y)) return -1;
    int nearest = -1;
    double bestSquared = static_cast<double>(maxDistance) * maxDistance;
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const double dx = x - points[i].x, dy = y - points[i].y;
        const double d2 = dx * dx + dy * dy;
        if (d2 <= bestSquared) { bestSquared = d2; nearest = static_cast<int>(i); }
    }
    return nearest;
}

bool GridModel::TogglePoint(int index)
{
    if (index < 0 || index >= GetPointCount()) return false;
    points[static_cast<std::size_t>(index)].selected = !points[static_cast<std::size_t>(index)].selected;
    return true;
}
void GridModel::SelectPoint(int index) { if (index >= 0 && index < GetPointCount()) points[static_cast<std::size_t>(index)].selected = true; }
void GridModel::DeselectPoint(int index) { if (index >= 0 && index < GetPointCount()) points[static_cast<std::size_t>(index)].selected = false; }
void GridModel::ClearSelection() { for (std::size_t i = 0; i < points.size(); ++i) points[i].selected = false; }
