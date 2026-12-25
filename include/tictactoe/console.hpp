#pragma once

#include <iosfwd>

namespace tictactoe {

enum class Mode { two_players, versus_computer };

// Streams are supplied by the caller, allowing deterministic session tests.
class Console final {
  public:
    Console(std::istream &input, std::ostream &output, Mode mode) noexcept;
    int run();

  private:
    std::istream &input_;
    std::ostream &output_;
    Mode mode_;
};

} // namespace tictactoe
