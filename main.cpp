#include <vector>
#include <iostream>
#include <baseline/baseline.h>

int main() {
    std::vector<int> a = {1, 2, 3, 4};
    std::vector<int> b = {5, 6, 7, 8};
    std::vector<int> result(a.size());
    
    baseline_binary_op(a, b, result, std::divides<int>{});
    
    for (size_t i = 0; i < result.size(); i++)
        std::cout << result[i] << " ";
    
    return 0;
}