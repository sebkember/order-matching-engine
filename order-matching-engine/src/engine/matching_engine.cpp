#include "engine/matching_engine.h"

MatchingEngine::MatchingEngine() : 
	orderBook_(OrderBook::createDefault()), 
	listeners_({}) 
{}

void MatchingEngine::addListener(Listener* listener) {
	listeners_.push_back(listener);
}

void MatchingEngine::process(Order order) {
	try {
		validateOrder(order);
	}
	catch (const InvalidOrderException& e) {
		notifyOrderRejected(order, e.what());
		return;
	}
	order.id = orderId_++;

	notifyOrderAccepted(order);

	Fills fills = orderBook_.submit(order);
	for (const Fill& fill : fills) {
		notifyTradeOccurred(fill);
	}

	notifyOrderUpdated(order);
}

void MatchingEngine::validateOrder(const Order& order) const {
	if (order.quantity <= 0) {
		throw InvalidOrderException("Order quantity must be positive");
	}

	if (order.price <= 0) {
		throw InvalidOrderException("Order price must be positive");
	}

	if (order.price % TICK_SIZE != 0) {
		throw InvalidOrderException("Order price must be a multiple of tick size");
	}
}

void MatchingEngine::notifyOrderAccepted(const Order& order) {
	for (Listener* listener : listeners_) {
		listener->onOrderAccepted(order);
	}
}

void MatchingEngine::notifyOrderRejected(const Order& order, const std::string& reason) {
	for (Listener* listener : listeners_) {
		listener->onOrderRejected(order, reason);
	}
}

void MatchingEngine::notifyTradeOccurred(const Fill& fill) {
	for (Listener* listener : listeners_) {
		listener->onTrade(fill);
	}
}

void MatchingEngine::notifyOrderUpdated(const Order& order) {
	for (Listener* listener : listeners_) {
		listener->onOrderUpdated(order);
	}
}