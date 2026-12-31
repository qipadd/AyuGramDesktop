#include "history_forward_batches.h"

#include <cstdlib>

constexpr bool CheckPlan(bool large) {
	using namespace HistoryForward;
	for (const auto count : { 0, 1, 99, 100, 101, 200, 201, 10001 }) {
		if (!large && count > 201) {
			continue;
		}
		auto plan = Plan();
		for (auto id = count; id > 0; --id) {
			plan.append(id, true, 0);
			plan.append(id, true, 0);
		}
		plan.finish();
		if (plan.size() != count) {
			return false;
		}
		auto sent = 0;
		while (sent < count) {
			const auto end = plan.batchEnd(sent);
			if (end != std::min(sent + 100, count)) {
				return false;
			}
			while (sent < end) {
				if (plan.id(sent) != sent + 1) {
					return false;
				}
				++sent;
			}
		}
	}
	auto plan = Plan();
	for (auto i = 110; i > 0; --i) {
		plan.append(i, i != 7, (i >= 98 && i <= 103) ? 42 : 0);
	}
	if (plan.offset() != 1) {
		return false;
	}
	plan.finish();
	if (plan.skipped() != 1 || plan.size() != 109) {
		return false;
	}
	if (plan.batchEnd(0) != 96) {
		return false;
	}
	if (plan.id(96) != 98) {
		return false;
	}
	if (plan.batchEnd(96) != 109) {
		return false;
	}
	return true;
}

static_assert(CheckPlan(false));

int main() {
	return CheckPlan(true) ? EXIT_SUCCESS : EXIT_FAILURE;
}
