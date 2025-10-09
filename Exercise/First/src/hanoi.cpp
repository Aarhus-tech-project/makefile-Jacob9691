#include "hanoi.hpp"

// TODO: implement recursively, no loops needed.
std::uint64_t hanoi_moves(int n) {
    if (n <= 0) return 0;
    return 2 * hanoi_moves(n - 1) + 1;
}
