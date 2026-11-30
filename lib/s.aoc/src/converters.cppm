export module aoc:converters;
import std;
import gs;

export namespace conv {
    template<std::integral I = int64>
    sequence<I> to_ints(string input) {
        return input
            .split(',')
            .map([](string s) {
                I val{};
                std::from_chars(s.data(), s.data() + s.size(), val, 10);
                return val;
            });
    }
}
