#include <bits/stdc++.h>
#include "../test-function/test_function.h"

using namespace std;

const double EP = 1e-7;
const int MAX_ITER = 10000;

void gradient_descent(double (*func)(double, double), std::pair<double, double> (*grad_func)(double, double),
                      double x0, double y0, double learning_rate, string filename)
{
    ofstream file(filename);
    file.clear();
    file << "iteration,x,y,func\n";
    file << "0," << x0 << "," << y0 << "," << func(x0, y0) << "\n";

    double x = x0, y = y0;
    int iteration = 0;
    while (true)
    {
        auto [dx, dy] = grad_func(x, y);
        x -= learning_rate * dx;
        y -= learning_rate * dy;

        file << ++iteration << "," << x << "," << y << "," << func(x, y) << "\n";

        if (norm(dx, dy) < EP || iteration == MAX_ITER)
            break;
    }
}

void momentum(double (*func)(double, double), std::pair<double, double> (*grad_func)(double, double),
              double x0, double y0, double learning_rate, double momentum, string filename)
{
    ofstream file(filename);
    file.clear();
    file << "iteration,x,y,func\n";
    file << "0," << x0 << "," << y0 << "," << func(x0, y0) << "\n";

    double x = x0, y = y0;
    double vx = 0.0, vy = 0.0;
    int iteration = 0;
    while (true)
    {
        auto [dx, dy] = grad_func(x, y);
        vx = momentum * vx + learning_rate * dx;
        vy = momentum * vy + learning_rate * dy;
        x -= vx;
        y -= vy;

        file << ++iteration << "," << x << "," << y << "," << func(x, y) << "\n";

        if (norm(vx, vy) < EP || iteration == MAX_ITER)
            break;
    }
}

void gradient_descent_process()
{
    gradient_descent(sphere_function, sphere_gradient, 5.0, 5.0, 0.1, "../results/gradient-descent/sphere_0.1.csv");
    gradient_descent(sphere_function, sphere_gradient, 5.0, 5.0, 0.7, "../results/gradient-descent/sphere_0.7.csv");
    gradient_descent(sphere_function, sphere_gradient, 5.0, 5.0, 1.1, "../results/gradient-descent/sphere_1.1.csv");

    gradient_descent(rastrigin_function, rastrigin_gradient, 1.5, 1.5, 0.002, "../results/gradient-descent/rastrigin_local.csv");
    gradient_descent(rastrigin_function, rastrigin_gradient, 0.4, 0.4, 0.002, "../results/gradient-descent/rastrigin_global.csv");
}

void momentum_process()
{
    momentum(sphere_function, sphere_gradient, 5.0, 5.0, 0.1, 0.5, "../results/momentum/sphere_0.5.csv");
    momentum(sphere_function, sphere_gradient, 5.0, 5.0, 0.1, 0.9, "../results/momentum/sphere_0.9.csv");
    
    momentum(rastrigin_function, rastrigin_gradient, 1.5, 1.5, 0.002, 0.5, "../results/momentum/rastrigin_0.5.csv");
    momentum(rastrigin_function, rastrigin_gradient, 1.5, 1.5, 0.002, 0.98, "../results/momentum/rastrigin_0.98.csv");
}

int main()
{
    gradient_descent_process();
    momentum_process();
}