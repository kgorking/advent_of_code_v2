export module aoc:grid;
import std;
import :pos2d;
import :views;

export namespace kg {
template <class T>
struct grid {
	using base_type = std::remove_cvref_t<decltype(std::declval<T>()[0][0])>;

	T& ref;
	mutable base_type oob_val = {};

	kg::pos2di find(base_type val) const {
		for (auto [y, line] : ref | std::views::enumerate) {
			for (auto [x, c] : line | std::views::enumerate)
				if (c == val)
					return { (int)x, (int)y };
		}
		return { -1, -1 };
	}

	std::vector<kg::pos2di> find_all(base_type val) const {
		std::vector<kg::pos2di> v{};

		for (int x = 0; x < ref[0].size(); x++) {
			for (int y = 0; y < ref.size(); y++)
				if (ref[y][x] == val)
					v.emplace_back(x, y);
		}

		return v;
	}

	std::vector<kg::pos2di> find_all_order_x(base_type val) const {
		std::vector<kg::pos2di> v{};

		for (int x = 0; x < ref[0].size(); x++) {
			for (int y = 0; y < ref.size(); y++) {
				if (ref[y][x] == val)
					v.emplace_back(x, y);
			}
		}

		return v;
	}

	constexpr auto coords() const {
		return ref | kg::views::coord2d;
	}

	constexpr auto values_and_coords() const {
		return ref | kg::views::with_coord2d;
	}

	template<typename T>
	constexpr base_type& operator[](kg::pos2d<T> p) requires (!std::is_const_v<T>) {
		oob_val = {};
		if (in_bounds(p)) {
			return ref[p.y][p.x];
		} else {
			return oob_val;
		}
	}

	template<typename T>
	constexpr base_type operator[](kg::pos2d<T> p) const {
		if (in_bounds(p)) {
			return ref[p.y][p.x];
		} else {
			return {};
		}
	}

	constexpr bool in_bounds(kg::pos2di p) const {
		return (p.x >= 0 && p.y >= 0 && p.y < ref.size() && p.x < ref[0].size());
	}

	constexpr std::size_t width() const {
		return ref[0].size();
	}

	constexpr std::size_t height() const {
		return ref.size();
	}
};
}