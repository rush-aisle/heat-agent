#include <iostream>
#include <vector>

int main() {
    double r = 0.25;
    std::vector<double> u = {0, 0, 100, 0, 0};   

    for (int s = 0; s < 6; ++s) {                
        std::vector<double> next = u;           
        for (int i = 1; i <= 3; ++i) {
            next[i] = u[i] + r * (u[i-1] + u[i+1] - 2 * u[i]);
        }
        u = next;                                

        std::cout << "step " << s + 1 << ":";
        for (double x : u) std::cout << " " << x;
        std::cout << "\n";
    }
}