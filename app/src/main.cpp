#include <iostream>

int main(int, char**) {
    std::cout << "Hello World!" << "\n";
    return 0;
}

#include <cstring>
void f(char* s) {
    if (s == nullptr) { /* doit déclencher modernize-use-nullptr */ }
    int x = 0;
    for (int i = 0; i < 10; i++) x += i;  // performance-...
    std::cout << x << "\n";
}