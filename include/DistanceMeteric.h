#pragma once

#include <vector>

// Defines the common interface for distance calculations.

class DistanceMetric {

public:
    virtual double calculate(
        const std::vector<double>& a,
        const std::vector<double>& b
    ) = 0;

    virtual ~DistanceMetric() = default;
};