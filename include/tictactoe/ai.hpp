#pragma once

#include "tictactoe/game.hpp"

#include <optional>

namespace tictactoe {

// Pure deterministic minimax: no I/O, global state, or mutation of the input.
// Returns no move after the game has ended; plays for the current player.
[[nodiscard]] std::optional<Move> choose_best_move(const Game& game);

} // namespace tictactoe
