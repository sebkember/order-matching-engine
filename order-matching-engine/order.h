#pragma once
#include <cstdint>

enum class OrderType {
	MARKET,
	LIMIT,
};

enum class OrderSide {
	BUY,
	SELL,
};

enum class OrderStatus {
	OPEN,
	PARTIALLY_FILLED,
	FILLED,
	CANCELLED,
};

struct Order {
	uint64_t id;
	uint64_t timestamp;
	uint64_t quantity;
	double price;
	uint64_t quantityFilled;
	OrderType type;
	OrderSide side;
	OrderStatus status;

	uint64_t quantityRemaining() const {
		return quantity - quantityFilled;
	}
};