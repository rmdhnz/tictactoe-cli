#include "tictactoe/ai.hpp"
#include "tictactoe/console.hpp"

#include <array>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <source_location>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>

namespace {

using namespace tictactoe;

void require(bool condition, std::string_view expression,
             const std::source_location location = std::source_location::current()) {
    if (!condition) {
        throw std::runtime_error(std::string{location.file_name()} + ":" +
                                 std::to_string(location.line()) + ": " + std::string{expression});
    }
}

#define CHECK(expression) require((expression), #expression)

Game game_after(std::initializer_list<std::size_t> moves) {
    Game game;
    for (const auto index : moves) {
        CHECK(game.play(Move{index}) == MoveResult::accepted);
    }
    return game;
}

std::string snapshot(const Game& game) {
    std::string result;
    for (std::size_t i = 0; i < Board::cell_count; ++i) {
        const auto cell = game.board().at(i);
        result += cell ? symbol(*cell) : '.';
    }
    result += symbol(game.current_player());
    return result;
}

void board_contract() {
    Board board;
    CHECK(!board.full());
    CHECK(!board.winner());
    for (std::size_t i = 0; i < Board::cell_count; ++i) {
        CHECK(board.empty(i));
        CHECK(!board.at(i));
    }
    CHECK(!board.empty(Board::cell_count));
    CHECK(!board.place(Move{Board::cell_count}, Mark::x));
    CHECK(!board.place(Move{std::numeric_limits<std::size_t>::max()}, Mark::o));
    CHECK(board.place(Move{0}, Mark::x));
    CHECK(!board.place(Move{0}, Mark::o));
    CHECK(board.at(0) == Mark::x);

    bool threw = false;
    try {
        (void)board.at(Board::cell_count);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    CHECK(threw);
}

void winning_lines() {
    constexpr std::array<std::array<std::size_t, 3>, 8> lines{{
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6},
        {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6},
    }};
    for (const auto mark : {Mark::x, Mark::o}) {
        for (const auto& line : lines) {
            Board board;
            CHECK(board.place(Move{line[0]}, mark));
            CHECK(board.place(Move{line[1]}, mark));
            CHECK(!board.winner());
            CHECK(board.place(Move{line[2]}, mark));
            CHECK(board.winner() == mark);
        }
    }
}

void game_rules() {
    Game game;
    CHECK(game.current_player() == Mark::x);
    CHECK(game.outcome() == Outcome::in_progress);
    const auto initial = snapshot(game);
    CHECK(game.play(Move{9}) == MoveResult::out_of_range);
    CHECK(game.play(Move{std::numeric_limits<std::size_t>::max()}) == MoveResult::out_of_range);
    CHECK(snapshot(game) == initial);
    CHECK(game.play(Move{0}) == MoveResult::accepted);
    CHECK(game.current_player() == Mark::o);
    const auto after_move = snapshot(game);
    CHECK(game.play(Move{0}) == MoveResult::occupied);
    CHECK(snapshot(game) == after_move);

    const auto x_win = game_after({0, 3, 1, 4, 2});
    CHECK(x_win.outcome() == Outcome::x_wins);
    CHECK(x_win.current_player() == Mark::x);
    const auto o_win = game_after({0, 3, 1, 4, 8, 5});
    CHECK(o_win.outcome() == Outcome::o_wins);
    const auto draw = game_after({0, 1, 2, 4, 3, 5, 7, 6, 8});
    CHECK(draw.outcome() == Outcome::draw);
    CHECK(draw.board().full());
    CHECK(!draw.board().winner());
    const auto final_win = game_after({0, 1, 4, 2, 5, 3, 6, 7, 8});
    CHECK(final_win.board().full());
    CHECK(final_win.outcome() == Outcome::x_wins);

    auto copy = game;
    CHECK(copy.play(Move{1}) == MoveResult::accepted);
    CHECK(snapshot(game) == after_move);
    CHECK(snapshot(copy) != after_move);
}

// Independent rules oracle: calculate row, column and diagonal sums, rather
// than consulting Board::winner() or Game::outcome().
Outcome reference_outcome(const Board& board) {
    std::array<int, Board::cell_count> values{};
    bool full = true;
    for (std::size_t i = 0; i < values.size(); ++i) {
        const auto cell = board.at(i);
        values[i] = cell ? (*cell == Mark::x ? 1 : -1) : 0;
        full = full && cell.has_value();
    }
    std::array<int, 8> sums{};
    for (std::size_t row = 0; row < 3; ++row) {
        for (std::size_t column = 0; column < 3; ++column) {
            sums[row] += values[row * 3 + column];
            sums[3 + column] += values[row * 3 + column];
            if (row == column) {
                sums[6] += values[row * 3 + column];
            }
            if (row + column == 2) {
                sums[7] += values[row * 3 + column];
            }
        }
    }
    for (const auto sum : sums) {
        if (sum == 3) {
            return Outcome::x_wins;
        }
        if (sum == -3) {
            return Outcome::o_wins;
        }
    }
    return full ? Outcome::draw : Outcome::in_progress;
}

void visit_states(const Game& game, std::unordered_set<std::string>& visited) {
    const auto before = snapshot(game);
    if (!visited.insert(before).second) {
        return;
    }
    const auto expected = reference_outcome(game.board());
    CHECK(game.outcome() == expected);
    const bool terminal = expected != Outcome::in_progress;
    for (std::size_t i = 0; i <= Board::cell_count; ++i) {
        auto child = game;
        const auto result = child.play(Move{i});
        if (terminal) {
            CHECK(result == MoveResult::game_over);
            CHECK(snapshot(child) == before);
        } else if (i == Board::cell_count) {
            CHECK(result == MoveResult::out_of_range);
            CHECK(snapshot(child) == before);
        } else if (!game.board().empty(i)) {
            CHECK(result == MoveResult::occupied);
            CHECK(snapshot(child) == before);
        } else {
            CHECK(result == MoveResult::accepted);
            CHECK(child.board().at(i) == game.current_player());
            for (std::size_t j = 0; j < Board::cell_count; ++j) {
                if (i != j) {
                    CHECK(child.board().at(j) == game.board().at(j));
                }
            }
            CHECK(child.current_player() ==
                  (reference_outcome(child.board()) == Outcome::in_progress
                       ? opponent(game.current_player()) : game.current_player()));
            visit_states(child, visited);
        }
    }
    CHECK(snapshot(game) == before);
}

void exhaustive_game_states() {
    std::unordered_set<std::string> visited;
    visit_states(Game{}, visited);
    CHECK(visited.size() == 5478);
}

void ai_tactics() {
    const Game initial;
    CHECK(choose_best_move(initial)->index == 4);
    const auto winning = game_after({0, 3, 1, 4});
    CHECK(choose_best_move(winning)->index == 2);
    const auto blocking = game_after({0, 4, 1});
    CHECK(choose_best_move(blocking)->index == 2);
    const auto win_over_block = game_after({0, 3, 1, 4, 8});
    CHECK(choose_best_move(win_over_block)->index == 5);
    CHECK(!choose_best_move(game_after({0, 3, 1, 4, 2})));
    CHECK(!choose_best_move(game_after({0, 1, 2, 4, 3, 5, 7, 6, 8})));
}

void explore_opponent_choices(const Game& game, Mark ai, std::unordered_set<std::string>& visited) {
    const auto before = snapshot(game);
    if (!visited.insert(before).second) {
        return;
    }
    const auto outcome = reference_outcome(game.board());
    if (outcome != Outcome::in_progress) {
        CHECK(outcome != (ai == Mark::x ? Outcome::o_wins : Outcome::x_wins));
        return;
    }
    if (game.current_player() == ai) {
        const auto move = choose_best_move(game);
        CHECK(move.has_value());
        CHECK(snapshot(game) == before);
        auto child = game;
        CHECK(child.play(*move) == MoveResult::accepted);
        explore_opponent_choices(child, ai, visited);
    } else {
        for (std::size_t i = 0; i < Board::cell_count; ++i) {
            if (game.board().empty(i)) {
                auto child = game;
                CHECK(child.play(Move{i}) == MoveResult::accepted);
                explore_opponent_choices(child, ai, visited);
            }
        }
    }
}

void ai_never_loses() {
    for (const auto mark : {Mark::x, Mark::o}) {
        std::unordered_set<std::string> visited;
        explore_opponent_choices(Game{}, mark, visited);
        CHECK(visited.size() > 100);
    }
}

std::string session(std::string_view script, Mode mode = Mode::two_players) {
    std::istringstream input{std::string{script}};
    std::ostringstream output;
    CHECK((Console{input, output, mode}.run() == 0));
    return output.str();
}

bool contains(const std::string& text, std::string_view fragment) {
    return text.find(fragment) != std::string::npos;
}

void console_games() {
    CHECK(contains(session("1\n4\n2\n5\n3\nn\n"), "Pemain X menang!"));
    CHECK(contains(session("1\n4\n2\n5\n9\n6\nn\n"), "Pemain O menang!"));
    CHECK(contains(session("1\n2\n3\n5\n4\n6\n8\n7\n9\nn\n"), "Permainan seri!"));
    const auto replay = session("1\n4\n2\n5\n3\nwrong\n Y \n1\n4\n2\n5\n3\nn\n");
    CHECK(contains(replay, "Jawab y atau n."));
    const auto first_win = replay.find("Pemain X menang!");
    CHECK(first_win != std::string::npos);
    CHECK(replay.find("Pemain X menang!", first_win + 1) != std::string::npos);
    CHECK(contains(session("1\nq\n", Mode::versus_computer), "Komputer memilih 5."));
    CHECK(contains(session("1\n2\n4\nn\n", Mode::versus_computer), "Pemain O menang!"));
}

void console_input_validation() {
    const auto output = session("\nhello\n0\n10\n-1\n1x\n1 2\n99999999999999999999999\n 1 \n1\nQ\n");
    CHECK(contains(output, "Input tidak valid."));
    CHECK(contains(output, "Kotak sudah terisi."));
    CHECK(contains(output, "Giliran O"));
    CHECK(contains(output, "Sampai jumpa!"));
    CHECK(contains(session(""), "Input berakhir."));
    CHECK(contains(session("1\n"), "Input berakhir."));
    CHECK(contains(session("1\n4\n2\n5\n3\n"), "Input berakhir."));
    CHECK(contains(session("q"), "Sampai jumpa!"));
    CHECK(contains(session("1\r\n4\r\n2\r\n5\r\n3\r\nn\r\n"), "Pemain X menang!"));

    std::istringstream failed;
    failed.setstate(std::ios::badbit);
    std::ostringstream messages;
    CHECK((Console{failed, messages, Mode::two_players}.run() == 1));
}

} // namespace

int main() {
    using Test = std::pair<std::string_view, void (*)()>;
    const std::array tests{
        Test{"board contract", board_contract},
        Test{"all winning lines", winning_lines},
        Test{"game rules and snapshots", game_rules},
        Test{"all 5478 reachable game states", exhaustive_game_states},
        Test{"AI tactics", ai_tactics},
        Test{"AI cannot lose as X or O", ai_never_loses},
        Test{"console games and replay", console_games},
        Test{"console input and EOF handling", console_input_validation},
    };
    int failures = 0;
    for (const auto& [name, test] : tests) {
        try {
            test();
            std::cout << "[PASS] " << name << '\n';
        } catch (const std::exception& error) {
            ++failures;
            std::cerr << "[FAIL] " << name << ": " << error.what() << '\n';
        }
    }
    std::cout << tests.size() << " groups, " << failures << " failed\n";
    return failures == 0 ? 0 : 1;
}
