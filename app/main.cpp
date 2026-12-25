#include "tictactoe/console.hpp"
#include "tictactoe/version.hpp"

#include <exception>
#include <iostream>
#include <string_view>

namespace {

void usage(std::ostream& output) {
    output << "Penggunaan: tictactoe [--mode pvp|ai] [--help] [--version|-v]\n\n"
           << "  --mode pvp  Dua pemain lokal (default)\n"
           << "  --mode ai   Melawan komputer; Anda X, komputer O\n"
           << "  --help      Tampilkan bantuan\n"
           << "  --version, -v  Tampilkan versi aplikasi\n";
}

} // namespace

int main(int argc, char* argv[]) {
    auto mode = tictactoe::Mode::two_players;
    if (argc == 2) {
        const std::string_view argument{argv[1]};
        if (argument == "--help") {
            usage(std::cout);
            return 0;
        }
        if (argument == "--version" || argument == "-v") {
            std::cout << "tictactoe " << tictactoe::version << '\n';
            return 0;
        }
    }
    if (argc != 1) {
        if (argc != 3 || std::string_view{argv[1]} != "--mode") {
            usage(std::cerr);
            return 2;
        }
        const std::string_view value{argv[2]};
        if (value == "ai") {
            mode = tictactoe::Mode::versus_computer;
        } else if (value != "pvp") {
            usage(std::cerr);
            return 2;
        }
    }

    try {
        return tictactoe::Console{std::cin, std::cout, mode}.run();
    } catch (const std::exception& error) {
        std::cerr << "Program gagal: " << error.what() << '\n';
        return 1;
    }
}
