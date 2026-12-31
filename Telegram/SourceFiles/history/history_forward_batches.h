#pragma once

#include <algorithm>
#include <vector>

namespace HistoryForward {

inline constexpr auto kLimit = 100;

struct Entry {
	int id = 0;
	unsigned long long album = 0;
};

class Plan {
public:
	[[nodiscard]] constexpr int offset() const {
		return _offset;
	}

	constexpr void append(int id, bool allowed, unsigned long long album) {
		if (id <= 0 || (_offset && id >= _offset)) {
			return;
		}
		_offset = id;
		if (allowed) {
			_items.push_back({ id, album });
		} else {
			++_skipped;
		}
	}

	constexpr void finish() {
		std::reverse(_items.begin(), _items.end());
	}

	[[nodiscard]] constexpr int size() const {
		return int(_items.size());
	}

	[[nodiscard]] constexpr int skipped() const {
		return _skipped;
	}

	[[nodiscard]] constexpr int id(int index) const {
		return _items[index].id;
	}

	[[nodiscard]] constexpr int batchEnd(int start) const {
		const auto limit = start + std::min(kLimit, size() - start);
		if (limit == size() || !_items[limit].album) {
			return limit;
		}
		auto end = limit;
		while (end > start && _items[end - 1].album == _items[limit].album) {
			--end;
		}
		return (end == start) ? limit : end;
	}

private:
	std::vector<Entry> _items;
	int _offset = 0;
	int _skipped = 0;
};

} // namespace HistoryForward
