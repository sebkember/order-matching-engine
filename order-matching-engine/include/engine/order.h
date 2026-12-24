#pragma once
#include "price.h"
#include <cstdint>
#include <iostream>
#include <spdlog/fmt/fmt.h>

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
	time_t timestamp;
	uint64_t quantity;
	Price price;
	uint64_t quantityFilled;
	OrderType type;
	OrderSide side;
	OrderStatus status;

	uint64_t quantityRemaining() const {
		return quantity - quantityFilled;
	}
};

// Marking these as inline because this is a header file and they will be multiply defined otherwise
inline std::ostream& operator<<(std::ostream& os, const OrderType& type) {
	switch (type) {
		case OrderType::MARKET: os << "MARKET"; break;
		case OrderType::LIMIT: os << "LIMIT"; break;
	}
	return os;
}

inline std::ostream& operator<<(std::ostream& os, const OrderSide& side) {
	switch (side) {
		case OrderSide::BUY: os << "BUY"; break;
		case OrderSide::SELL: os << "SELL"; break;
	}
	return os;
}

inline std::ostream& operator<<(std::ostream& os, const OrderStatus& status) {
	switch (status) {
		case OrderStatus::OPEN: os << "OPEN"; break;
		case OrderStatus::PARTIALLY_FILLED: os << "PARTIALLY FILLED"; break;
		case OrderStatus::FILLED: os << "FILLED"; break;
		case OrderStatus::CANCELLED: os << "CANCELLED"; break;
	}
	return os;
}

template <>
struct fmt::formatter<Order> {
	constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

	template <typename FormatContext>
	auto format(const Order& order, FormatContext& ctx) const {
		return fmt::format_to(ctx.out(),
			" Order ID: {}\n Timestamp: {}\n Price: {:.2f}\n Quantity: {}\n	Quantity filled: {}\n Type: {}\n Side: {}\n Status: {}\n",
			order.id, order.timestamp, toDollars(order.price), order.quantity, order.quantityFilled, order.type, order.side, order.status);
	}
};

template <>
struct fmt::formatter<OrderSide> : formatter<string_view> {
	auto format(const OrderSide& side, format_context& ctx) const {
		string_view name = (side == OrderSide::BUY) ? "BUY" : "SELL";
		return formatter<string_view>::format(name, ctx);
	}
};

template <>
struct fmt::formatter<OrderType> : formatter<string_view> {
	auto format(const OrderType& type, format_context& ctx) const {
		string_view name = (type == OrderType::MARKET) ? "MARKET" : "LIMIT";
		return formatter<string_view>::format(name, ctx);
	}
};


template <>
struct fmt::formatter<OrderStatus> : formatter<string_view> {
	auto format(const OrderStatus& s, format_context& ctx) const {
		string_view name = "UNKNOWN";
		switch (s) {
		case OrderStatus::OPEN: name = "OPEN"; break;
		case OrderStatus::PARTIALLY_FILLED: name = "PARTIALLY FILLED"; break;
		case OrderStatus::FILLED: name = "FILLED"; break;
		case OrderStatus::CANCELLED: name = "CANCELLED"; break;
		}
		return formatter<string_view>::format(name, ctx);
	}
};