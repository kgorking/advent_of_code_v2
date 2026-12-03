import gs;
import aoc;
using namespace std::literals;

template <int N>
static auto grid_to_bitset(string grid) -> std::array<std::array<bool, N>, N> {
    return grid
        .split('\n')
        .map([](string s) {
            std::array<bool, N> arr{};
            for (int i=0; i<arr.size(); i++)
                arr[i] = s[i] == '#';
            return arr;
        })
        .chunk<N>()
        .to();
}

template <int N>
static uint64 part1(std::array<std::array<bool, N>, N> grid) {
    uint64 count = 0;
    std::vector<int> trees{};

    for (int a=0; a<N; a++) {
        for (int b=0; b < N; b++) {
            if (grid[a][b])
                trees.push_back(b);
        }
        if (trees.empty())
            continue;

        for (int i = 0; i < trees.size() - 1; i++) {
            for (int j=i+1; j < trees.size(); j++) {
                int const tree1 = trees[i];
                int const tree2 = trees[j];
                int const dist = tree2 - tree1;
                if (a + dist < N)
                    count += (grid[a+dist][tree1] && grid[a+dist][tree2]);
            }
        }

        trees.clear();
    }
    return count;
}

template <int N>
static uint64 part2(std::array<std::array<bool, N>, N> forrest) {
    uint64 count = 0;

    kg::grid g {forrest};
    std::vector<kg::pos2di> trees{g.find_all(1)};

    for (int i = 0; i < trees.size() - 1; i++) {
        for (int j=i+1; j < trees.size(); j++) {
            auto const tree1 = trees[i];
            auto const tree2 = trees[j];
            if (tree1.x >= tree2.x || tree1.y > tree2.y) {
                // Only check trees to my right and above me
                continue;
            }

            auto offset = tree2 - tree1;
            kg::pos2di const tree3 = tree2 + offset.rotate();
            kg::pos2di const tree4 = tree3 + offset.rotate();
            count += (g[tree3] && g[tree4]);
        }
    }

    return count;
}

static test t1("Sample", [] {
    string sample1 = "#...#\n.....\n.....\n.....\n#...#";
    string sample2 = "#...#\n.....\n..#.#\n.....\n#.#.#";
    string sample3 = "#.#.#\n.....\n#.#.#\n.....\n#.#.#";

    auto grid1 = grid_to_bitset<5>(sample1);
    auto grid2 = grid_to_bitset<5>(sample2);
    auto grid3 = grid_to_bitset<5>(sample3);
    test::equals(part1(grid1), 1);
    test::equals(part1(grid2), 2);
    test::equals(part1(grid3), 5);

    string sample4 = ".#...\n....#\n.....\n#....\n...#.";
    string sample5 = "..#..\n.....\n#...#\n.....\n..#..";
    auto grid4 = grid_to_bitset<5>(sample4);
    auto grid5 = grid_to_bitset<5>(sample5);
    test::equals(part2(grid4), 1);
    test::equals(part2(grid5), 1);

    string sample8 = "..#....\n....#..\n.#....#\n...#...\n#....#.\n..#....\n....#..";
    auto grid8 = grid_to_bitset<7>(sample8);
    test::equals(part2(grid8), 6);

    string sample9 = "#.###\n.##.#\n##.##\n.#.#.\n.##.#";
    auto grid9 = grid_to_bitset<5>(sample9);
    test::equals(part2(grid9), 5);

    string sample10 = "#######\n#######\n#######\n#######\n#######\n#######\n#######";
    auto grid10 = grid_to_bitset<7>(sample10);
    test::equals(part2(grid10), 196);
});

static test t2("Actual", [] {
    string input = read_input(2026, 3);
    auto grid = grid_to_bitset<141>(input);
    test::equals(part1(grid), 349);
    test::equals(part2(grid), 1862);
});

static benchmark b1("Part 1", [](benchmark::context &ctx) {
    string input = read_input(2026, 3);
    auto grid = grid_to_bitset<141>(input);
    while (ctx.keep_running())
        part1(grid);
});

static benchmark b2("Part 2", [](benchmark::context &ctx) {
    string input = read_input(2026, 3);
    auto grid = grid_to_bitset<141>(input);
    while (ctx.keep_running())
        part2(grid);
});
