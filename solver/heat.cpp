#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#include <chrono>
#include <string>
#include <omp.h>

void oneStep(const std::vector<double>& oldPlate, std::vector<double>& newPlate, int n, double r)
{
    int W = n + 2;
    #pragma omp parallel for
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            int k = i * W + j;
            newPlate[k] = oldPlate[k] + r * (oldPlate[k-1] + oldPlate[k+1] + oldPlate[k-W] + oldPlate[k+W] - 4 * oldPlate[k]);
        }
    }
}

int main(int argc, char* argv[])
{
    const double PI = 3.14159265358979323846;
    int n = 1024;
    double r = 0.2;
    int steps = 100;
    for (int a = 1; a + 1 < argc; a += 2)
    {
        std::string flag = argv[a];
        if (flag == "--n")
        {
            n = std::stoi(argv[a+1]);
        }
        else if (flag == "--steps")
        {
            steps = std::stoi(argv[a+1]);
        }
        else if (flag == "--r")
        {
            r = std::stod(argv[a+1]);
        }
    }
    double h = 1.0 / (n + 1);
    double dt = r * h * h;
    int W = n + 2;

    std::vector<double> u(W * W, 0.0);
    std::vector<double> next(W * W, 0.0);    
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            u[i * W + j] = std::sin(PI * i * h) * std::sin(PI * j * h);

    auto start = std::chrono::steady_clock::now();    
    for (int s = 0; s < steps; s++)
    {
        oneStep(u, next, n, r);
        u.swap(next);
    }
    auto stop = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = stop - start;

    double t = steps * dt;
    double worst = 0;
    bool blewUp = false;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if(!std::isfinite(u[i * W + j])) 
            {
                blewUp = true;
            }
            double exact = std::sin(PI * i * h) * std::sin(PI * j * h) * std::exp(-2 * PI * PI * t);
            worst = std::max(worst, std::fabs(u[i * W + j] - exact));
        }
        if (blewUp) 
        {
            worst = -1;
        }
    }

    std::cout << "{\"n\": " << n
              << ", \"threads\": " << omp_get_max_threads()
              << ", \"r\": " << r
              << ", \"steps\": " << steps
              << ", \"seconds\": " << elapsed.count()
              << ", \"linf\": " << worst
              << "}" << std::endl;
}