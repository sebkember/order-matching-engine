#include "network/network_listener.h"

NetworkListener::NetworkListener(TcpConnection* connection) : connection_(connection) {}

void NetworkListener::onOrderAccepted(Order order) {
	std::string message = serialiseOrderAcceptedEvent(order);
	connection_->send(message);
}

void NetworkListener::onOrderRejected(Order order, std::string reason) {
	std::string message = serialiseOrderRejectedEvent(order, reason);
	connection_->send(message);
}

void NetworkListener::onTrade(Fill fill) {
	std::string message = serialiseTradeEvent(fill);
	connection_->send(message);
}

void NetworkListener::onOrderUpdated(Order order) {
	std::string message = serialiseOrderUpdatedEvent(order);
	connection_->send(message);
}

std::string NetworkListener::serialiseOrderAcceptedEvent(const Order& order) const {
	json message = {
		{ "type", "order_accepted" },
		{ "data", {
			{ "id", order.id },
		} }
	};
	return message.dump();
}

std::string NetworkListener::serialiseOrderRejectedEvent(const Order& order, const std::string& reason) const {
	json message = {
		{ "type", "order_rejected" },
		{ "data", {
			{ "reason", reason },
		} }
	};
	return message.dump();
}

std::string NetworkListener::serialiseOrderUpdatedEvent(const Order& order) const {
	json message = {
		{ "type", "order_updated" },
		{ "data", {
			{ "id", order.id },
			{ "status", order.status },
			{ "quantity_filled", order.quantityFilled },
		} }
	};
	return message.dump();
}

std::string NetworkListener::serialiseTradeEvent(const Fill& fill) const {
	json message = {
		{ "type", "trade" },
		{ "data", {
			{ "taker_order_id", fill.takerOrderId },
			{ "maker_order_id", fill.makerOrderId },
			{ "quantity", fill.quantity },
			{ "price", fill.price },
			{ "is_maker_exhausted", fill.isMakerExhausted },
		} }
	};
	return message.dump();
}