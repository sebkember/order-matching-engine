#include "network/network_receiver.h"

NetworkReceiver::NetworkReceiver(MatchingEngine* engine, TcpConnection* connection) :
	engine_(engine), connection_(connection) { }

void NetworkReceiver::run() {
	while (true) {
		// TODO: Try-catch here
		// This blocks the thread until the message has been received
		std::string rawData = connection_->receive();

		json data = json::parse(rawData);

		validate(data);

		if (data["type"].get<std::string>() == "order") {
			Order order = deserialiseOrder(data);
			engine_->process(order);
		}
		else {
			throw;
		}
	}
}

Order NetworkReceiver::deserialiseOrder(const json& data) const {
	time_t timeSinceEpoch = std::time(0);
	try {
		return Order{
			0, // Placeholder - id is generated inside matching engine
			timeSinceEpoch,
			data["data"]["quantity"].get<uint64_t>(),
			data["data"]["price"].get<Price>(),
			0,
			orderTypeFromString(data["data"]["type"].get<std::string>()),
			orderSideFromString(data["data"]["side"].get<std::string>()),
			OrderStatus::OPEN,
		};
	} catch (const json::parse_error& e) {
		spdlog::log(spdlog::level::err, "Failed to parse JSON: {}", e.what());
		throw;
	}
}

OrderType NetworkReceiver::orderTypeFromString(const std::string& string) const {
	if (string == "limit") {
		return OrderType::LIMIT;
	}
	else if (string == "market") {
		return OrderType::MARKET;
	}
	else {
		throw;
	}
}

OrderSide NetworkReceiver::orderSideFromString(const std::string& string) const {
	if (string == "buy") {
		return OrderSide::BUY;
	}
	else if (string == "sell") {
		return OrderSide::SELL;
	}
	else {
		throw;
	}
}

void NetworkReceiver::validate(const json& data) const {
	if (!data.contains("type") || !data.contains("data")) {
		throw InvalidJsonException("Invalid JSON format");
	}
	if (data["type"].get<std::string>() != "order") {
		throw InvalidJsonException("Invalid JSON format");
	}
	json orderData = data["data"];
	if (!orderData.contains("quantity") || !orderData.contains("price") || !orderData.contains("type") || !orderData.contains("side")) {
		throw InvalidJsonException("Invalid JSON format");
	}

	if (!orderData["price"].is_number_integer()) {
		throw InvalidJsonException("Price must be in integer units");
	}

	if (!orderData["quantity"].is_number_integer() || !orderData["quantity"].is_number_unsigned()) {
		throw InvalidJsonException("Quantity must be a non-negative integer");
	}
}

