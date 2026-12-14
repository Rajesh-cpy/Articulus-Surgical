#ifndef ARTICULUS_CIRCLE_RASTERIZER_H
#define ARTICULUS_CIRCLE_RASTERIZER_H

#include <vector>
#include "../Common/GridModel.h"

struct RasterizedCircle
{
    std::vector<int> pointIndices;
    double innerRadius;
    double outerRadius;
    RasterizedCircle() : innerRadius(0.0), outerRadius(0.0) {}
};

class CircleRasterizer
{
public:
    static const int SectorCount = 72; // 5 degree sectors provide angular coverage without forcing distant picks.
    RasterizedCircle Rasterize(const GridModel& grid, double centerX, double centerY, double radius) const;
};

#endif
