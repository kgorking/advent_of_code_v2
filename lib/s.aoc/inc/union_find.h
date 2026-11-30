namespace kg {

template <int N>
	requires (N > 0)
class union_find {
	std::array<int, N> parent;
	std::array<int, N> size;

public:
	constexpr union_find() {
		std::ranges::iota(parent, 0);
		std::ranges::fill(size, 1);
	}

	constexpr int find(int x) const {
		if (x != parent[x])
			x = find(parent[x]);
		return x;
	};

	constexpr bool same(int x, int y) const {
		return find(x) == find(y);
	};

	constexpr void unite(int x, int y) {
		x = find(x);
		y = find(y);

		if (x == y)
			return;
		
		if (size[x] < size[y])
			std::swap(x, y);

		parent[y] = x;
		size[x] += size[y];
		size[y] = 0;
	};
	
	constexpr std::span<int const, N> sizes() const {
		return size;
	};
};
} // namespace kg