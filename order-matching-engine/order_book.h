#pragma once

#include <queue>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include <optional>
#include <memory>

#include "order.h"
#include "heap.h"
#include "priority_queue_heap.h"
#include "comparators.h"
#include "fill.h"

using OrderHeap = Heap<Order>;
using Fills = std::vector<Fill>;

class OrderBook {
public:
	OrderBook(std::unique_ptr<OrderHeap> asks, std::unique_ptr<OrderHeap> bids);

	static OrderBook createDefault();

	Fills submit(Order order);

	void cancel(uint64_t orderId);
	
private:

	Fills submitBid(Order& bidOrder);

	Fills submitAsk(Order& askOrder);

	Fills fillIfPossible(Order& order, OrderHeap& oppositeHeap);

	Fills fillMarketOrderIfPossible(Order& order, OrderHeap& oppositeHeap);

	Fills fillLimitOrderIfPossible(Order& order, OrderHeap& oppositeHeap);

	void clearCancelledOrders(OrderHeap& orders);

	std::unique_ptr<OrderHeap> asks_;
	std::unique_ptr<OrderHeap> bids_;

	// Map from order ids to their status
	std::unordered_map<uint64_t, OrderStatus> orderStatus_;
};