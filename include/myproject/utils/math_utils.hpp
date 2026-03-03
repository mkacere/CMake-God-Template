#pragma once

#include <algorithm>
#include <concepts>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace myproject::utils {

template <std::floating_point T = double>
[[nodiscard]] constexpr auto mean(std::span<const T> values) -> T {
    if (values.empty()) {
        throw std::invalid_argument("mean() called on empty range");
    }
    return std::accumulate(values.begin(), values.end(), T{0}) /
           static_cast<T>(values.size());
}

template <std::totally_ordered T>
constexpr void clamp_all(std::span<T> values, T lo, T hi) {
    std::ranges::transform(values, values.begin(),
                           [&](T v) { return std::clamp(v, lo, hi); });
}

template <std::totally_ordered T>
[[nodiscard]] auto sorted(std::vector<T> v) -> std::vector<T> {
    std::ranges::sort(v);
    return v;
}

}  // namespace myproject::utils
