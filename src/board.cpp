#include "tictactoe/board.hpp"

#include <algorithm>

namespace tictactoe {

Board::Cell Board::at(std::size_t index) const {
    return cells_.at(index);
}

bool Board::empty(std::size_t index) const noexcept {
    return index < cell_count && !cells_[index].has_value();
}

bool Board::full() const noexcept {
    return std::all_of(cells_.begin(), cells_.end(), [](Cell cell) { return cell.has_value(); });
}

std::optional<Mark> Board::winner() const noexcept {
    static constexpr std::array<std::array<std::size_t, 3>, 8> lines{{
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6},
    }};
    for (const auto& line : lines) {
        const auto mark = cells_[line[0]];
        if (mark && mark == cells_[line[1]] && mark == cells_[line[2]]) {
            return mark;
        }
    }
    return std::nullopt;
}

bool Board::place(Move move, Mark mark) noexcept {
    if (!empty(move.index)) {
        return false;
    }
    cells_[move.index] = mark;
    return true;
}

} // namespace tictactoe
