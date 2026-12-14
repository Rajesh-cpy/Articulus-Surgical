#include "GridModel.h"
#include "GeometryUtils.h"

GridPoint::GridPoint()
{
    row = 0; column = 0; x = 0.0f; y = 0.0f; selected = false;
}
GridPoint::GridPoint(int r, int c, float px, float py)
{
    row = r; column = c; x = px; y = py; selected = false;
}
GridModel::GridModel()
{
    rows = 20; columns = 20; left = 0.0f; bottom = 0.0f; width = 0.0f; height = 0.0f;
}
void GridModel::Initialize(float gridLeft, float gridBottom, float gridWidth, float gridHeight)
{
    left = gridLeft; bottom = gridBottom; width = gridWidth; height = gridHeight; points.clear();
    for (int row = 0; row < rows; ++row)
        for (int column = 0; column < columns; ++column)
            points.push_back(GridPoint(row, column,
                left + column * width / (columns - 1), bottom + row * height / (rows - 1)));
}
void GridModel::Reset() { for (size_t i = 0; i < points.size(); ++i) points[i].selected = false; }
int GridModel::GetPointCount() const { return static_cast<int>(points.size()); }
int GridModel::GetRows() const { return rows; }
int GridModel::GetColumns() const { return columns; }
const GridPoint& GridModel::GetPoint(int index) const { return points.at(index); }
const std::vector<GridPoint>& GridModel::GetPoints() const { return points; }
int GridModel::FindNearestPoint(float x, float y, float maxDistance) const
{
    int nearestIndex = -1; float minimumDistance = maxDistance;
    for (size_t i = 0; i < points.size(); ++i)
    {
        float distance = GeometryUtils::Distance(x, y, points[i].x, points[i].y);
        if (distance <= minimumDistance) { minimumDistance = distance; nearestIndex = static_cast<int>(i); }
    }
    return nearestIndex;
}
bool GridModel::TogglePoint(int index)
{
    if (index < 0 || index >= GetPointCount()) return false;
    points[index].selected = !points[index].selected; return true;
}
void GridModel::SelectPoint(int index) { if (index >= 0 && index < GetPointCount()) points[index].selected = true; }
void GridModel::DeselectPoint(int index) { if (index >= 0 && index < GetPointCount()) points[index].selected = false; }
void GridModel::ClearSelection() { Reset(); }
