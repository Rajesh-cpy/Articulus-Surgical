#include "GeometryUtils.h"
#include <cmath>

namespace GeometryUtils
{
    double Distance(double x1, double y1, double x2, double y2)
    {
        const double dx = x2 - x1, dy = y2 - y1;
        return std::sqrt(dx * dx + dy * dy);
    }
    bool IsFinite(double value) { return std::isfinite(value) != 0; }
}
