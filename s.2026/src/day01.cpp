import gs;
import aoc;

auto histogram(std::vector<int16>& vec) -> std::vector<std::pair<int16, int16>> {
    std::ranges::sort(vec);
    std::vector<std::pair<int16, int16>> histogram{};
    histogram.emplace_back(vec[0], int16{1});
    for (uint64 i=1; i<vec.size(); i++) {
        if (vec[i] == vec[i-1]) {
            histogram.back().second++;
        } else {
            histogram.emplace_back(vec[i], int16{1});
        }
    }
    return histogram;
}

int64 top_3(std::vector<int16>& vec, auto comp) {
    auto hist = histogram(vec);
    std::ranges::partial_sort(hist, hist.begin() + 3, comp, &std::pair<int16, int16>::second);
    return hist[0].first * hist[1].first * hist[2].first;
}

int64 part1(std::vector<int16>& vec) {
    return top_3(vec, std::greater{});
}

int64 part2(std::vector<int16>& vec) {
    return top_3(vec, std::less{});
}

static test t1("Day 01 - sample", [] {
    string sample = "57 57 55 57 76 78 57 45 43 78 43 76 43 78 57 45 57 76 43 43 76";
    auto vec = sample.split(' ').map(&string::to_int<int16>).to<std::vector>();
    test::equals(part1(vec), 186276);
    test::equals(part2(vec), 193050);
});

static test t2("Day 01", [] {
    string input = read_input(2026, 1);
    input.remove_postfix(1);
    auto vec = input.split('\n').map(&string::to_int<int16>).to<std::vector>();
    test::equals(part1(vec), 138371296);
    test::equals(part2(vec), 445611491);
});
