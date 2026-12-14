#ifndef ARTICULUS_COORDINATE_MAPPER_H
#define ARTICULUS_COORDINATE_MAPPER_H

class CoordinateMapper
{
public:
    CoordinateMapper();
    void Configure(int viewportWidth, int viewportHeight, double worldLeft, double worldRight, double worldBottom, double worldTop);
    bool ScreenToWorld(int screenX, int screenY, double& worldX, double& worldY) const;
    bool ScreenToWorld(double screenX, double screenY, double& worldX, double& worldY) const;
    int GetViewportWidth() const;
    int GetViewportHeight() const;
private:
    int viewportWidth, viewportHeight;
    double worldLeft, worldRight, worldBottom, worldTop;
};

#endif
