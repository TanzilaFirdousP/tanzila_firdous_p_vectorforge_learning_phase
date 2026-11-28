
#include "DistanceMetric.h"

#include <cmath>
#include <stdexcept>


// Euclidean Distance (L2)
double EuclideanMetric::calculate(
    const std::vector<double>& a,
    const std::vector<double>& b) const
{
    if (a.empty() || a.size() != b.size()) {
        throw std::invalid_argument("Invalid vector dimensions");
    }

    double sum = 0.0;

    for (std::size_t i = 0; i < a.size(); i++) {
        double difference = a[i] - b[i];
        sum += difference * difference;
    }

    return std::sqrt(sum);
}


// Cosine Distance
double CosineMetric::calculate(
    const std::vector<double>& a,
    const std::vector<double>& b) const
{
    if (a.empty() || a.size() != b.size()) {
        throw std::invalid_argument("Invalid vector dimensions");
    }

    double dotProduct = 0.0;
    double magnitudeA = 0.0;
    double magnitudeB = 0.0;

    for (std::size_t i = 0; i < a.size(); i++) {
        dotProduct += a[i] * b[i];

        magnitudeA += a[i] * a[i];
        magnitudeB += b[i] * b[i];
    }

    if (magnitudeA == 0.0 || magnitudeB == 0.0) {
        throw std::invalid_argument("Cosine distance undefined for zero vectors");
    }

    double cosineSimilarity =
        dotProduct / (std::sqrt(magnitudeA) * std::sqrt(magnitudeB));

    return 1.0 - cosineSimilarity;
}


// Dot Product Based Distance
double DotProductMetric::calculate(
    const std::vector<double>& a,
    const std::vector<double>& b) const
{
    if (a.empty() || a.size() != b.size()) {
        throw std::invalid_argument("Invalid vector dimensions");
    }

    double dotProduct = 0.0;

    for (std::size_t i = 0; i < a.size(); i++) {
        dotProduct += a[i] * b[i];
    }

    return -dotProduct;
}
