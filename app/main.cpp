#include <myproject/core/data_processor.hpp>
#include <myproject/utils/math_utils.hpp>

#include <iostream>
#include <vector>

int main() {
    myproject::core::DataProcessor dp{"example"};

    std::vector<double> data{3.14, 2.71, 1.41, 1.73, 42.0};
    dp.add_batch(data);

    std::cout << "Processor: " << dp.name()  << '\n'
              << "Count:     " << dp.count() << '\n'
              << "Mean:      " << dp.mean()  << '\n'
              << "Min:       " << dp.min()   << '\n'
              << "Max:       " << dp.max()   << '\n';

    // utils
    std::vector<int> vals{-5, 0, 5, 10, 15};
    myproject::utils::clamp_all<int>(vals, 0, 10);
    std::cout << "Clamped:   ";
    for (auto v : vals) std::cout << v << ' ';
    std::cout << '\n';
}
