#include <iostream>

int main(int argc, char* argv[])
{
    std::cout << "argc is " << argc << std::endl;
    for (int i = 0; i < argc; i++)
    {
        std::cout << "argv[" << i << "] is " << argv[i] << std::endl;
    }
}