#include "engine/order_book.h"

OrderBook::OrderBook(
	std::unique_ptr<OrderHeap> asks,
	std::unique_ptr<OrderHeap> bids
) : asks_(std::move(asks)), bids_(std::move(bids)) {}

OrderBook OrderBook::createDefault() {
	return OrderBook(
		std::make_unique<PriorityQueueHeap<Order, AskComparator>>(),
		std::make_unique<PriorityQueueHeap<Order, BidComparator>>()
	);
}

Fills OrderBook::submit(Order& order) {

	switch (order.side) {
	case OrderSide::BUY:
		return match(order, *bids_, *asks_);

	case OrderSide::SELL:
		return match(order, *asks_, *bids_);
	}
}

Fills OrderBook::match(Order& order, OrderHeap& ownHeap, OrderHeap& oppositeHeap) {
	clearCancelledOrders(oppositeHeap);

	Fills fills = fillIfPossible(order, oppositeHeap);

	if (order.status != OrderStatus::FILLED && order.status != OrderStatus::CANCELLED) {
		switch (order.type) {
		case OrderType::LIMIT:
			ownHeap.push(order);
			break;
		case OrderType::MARKET:
			order.status = OrderStatus::CANCELLED;
			break;
		}
	}
	return fills;
}

void OrderBook::clearCancelledOrders(OrderHeap& heap) {
	// Will change soon - will be able to check for cancellation in heap directly
	// TODO: Fix this as it implicitly adds to orderStatus_
	while (!heap.empty() && orderStatus_[heap.top().id] == OrderStatus::CANCELLED) {
		heap.pop();
	}
}

Fills OrderBook::fillIfPossible(Order& order, OrderHeap& oppositeHeap) {
	Fills fills = {};

	while (!oppositeHeap.empty() && order.quantityRemaining() > 0) {
		Order bestMatch = oppositeHeap.top();

		if (order.type == OrderType::LIMIT && !isLimitMatch(order, bestMatch)) {
			// There will be no better orders in the heap so exit 
			break;
		}
		oppositeHeap.pop();

		Fill fill = fillWithCurrentMatch(order, bestMatch);
		fills.push_back(fill);

		if (bestMatch.quantityRemaining() == 0) {
			bestMatch.status = OrderStatus::FILLED;
		}
		else {
			// TODO: Change this (inefficient)
			oppositeHeap.push(bestMatch);
		}

		if (order.quantityRemaining() == 0) {
			order.status = OrderStatus::FILLED;
		}
	}

	return fills;
}

Fill OrderBook::fillWithCurrentMatch(Order& incoming, Order& sitting) {
	uint64_t quantityFilled;
	bool isSittingOrderExhausted = sitting.quantityRemaining() <= incoming.quantityRemaining();

	if (isSittingOrderExhausted) {
		quantityFilled = sitting.quantityRemaining();

		incoming.quantityFilled += quantityFilled;
		sitting.quantityFilled += quantityFilled;
	}
	else {
		quantityFilled = incoming.quantityRemaining();

		sitting.quantityFilled += quantityFilled;
		incoming.quantityFilled += quantityFilled;
	}

	incoming.status = OrderStatus::PARTIALLY_FILLED;
	sitting.status = OrderStatus::PARTIALLY_FILLED;

	return Fill{ incoming.id, sitting.id, sitting.price, quantityFilled, isSittingOrderExhausted };
}

bool OrderBook::isLimitMatch(const Order& incoming, const Order& sitting) const {
	switch (incoming.side) {
	case OrderSide::BUY:
		return incoming.price >= sitting.price;
	case OrderSide::SELL:
		return incoming.price <= sitting.price;
	}
}


// TODO: Refactor to modify the heap directly
void OrderBook::cancel(uint64_t orderId) {
	// Lazy cancellation
	// This order will remain on the heap until it reaches the top
	// At which point it will be discarded
	orderStatus_[orderId] = OrderStatus::CANCELLED;
}