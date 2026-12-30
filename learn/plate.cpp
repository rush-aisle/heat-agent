#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

int main() {
    const double PI = 3.14159265358979323846;
    int n = 15;                        
    double r = 0.2;                    
    int steps = 64;
    double h = 1.0 / (n + 1);
    double dt = r * h * h;
    int W = n + 2;                     

    std::vector<double> u(W * W, 0.0);       
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            u[i * W + j] = std::sin(PI * i * h) * std::sin(PI * j * h);

    for (int s = 0; s < steps; ++s) {
        std::vector<double> next = u;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                int k = i * W + j;
                next[k] = u[k] + r * (u[k - 1] + u[k + 1] + u[k - W] + u[k + W] - 4 * u[k]);
            }
        u = next;
    }

    double t = steps * dt;
    double worst = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            double exact = std::sin(PI * i * h) * std::sin(PI * j * h) * std::exp(-2 * PI * PI * t);
            worst = std::max(worst, std::fabs(u[i * W + j] - exact));
        }
    std::cout << "time " << t << ", biggest error " << worst << "\n";
}