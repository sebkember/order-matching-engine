#pragma once
#include "tcp_connection.h"
#include "engine/order.h"
#include "engine/matching_engine.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class NetworkReceiver {
public:
	NetworkReceiver(MatchingEngine* engine, TcpConnection* connection);
	// Blocks until data has been received
	void run();
private:
	MatchingEngine* engine_;
	TcpConnection* connection_;

	Order serialiseOrder(const json& data);

	OrderType orderTypeFromString(const std::string& string);

	OrderSide orderSideFromString(const std::string& string);
};