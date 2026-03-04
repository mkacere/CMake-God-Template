#include <myproject/core/data_processor.hpp>

#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <string>

namespace myproject::core {

DataProcessor::DataProcessor(std::string name)
    : m_name{std::move(name)} {}

void DataProcessor::add(const double value) {
    m_data.push_back(value);
}

void DataProcessor::add_batch(std::span<const double> values) {
    m_data.insert(m_data.end(), values.begin(), values.end());
}

auto DataProcessor::count() const noexcept -> std::size_t {
    return m_data.size();
}

auto DataProcessor::sum() const noexcept -> double {
    return std::accumulate(m_data.begin(), m_data.end(), 0.0);
}

auto DataProcessor::mean() const -> double {
    if (m_data.empty()) {
        throw std::runtime_error("mean() on empty DataProcessor");
    }
    return sum() / static_cast<double>(m_data.size());
}

auto DataProcessor::min() const -> double {
    if (m_data.empty()) {
        throw std::runtime_error("min() on empty DataProcessor");
    }
    return *std::ranges::min_element(m_data);
}

auto DataProcessor::max() const -> double {
    if (m_data.empty()) {
        throw std::runtime_error("max() on empty DataProcessor");
    }
    return *std::ranges::max_element(m_data);
}

auto DataProcessor::name() const noexcept -> const std::string& {
    return m_name;
}

auto DataProcessor::sorted_data() const -> std::vector<double> {
    std::vector<double> copy = m_data;
    std::ranges::sort(copy);
    return copy;
}

void DataProcessor::clear() noexcept {
    m_data.clear();
}

}  // namespace myproject::core
