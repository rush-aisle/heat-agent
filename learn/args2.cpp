#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "give me a number" << std::endl;
        return 1;
    }
    int n = std::stoi(argv[1]);
    std::cout << "n + 1 is " << n + 1 << std::endl;
}