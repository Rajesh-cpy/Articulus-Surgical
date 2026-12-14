#include "CircleFitter.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>

namespace
{
    bool Finite(double v) { return std::isfinite(v) != 0; }
    bool Solve3(double matrix[3][4], double solution[3])
    {
        double scale = 0.0;
        for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) scale = std::max(scale, std::fabs(matrix[r][c]));
        if (!(scale > 0.0) || !Finite(scale)) return false;
        const double threshold = scale * 1e-12;
        for (int column = 0; column < 3; ++column)
        {
            int pivot = column;
            for (int row = column + 1; row < 3; ++row)
                if (std::fabs(matrix[row][column]) > std::fabs(matrix[pivot][column])) pivot = row;
            if (std::fabs(matrix[pivot][column]) <= threshold) return false;
            if (pivot != column) for (int c = column; c < 4; ++c) std::swap(matrix[pivot][c], matrix[column][c]);
            const double divisor = matrix[column][column];
            for (int c = column; c < 4; ++c) matrix[column][c] /= divisor;
            for (int row = 0; row < 3; ++row) if (row != column)
            {
                const double factor = matrix[row][column];
                for (int c = column; c < 4; ++c) matrix[row][c] -= factor * matrix[column][c];
            }
        }
        for (int i = 0; i < 3; ++i) { solution[i] = matrix[i][3]; if (!Finite(solution[i])) return false; }
        return true;
    }
}

CircleFitResult CircleFitter::Fit(const std::vector<CircleSample>& points) const
{
    CircleFitResult result;
    if (points.size() < 3) { result.errorMessage = "At least three points are required."; return result; }
    double meanX = 0.0, meanY = 0.0;
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        if (!Finite(points[i].x) || !Finite(points[i].y)) { result.errorMessage = "Point coordinates must be finite."; return result; }
        meanX += points[i].x / points.size(); meanY += points[i].y / points.size();
    }
    double scale = 0.0;
    for (std::size_t i = 0; i < points.size(); ++i) scale = std::max(scale, std::max(std::fabs(points[i].x - meanX), std::fabs(points[i].y - meanY)));
    if (!(scale > 0.0) || !Finite(scale)) { result.errorMessage = "Points do not define a circle (all points coincide)."; return result; }

    // Centering and scaling keep the normal equations well-conditioned when world coordinates are large.
    double sums[3][3] = {}; double rhs[3] = {};
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const double x = (points[i].x - meanX) / scale, y = (points[i].y - meanY) / scale;
        const double q = x * x + y * y;
        const double v[3] = { x, y, 1.0 };
        for (int r = 0; r < 3; ++r)
        {
            rhs[r] -= v[r] * q;
            for (int c = 0; c < 3; ++c) sums[r][c] += v[r] * v[c];
        }
    }
    double augmented[3][4];
    for (int r = 0; r < 3; ++r) { for (int c = 0; c < 3; ++c) augmented[r][c] = sums[r][c]; augmented[r][3] = rhs[r]; }
    double abc[3];
    if (!Solve3(augmented, abc)) { result.errorMessage = "Selected points are collinear or numerically ill-conditioned."; return result; }
    const double radiusSquared = (abc[0] * abc[0] + abc[1] * abc[1]) / 4.0 - abc[2];
    if (!Finite(radiusSquared) || radiusSquared < 0.0) { result.errorMessage = "The fitted radius is invalid."; return result; }
    result.centerX = meanX - abc[0] * scale / 2.0;
    result.centerY = meanY - abc[1] * scale / 2.0;
    result.radius = scale * std::sqrt(radiusSquared);
    if (!Finite(result.centerX) || !Finite(result.centerY) || !Finite(result.radius) || result.radius <= 0.0)
    { result.centerX = result.centerY = result.radius = 0.0; result.errorMessage = "The fitted circle is not finite or has zero radius."; return result; }
    result.success = true;
    return result;
}

CircleFitResult CircleFitter::Fit(const std::vector< std::pair<double, double> >& points) const
{
    std::vector<CircleSample> samples; samples.reserve(points.size());
    for (std::size_t i = 0; i < points.size(); ++i) samples.push_back(CircleSample(points[i].first, points[i].second));
    return Fit(samples);
}
