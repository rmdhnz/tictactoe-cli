#pragma once

#include <cstddef>

namespace tictactoe {

enum class Mark { x, o };

[[nodiscard]] constexpr Mark opponent(Mark mark) noexcept {
    return mark == Mark::x ? Mark::o : Mark::x;
}

[[nodiscard]] constexpr char symbol(Mark mark) noexcept {
    return mark == Mark::x ? 'X' : 'O';
}

// Domain coordinates are zero-based; the terminal converts positions 1-9.
struct Move {
    std::size_t index;
};

enum class Outcome { in_progress, x_wins, o_wins, draw };
enum class MoveResult { accepted, out_of_range, occupied, game_over };

} // namespace tictactoe
