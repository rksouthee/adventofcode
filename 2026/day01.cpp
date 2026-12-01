#include "aoc.h"

#include <numeric>
#include <unordered_map>

namespace
{

using Pair = std::pair<S64, S64>;

std::vector<S64> read_input(std::istream &is)
{
    using I = std::istream_iterator<S64>;
    return std::vector<S64>{I{is}, I{}};
}

std::vector<Pair> get_counts(const std::span<const S64> ids)
{
    std::unordered_map<S64, S64> counts;
    for (const S64 id : ids)
    {
        counts[id] += 1;
    }

    std::vector<Pair> sorted_counts(counts.begin(), counts.end());
    std::sort(sorted_counts.begin(), sorted_counts.end(),
              [](const Pair &x, const Pair &y) { return x.second > y.second; });
    return sorted_counts;
}

S64 part_one(const std::span<const Pair> ids)
{
    assert(ids.size() >= 3);
    return std::accumulate(ids.begin(), ids.begin() + 3, 1ll, [](S64 total, const Pair &p) { return total * p.first; });
}

S64 part_two(const std::span<const Pair> ids)
{
    assert(ids.size() >= 3);
    return std::accumulate(ids.rbegin(), ids.rbegin() + 3, 1ll,
                           [](S64 total, const Pair &p) { return total * p.first; });
}
} // namespace

TEST_CASE("Part One")
{
}

SOLVE
{
    const std::vector<S64> ids = read_input(std::cin);
    const std::vector<Pair> counts = get_counts(ids);
    std::cout << part_one(counts) << std::endl;
    std::cout << part_two(counts) << std::endl;
}
