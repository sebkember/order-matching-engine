#pragma once
#include <cstdint>
#include "order_book.h"
#include "../common/listener.h"
#include "invalid_order_exception.h"

class MatchingEngine {
public:
	MatchingEngine();

	void addListener(Listener* listener);

	// This is the entry point for the Order object
	// From all points forward THIS object is passed as a reference
	void process(Order order);

	// TODO: void cancel(uint64_t orderId);

private:
	void validateOrder(const Order& order) const;

	void notifyOrderAccepted(const Order& order);

	void notifyOrderRejected(const Order& order, const std::string& reason);

	void notifyTradeOccurred(const Fill& fill);

	void notifyOrderUpdated(const Order& order);

	OrderBook orderBook_;

	std::vector<Listener*> listeners_;

	uint64_t orderId_ = 0;
};