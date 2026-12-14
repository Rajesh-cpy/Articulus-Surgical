#ifndef ARTICULUS_CIRCLE_FITTER_H
#define ARTICULUS_CIRCLE_FITTER_H

#include <string>
#include <utility>
#include <vector>

struct CircleFitResult
{
    bool success;
    double centerX, centerY, radius;
    std::string errorMessage;
    CircleFitResult() : success(false), centerX(0.0), centerY(0.0), radius(0.0) {}
};

struct CircleSample { double x, y; CircleSample(double px, double py) : x(px), y(py) {} };

class CircleFitter
{
public:
    CircleFitResult Fit(const std::vector<CircleSample>& points) const;
    CircleFitResult Fit(const std::vector< std::pair<double, double> >& points) const;
};

#endif
