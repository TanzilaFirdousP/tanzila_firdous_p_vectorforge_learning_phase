#pragma once

#include <vector>

class DistanceMetric {
public:
    virtual double calculate(const std::vector<double>& a,
                             const std::vector<double>& b) const = 0;

    virtual ~DistanceMetric() = default;
};


class EuclideanMetric : public DistanceMetric {
public:
    double calculate(const std::vector<double>& a,
                     const std::vector<double>& b) const override;
};


class CosineMetric : public DistanceMetric {
public:
    double calculate(const std::vector<double>& a,
                     const std::vector<double>& b) const override;
};


class DotProductMetric : public DistanceMetric {
public:
    double calculate(const std::vector<double>& a,
                     const std::vector<double>& b) const override;
};
