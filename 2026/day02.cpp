#include "aoc.h"

#include <unordered_map>

namespace
{
std::string read_input(std::istream &is)
{
    std::string line;
    std::getline(is, line);
    return line;
}

S64 distance(const S64 start, const S64 end, const S64 size)
{
    if (end <= start)
    {
        return size - (start - end);
    }
    return end - start;
}

S64 part_one(const std::string_view program)
{
    const std::unordered_map<char, S64> indices{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    S64 total_steps = 0;
    S64 offset = 0;

    for (const char ch : program)
    {
        const S64 index = indices.at(ch);
        total_steps += distance(offset, index, indices.size());
        offset = index;
    }

    return total_steps;
}

S64 part_two(const std::string_view program)
{
    const std::string waypoints = "roygbv";
    std::unordered_map<char, S64> counts;
    for (const char ch : program)
    {
        counts[ch] += 1;
    }

    S64 total_steps = 0;
    S64 offset = 0;

    for (U64 i = 0; i < program.size(); ++i)
    {
        S64 desired_offset = offset;
        while (true)
        {
            if (const char ch = waypoints[desired_offset]; counts[ch] > 0)
            {
                total_steps += distance(offset, desired_offset, waypoints.size());
                offset = desired_offset;
                counts[ch] -= 1;
                break;
            }

            if (desired_offset == 0)
            {
                desired_offset = waypoints.size();
            }
            --desired_offset;
        }
    }

    return total_steps;
}
} // namespace

TEST_CASE("Part One")
{
    REQUIRE(part_one("roygbv") == 11);
    REQUIRE(part_one("vbgyor") == 30);
    REQUIRE(part_one("vvvvvv") == 35);
}

TEST_CASE("Part Two")
{
    REQUIRE(part_two("rybryb") == 32);
    REQUIRE(part_two("vrvbvg") == 33);
    REQUIRE(part_two("groovyyoyo") == 55);
    REQUIRE(part_two("roygbvroygbvroygbv") == 103);
}

SOLVE
{
    const auto program = read_input(std::cin);
    std::cout << part_one(program) << std::endl;
    std::cout << part_two(program) << std::endl;
}
