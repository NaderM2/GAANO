#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

namespace Slic3r::Nonplanar::Gaano {

inline double candidate_direction(double baseline_degrees, const std::vector<std::array<double, 2>>& slopes, double z_speed_ratio)
{
    if (!std::isfinite(baseline_degrees) || !std::isfinite(z_speed_ratio) || z_speed_ratio <= 0. || slopes.empty())
        return baseline_degrees;

    constexpr double Pi                     = 3.14159265358979323846;
    constexpr std::array<double, 5> Offsets = {0., -15., 15., -30., 30.};
    auto score                              = [&](double degrees) {
        const double angle = degrees * Pi / 180.;
        const double dx = std::cos(angle), dy = std::sin(angle);
        double cost = 0.;
        for (const auto& g : slopes) {
            const double rise         = std::abs(g[0] * dx + g[1] * dy);
            const double path_stretch = std::sqrt(1. + rise * rise);
            cost += std::max(path_stretch, rise / z_speed_ratio);
        }
        return cost;
    };

    const double baseline_cost = score(baseline_degrees);
    double best_cost           = baseline_cost;
    double best_angle          = baseline_degrees;
    for (std::size_t i = 1; i < Offsets.size(); ++i) {
        const double angle = baseline_degrees + Offsets[i];
        const double cost  = score(angle);
        if (cost < best_cost) {
            best_cost  = cost;
            best_angle = angle;
        }
    }
    return best_cost < 0.99 * baseline_cost ? best_angle : baseline_degrees;
}

}
