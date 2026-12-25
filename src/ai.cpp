#include "tictactoe/ai.hpp"

#include <algorithm>
#include <array>

namespace tictactoe {
namespace {

// Center, corners, then edges provide a stable tie-break between equal scores.
constexpr std::array<std::size_t, Board::cell_count> move_order{4, 0, 2, 6, 8, 1, 3, 5, 7};
constexpr int infinity = 100;

int minimax(const Game &game, Mark perspective, int depth, int alpha, int beta) {
    const auto outcome = game.outcome();
    if (outcome == Outcome::draw) {
        return 0;
    }
    if (outcome != Outcome::in_progress) {
        const bool x_won = outcome == Outcome::x_wins;
        const bool won = x_won == (perspective == Mark::x);
        return won ? 10 - depth : depth - 10;
    }

    const bool maximizing = game.current_player() == perspective;
    int best = maximizing ? -infinity : infinity;
    for (const auto index : move_order) {
        if (!game.board().empty(index)) {
            continue;
        }
        auto next = game;
        (void)next.play(Move{index});
        const int score = minimax(next, perspective, depth + 1, alpha, beta);
        if (maximizing) {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        } else {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (beta <= alpha) {
            break;
        }
    }
    return best;
}

} // namespace

std::optional<Move> choose_best_move(const Game &game) {
    if (game.outcome() != Outcome::in_progress) {
        return std::nullopt;
    }

    std::optional<Move> best_move;
    int best_score = -infinity;
    for (const auto index : move_order) {
        if (!game.board().empty(index)) {
            continue;
        }
        auto next = game;
        (void)next.play(Move{index});
        const int score = minimax(next, game.current_player(), 1, -infinity, infinity);
        if (score > best_score) {
            best_score = score;
            best_move = Move{index};
        }
    }
    return best_move;
}

} // namespace tictactoe
