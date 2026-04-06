#include "order_book.h"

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

Fills OrderBook::submit(Order order) {

	switch (order.side) {
	case OrderSide::BUY:
		return submitBid(order);

	case OrderSide::SELL:
		return submitAsk(order);

	}
}

Fills OrderBook::submitBid(Order& bid) {
	clearCancelledOrders(*asks_);

	Fills fills = fillIfPossible(bid, *asks_);

	if (bid.status != OrderStatus::FILLED) {
		bids_->push(bid);
	}
	return fills;
}

Fills OrderBook::submitAsk(Order& ask) {
	clearCancelledOrders(*bids_);

	Fills fills = fillIfPossible(ask, *bids_);

	if (ask.status != OrderStatus::FILLED) {
		asks_->push(ask);
	}

	return fills;
}

void OrderBook::clearCancelledOrders(OrderHeap& heap) {
	// Will change soon - will be able to check for cancellation in heap directly
	while (!heap.empty() && orderStatus_[heap.top().id] == OrderStatus::CANCELLED) {
		heap.pop();
	}
}

Fills OrderBook::fillIfPossible(Order& order, OrderHeap& oppositeHeap) {
	switch (order.type) {
	case OrderType::MARKET:
		return fillMarketOrderIfPossible(order, oppositeHeap);

	case OrderType::LIMIT:
		return fillLimitOrderIfPossible(order, oppositeHeap);
	}
}

Fills OrderBook::fillMarketOrderIfPossible(Order& order, OrderHeap& oppositeHeap) {
	// TODO: Check whether resting orders are market/limit
	Fills fills = {};

	while (!oppositeHeap.empty() && order.status != OrderStatus::FILLED) {
		Order bestMatch = oppositeHeap.top();
		oppositeHeap.pop();

		uint64_t quantityFilled;

		if (bestMatch.quantityRemaining() <= order.quantityRemaining()) {
			quantityFilled = bestMatch.quantityRemaining();

			order.quantityFilled += quantityFilled;
			bestMatch.quantityFilled += quantityFilled;
		}
		else {
			quantityFilled = order.quantityRemaining();

			bestMatch.quantityFilled += quantityFilled;
			order.quantityFilled += quantityFilled;
		}

		fills.push_back(Fill{ bestMatch.id, bestMatch.price, quantityFilled });

		order.status = OrderStatus::PARTIALLY_FILLED;
		bestMatch.status = OrderStatus::PARTIALLY_FILLED;

		if (bestMatch.quantityRemaining() == 0) {
			bestMatch.status = OrderStatus::FILLED;
		}
		else {
			oppositeHeap.push(bestMatch);
		}

		if (order.quantityRemaining() == 0) {
			order.status = OrderStatus::FILLED;
		}
	}
	return fills;
}

Fills OrderBook::fillLimitOrderIfPossible(Order& order, OrderHeap& oppositeHeap) {
	return {};
}


// TODO: Refactor to modify the heap directly
void OrderBook::cancel(uint64_t orderId) {
	// Lazy cancellation
	// This order will remain on the heap until it reaches the top
	// At which point it will be discarded
	orderStatus_[orderId] = OrderStatus::CANCELLED;
}