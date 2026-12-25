#include "tictactoe/console.hpp"

#include "tictactoe/ai.hpp"

#include <charconv>
#include <istream>
#include <ostream>
#include <string>
#include <string_view>
#include <system_error>

namespace tictactoe {
namespace {
std::string_view trim(std::string_view text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos) {
        return {};
    }
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}
std::optional<Move> parse_move(std::string_view text) {
    if (text.empty()) {
        return std::nullopt;
    }
    unsigned int position = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), position);
    if (error != std::errc{} || end != text.data() + text.size() || position < 1 || position > 9) {
        return std::nullopt;
    }
    return Move{position - 1U};
}
void render(std::ostream &output, const Board &board) {
    output << '\n';
    for (std::size_t row = 0; row < Board::width; ++row) {
        output << ' ';
        for (std::size_t column = 0; column < Board::width; ++column) {
            const auto index = row * Board::width + column;
            const auto cell = board.at(index);
            output << (cell ? symbol(*cell) : static_cast<char>('1' + index));
            if (column + 1 < Board::width) {
                output << " | ";
            }
        }
        output << '\n';
        if (row + 1 < Board::width) {
            output << "---+---+---\n";
        }
    }
    output << '\n';
}
} // namespace

Console::Console(std::istream &input, std::ostream &output, Mode mode) noexcept
    : input_(input), output_(output), mode_(mode) {}

int Console::run() {
    output_ << "=== Tic Tac Toe ===\n"
            << "Pilih kotak 1-9. Ketik q untuk keluar. X mulai lebih dulu.\n";
    if (mode_ == Mode::versus_computer) {
        output_ << "Anda: X | Komputer: O\n";
    } else {
        output_ << "Mode dua pemain: X dan O bergantian.\n";
    }

    std::string line;
    while (true) {
        Game game;
        render(output_, game.board());
        while (game.outcome() == Outcome::in_progress) {
            if (mode_ == Mode::versus_computer && game.current_player() == Mark::o) {
                const auto move = choose_best_move(game);
                if (!move || game.play(*move) != MoveResult::accepted) {
                    output_ << "Kesalahan internal: komputer tidak memiliki langkah valid.\n";
                    return 1;
                }
                output_ << "Komputer memilih " << move->index + 1 << ".\n";
            } else {
                output_ << "Giliran " << symbol(game.current_player()) << " (1-9/q): " << std::flush;
                if (!std::getline(input_, line)) {
                    output_ << "\nInput berakhir. Sampai jumpa!\n";
                    return input_.bad() ? 1 : 0;
                }
                const auto text = trim(line);
                if (text == "q" || text == "Q") {
                    output_ << "Sampai jumpa!\n";
                    return 0;
                }
                const auto move = parse_move(text);
                if (!move) {
                    output_ << "Input tidak valid. Masukkan angka 1-9 atau q.\n";
                    continue;
                }
                if (game.play(*move) != MoveResult::accepted) {
                    output_ << "Kotak sudah terisi. Pilih kotak lain.\n";
                    continue;
                }
            }
            render(output_, game.board());
        }

        switch (game.outcome()) {
        case Outcome::x_wins:
            output_ << "Pemain X menang!\n";
            break;
        case Outcome::o_wins:
            output_ << "Pemain O menang!\n";
            break;
        case Outcome::draw:
            output_ << "Permainan seri!\n";
            break;
        case Outcome::in_progress:
            break;
        }

        while (true) {
            output_ << "Main lagi? (y/n): " << std::flush;
            if (!std::getline(input_, line)) {
                output_ << "\nInput berakhir. Sampai jumpa!\n";
                return input_.bad() ? 1 : 0;
            }
            const auto answer = trim(line);
            if (answer == "y" || answer == "Y") {
                break;
            }
            if (answer == "n" || answer == "N" || answer == "q" || answer == "Q") {
                output_ << "Sampai jumpa!\n";
                return 0;
            }
            output_ << "Jawab y atau n.\n";
        }
    }
}

} // namespace tictactoe
