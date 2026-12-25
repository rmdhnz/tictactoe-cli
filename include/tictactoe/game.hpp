#pragma once

#include "tictactoe/board.hpp"

namespace tictactoe {

// The aggregate owns turn order and exposes its board read-only.
// Copying a Game creates an independent snapshot, useful for search or replay.
class Game final {
public:
    [[nodiscard]] const Board& board() const noexcept { return board_; }
    // On a terminal board, this remains the mark that made the final move.
    [[nodiscard]] Mark current_player() const noexcept { return current_player_; }
    [[nodiscard]] Outcome outcome() const noexcept;
    [[nodiscard]] MoveResult play(Move move) noexcept;

private:
    Board board_;
    Mark current_player_{Mark::x};
};

} // namespace tictactoe
