import gs;
import aoc;

auto xf1 = [](int64 n) { return n*n; };
auto xf2 = [](int64 n) { return 4*n - 4; };
auto xf3 = [](int64 n) { return (n&1) ? n*n - 1 : 0; };

int64 part_x(sequence<int64> input, int i, auto fn) {
    int64 sum = 0;
    for (int64 const value : input) {
        // Find the lower bound
        int64 x = fn(i);
        while (x < value) {
            i += 1;
            x = fn(i);
        }

        sum += x - value;
    }
    return sum;
}

static test t1("Day 01 - sample", [] {
    string input = read_input(2026, 1);
    test::equals("x", input);
});

static test t2("Day 01", [] {
    test::equals(2, 2);
});
