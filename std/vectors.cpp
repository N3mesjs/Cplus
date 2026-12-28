#include <cstddef>
#include <vector>
#include <iostream>

int main(void){
    std::vector<int> a = {1,3,2,4,4};
    std::cout << a.size() << " " << a.capacity() << "\n" << std::endl;
    a.insert(a.end(), 4);
    std::cout << a.size() << " " << a.capacity() << "\n" << std::endl;
}