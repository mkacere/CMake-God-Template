#pragma once

#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace myproject::core {

class DataProcessor {
public:
    explicit DataProcessor(std::string name);

    void add(double value);
    void add_batch(std::span<const double> values);

    [[nodiscard]] auto count() const noexcept -> std::size_t;
    [[nodiscard]] auto sum()   const noexcept -> double;
    [[nodiscard]] auto mean()  const -> double;
    [[nodiscard]] auto min()   const -> double;
    [[nodiscard]] auto max()   const -> double;
    [[nodiscard]] auto name()  const noexcept -> const std::string&;

    [[nodiscard]] auto sorted_data() const -> std::vector<double>;

    void clear() noexcept;

private:
    std::string         m_name;
    std::vector<double> m_data;
};

}  // namespace myproject::core
