#ifndef PROBLEM2_MY_CANVAS_H
#define PROBLEM2_MY_CANVAS_H

#include <string>
#include "../Common/Canvas.h"
#include "../Common/GridModel.h"
#include "CircleFitter.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
protected:
    virtual void OnDisplay();
    virtual void OnResize(int width, int height);
    virtual void OnMouseButton(int button, int state, int x, int y);
    virtual void OnKeyboard(unsigned char key, int x, int y);
private:
    GridModel grid;
    CircleFitter fitter;
    double selectionThreshold;
    bool hasFit;
    CircleFitResult fit;
    std::string status;
};

#endif
