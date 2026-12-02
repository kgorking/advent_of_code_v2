import gs;
import aoc;
using namespace std::literals;
constexpr auto waypoints = "roygbv"sv;


static uint64 part1(std::string_view path) {
    uint64 distance = 0;
    for (char c : path) {
        do distance += 1;
        while (waypoints[distance % waypoints.size()] != c);
    }
    return distance;
}

static uint64 part2(std::string_view path) {
    std::array<int, 6> counting_sort{};
    for (char c : path) counting_sort[waypoints.find(c)]++;

    return 6 * path.size() // same as summing 6*counting_sort[i] for i in 0..5 
        - (5 - 2*std::ranges::count_if(counting_sort, [last = -1](int n) mutable { return n == 0 && std::exchange(last, n) == 0; }));     // tf is this?
}

static test t1("Day 02 - Sample", [] {
    test::equals(part1("rrr"sv), 3*6);
    test::equals(part1("obbvb"sv), 16);
    test::equals(part1("roygbv"sv), 11);
    test::equals(part1("vbgyor"sv), 30);
    test::equals(part1("vvvvvv"sv), 35);

    test::equals(part2("vrvbvg"sv), 33);
    test::equals(part2("groovyyoyo"sv), 55);
    test::equals(part2("roygbvroygbvroygbv"sv), 103);
});

static test t2("Day 02 - Actual", [] {
    string input = read_input(2026, 2);
    test::equals(part1(input), 3625);
    test::equals(part2(input), 6007);
});

static benchmark b1("Day 02 - Part 1", [](benchmark::context &ctx) {
    string input = read_input(2026, 2);
    while (ctx.keep_running())
        part1(input);
});

static benchmark b2("Day 02 - Part 2", [](benchmark::context &ctx) {
    string input = read_input(2026, 2);
    while (ctx.keep_running())
        part2(input);
});
