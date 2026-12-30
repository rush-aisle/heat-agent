#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

int main() {
    const double PI = 3.14159265358979323846;
    int n = 9;                       
    double r = 0.25;
    int steps = 100;
    double h = 1.0 / (n + 1);        
    double dt = r * h * h;           

    std::vector<double> u(n + 2, 0.0);          
    for (int i = 1; i <= n; ++i) u[i] = std::sin(PI * i * h);

    for (int s = 0; s < steps; ++s) {
        std::vector<double> next = u;
        for (int i = 1; i <= n; ++i)
            next[i] = u[i] + r * (u[i - 1] + u[i + 1] - 2 * u[i]);
        u = next;
    }

    double t = steps * dt;           
    double worst = 0;
    for (int i = 1; i <= n; ++i) {
        double exact = std::sin(PI * i * h) * std::exp(-PI * PI * t);
        worst = std::max(worst, std::fabs(u[i] - exact));
    }
    std::cout << "time " << t << ", biggest error " << worst << "\n";
}