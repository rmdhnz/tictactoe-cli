#include "tictactoe/game.hpp"

namespace tictactoe {

Outcome Game::outcome() const noexcept {
    if (const auto winner = board_.winner()) {
        return *winner == Mark::x ? Outcome::x_wins : Outcome::o_wins;
    }
    return board_.full() ? Outcome::draw : Outcome::in_progress;
}

MoveResult Game::play(Move move) noexcept {
    if (outcome() != Outcome::in_progress) {
        return MoveResult::game_over;
    }
    if (move.index >= Board::cell_count) {
        return MoveResult::out_of_range;
    }
    if (!board_.place(move, current_player_)) {
        return MoveResult::occupied;
    }
    if (outcome() == Outcome::in_progress) {
        current_player_ = opponent(current_player_);
    }
    return MoveResult::accepted;
}

} // namespace tictactoe
