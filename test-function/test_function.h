#ifndef TEST_FUNCTION_H_INCLUDED
#define TEST_FUNCTION_H_INCLUDED

#include <utility>
#include <cmath>

double norm(double x, double y)
{
    return std::sqrt(x * x + y * y);
}

double sphere_function(double x, double y)
{
    return x * x + y * y;
}

std::pair<double, double> sphere_gradient(double x, double y)
{
    double dx = 2 * x;
    double dy = 2 * y;
    return {dx, dy};
}

double rastrigin_function(double x, double y)
{
    return 20 + (x * x - 10 * cos(2 * M_PI * x)) + (y * y - 10 * cos(2 * M_PI * y));
}

std::pair<double, double> rastrigin_gradient(double x, double y)
{
    double dx = 2 * x + 20 * M_PI * sin(2 * M_PI * x);
    double dy = 2 * y + 20 * M_PI * sin(2 * M_PI * y);
    return {dx, dy};
}

double ackley_function(const std::vector<double> &x)
{
    int d = x.size();
    double sum1 = 0.0;
    double sum2 = 0.0;
    const double PI = std::acos(-1.0);

    for (int i = 0; i < d; ++i)
    {
        sum1 += x[i] * x[i];
        sum2 += std::cos(2.0 * PI * x[i]);
    }

    double term1 = -20.0 * std::exp(-0.2 * std::sqrt(sum1 / d));
    double term2 = -std::exp(sum2 / d);

    return term1 + term2 + 20.0 + std::exp(1.0);
}

#endif