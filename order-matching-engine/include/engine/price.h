#pragma once
#include <cstdint>

using Price = int64_t;

inline constexpr Price PRICE_SCALE = 10'000; // units per dollar
inline constexpr Price TICK_SIZE = 100; // units per cent

constexpr double toDollars(Price price) {
	return static_cast<double>(price) / PRICE_SCALE;
}