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

S64 part_one(const std::string_view program)
{
    const std::unordered_map<char, S64> indices{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    S64 total_steps = 0;
    S64 offset = 0;

    for (const char ch : program)
    {
        const S64 index = indices.at(ch);
        if (index == offset)
        {
            total_steps += indices.size();
        }
        else if (index > offset)
        {
            total_steps += index - offset;
        }
        else
        {
            total_steps += indices.size() - (offset - index);
        }

        offset = index;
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

SOLVE
{
    const auto program = read_input(std::cin);
    std::cout << part_one(program) << std::endl;
}
