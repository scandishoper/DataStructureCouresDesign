#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc == 2) {
        std::string arg = argv[1];
        if (arg == "--version") {
            std::cout << "[OK] version=0.1" << std::endl;
            return 0;
        }
    }
    
    if (argc == 1) {
        std::cout << "[OK] version=0.1" << std::endl;
        return 0;
    }
    
    std::cerr << "[ERR:ARG] Unknown argument" << std::endl;
    return 1;
}
