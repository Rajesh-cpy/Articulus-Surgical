#ifndef ARTICULUS_GRID_MODEL_H
#define ARTICULUS_GRID_MODEL_H

#include <vector>

struct GridPoint
{
    int row;
    int column;
    float x;
    float y;
    bool selected;

    GridPoint();
    GridPoint(int pointRow, int pointColumn, float pointX, float pointY);
};

class GridModel
{
public:
    static const int DefaultRows = 20;
    static const int DefaultColumns = 20;
    static const int DefaultPointCount = DefaultRows * DefaultColumns;

    GridModel();
    void Initialize(float left, float bottom, float width, float height);
    void InitializeGrid(float left, float bottom, float width, float height);
    void Reset();
    void ResetGrid();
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

private:
    int rows;
    int columns;
    float left, bottom, width, height;
    std::vector<GridPoint> points;
};

#endif
