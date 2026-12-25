#pragma once

#include "tictactoe/types.hpp"

#include <array>
#include <optional>

namespace tictactoe {

class Board final {
public:
    static constexpr std::size_t width = 3;
    static constexpr std::size_t cell_count = width * width;
    using Cell = std::optional<Mark>;

    // Throws std::out_of_range for invalid coordinates, including in release builds.
    [[nodiscard]] Cell at(std::size_t index) const;
    [[nodiscard]] bool empty(std::size_t index) const noexcept;
    [[nodiscard]] bool full() const noexcept;
    [[nodiscard]] std::optional<Mark> winner() const noexcept;
    [[nodiscard]] bool place(Move move, Mark mark) noexcept;

private:
    std::array<Cell, cell_count> cells_{};
};

} // namespace tictactoe
