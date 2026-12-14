#ifndef PROBLEM1_MY_CANVAS_H
#define PROBLEM1_MY_CANVAS_H

#include "../Common/Canvas.h"
#include "../Common/GridModel.h"
#include "CircleRasterizer.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
protected:
    virtual void OnDisplay();
    virtual void OnResize(int width, int height);
    virtual void OnMouseButton(int button, int state, int x, int y);
    virtual void OnMouseMotion(int x, int y);
private:
    void UpdateRadius(int x, int y);
    GridModel grid;
    CircleRasterizer rasterizer;
    bool dragging, hasCircle;
    double centerX, centerY, radius, innerRadius, outerRadius;
};

#endif
