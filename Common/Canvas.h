#ifndef ARTICULUS_CANVAS_H
#define ARTICULUS_CANVAS_H

#include "CoordinateMapper.h"

class Canvas
{
public:
    Canvas(const char* title, int width, int height);
    virtual ~Canvas();
    int Run(int argc, char** argv);
    int GetWidth() const;
    int GetHeight() const;
    void RequestRedraw();

protected:
    virtual void OnDisplay() = 0;
    virtual void OnResize(int width, int height);
    virtual void OnMouseButton(int button, int state, int x, int y);
    virtual void OnMouseMotion(int x, int y);
    virtual void OnKeyboard(unsigned char key, int x, int y);
    bool MouseToWorld(int x, int y, double& worldX, double& worldY) const;
    static void DrawPoint(double x, double y, float size, float red, float green, float blue);
    static void DrawCircle(double x, double y, double radius, int segments, float red, float green, float blue, float lineWidth);
    static void DrawGridPoint(double x, double y, bool selected);

private:
    static Canvas* activeCanvas;
    static void DisplayCallback();
    static void ReshapeCallback(int width, int height);
    static void MouseCallback(int button, int state, int x, int y);
    static void MotionCallback(int x, int y);
    static void KeyboardCallback(unsigned char key, int x, int y);
    void ConfigureProjection(int width, int height);
    const char* title;
    int width, height;
    CoordinateMapper mapper;
};

#endif
