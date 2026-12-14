#include "Canvas.h"
#include <GL/freeglut.h>
#include <cmath>

Canvas* Canvas::activeCanvas = 0;
Canvas::Canvas(const char* windowTitle, int initialWidth, int initialHeight) : title(windowTitle), width(initialWidth), height(initialHeight) {}
Canvas::~Canvas() { if (activeCanvas == this) activeCanvas = 0; }
int Canvas::GetWidth() const { return width; }
int Canvas::GetHeight() const { return height; }
void Canvas::RequestRedraw() { glutPostRedisplay(); }
void Canvas::OnResize(int, int) {}
void Canvas::OnMouseButton(int, int, int, int) {}
void Canvas::OnMouseMotion(int, int) {}
void Canvas::OnKeyboard(unsigned char, int, int) {}

int Canvas::Run(int argc, char** argv)
{
    if (activeCanvas && activeCanvas != this) return 1;
    activeCanvas = this;
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(width, height);
    glutCreateWindow(title);
    glutDisplayFunc(DisplayCallback);
    glutReshapeFunc(ReshapeCallback);
    glutMouseFunc(MouseCallback);
    glutMotionFunc(MotionCallback);
    glutKeyboardFunc(KeyboardCallback);
    ConfigureProjection(width, height);
    glutMainLoop();
    return 0;
}
void Canvas::ConfigureProjection(int w, int h)
{
    width = w > 0 ? w : 1; height = h > 0 ? h : 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(width), 0.0, static_cast<double>(height));
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    mapper.Configure(width, height, 0.0, static_cast<double>(width), 0.0, static_cast<double>(height));
}
bool Canvas::MouseToWorld(int x, int y, double& wx, double& wy) const { return mapper.ScreenToWorld(x, y, wx, wy); }
void Canvas::DisplayCallback() { if (activeCanvas) activeCanvas->OnDisplay(); }
void Canvas::ReshapeCallback(int w, int h) { if (activeCanvas) { activeCanvas->ConfigureProjection(w, h); activeCanvas->OnResize(w, h); } }
void Canvas::MouseCallback(int b, int s, int x, int y) { if (activeCanvas) activeCanvas->OnMouseButton(b, s, x, y); }
void Canvas::MotionCallback(int x, int y) { if (activeCanvas) activeCanvas->OnMouseMotion(x, y); }
void Canvas::KeyboardCallback(unsigned char k, int x, int y) { if (activeCanvas) activeCanvas->OnKeyboard(k, x, y); }
void Canvas::DrawPoint(double x, double y, float size, float r, float g, float b)
{
    glColor3f(r, g, b); glPointSize(size); glBegin(GL_POINTS); glVertex2d(x, y); glEnd(); glPointSize(1.0f);
}
void Canvas::DrawGridPoint(double x, double y, bool selected) { DrawPoint(x, y, 5.0f, selected ? 0.08f : 0.55f, selected ? 0.32f : 0.55f, selected ? 0.92f : 0.55f); }
void Canvas::DrawCircle(double x, double y, double radius, int segments, float r, float g, float b, float lineWidth)
{
    if (!(radius >= 0.0) || segments < 3) return;
    glColor3f(r, g, b); glLineWidth(lineWidth); glBegin(GL_LINE_LOOP);
    const double pi = 3.14159265358979323846;
    for (int i = 0; i < segments; ++i) { const double a = 2.0 * pi * i / segments; glVertex2d(x + radius * std::cos(a), y + radius * std::sin(a)); }
    glEnd(); glLineWidth(1.0f);
}
