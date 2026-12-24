#pragma once
#include "price.h"
#include <cstdint>
#include <spdlog/fmt/bundled/format.h>

struct Fill {
	uint64_t takerOrderId;
	uint64_t makerOrderId;
	Price price;
	uint64_t quantity;
	bool isMakerExhausted;
};

template <>
struct fmt::formatter<Fill> {
	constexpr auto parse(format_parse_context& ctx) { return ctx.begin(); }

	template <typename FormatContext>
	auto format(const Fill& fill, FormatContext& ctx) const {
		return fmt::format_to(ctx.out(),
			" Order ID: {}\n Price: {:.2f}\n Quantity: {}\n Exhausted: {}\n",
			fill.makerOrderId, toDollars(fill.price), fill.quantity, fill.isMakerExhausted);
	}
};