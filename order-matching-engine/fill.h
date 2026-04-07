#pragma once
#include <cstdint>

struct Fill {
	uint64_t orderId;
	double price;
	uint64_t quantity;
	bool exhausted;
};