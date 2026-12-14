#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include <vector>

struct GridPoint
{
    int row;
    int column;
    float x;
    float y;
    bool selected;
    GridPoint();
    GridPoint(int r, int c, float px, float py);
};

class GridModel
{
private:
    int rows;
    int columns;
    float left;
    float bottom;
    float width;
    float height;
    std::vector<GridPoint> points;
public:
    GridModel();
    void Initialize(float left, float bottom, float width, float height);
    void Reset();
    int GetPointCount() const;
    int GetRows() const;
    int GetColumns() const;
    const GridPoint& GetPoint(int index) const;
    const std::vector<GridPoint>& GetPoints() const;
    int FindNearestPoint(float x, float y, float maxDistance) const;
    bool TogglePoint(int index);
    void SelectPoint(int index);
    void DeselectPoint(int index);
    void ClearSelection();
};

#endif
