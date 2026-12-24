#pragma once
#include "engine/price.h"
#include "tcp_connection.h"
#include "engine/order.h"
#include "engine/matching_engine.h"
#include "invalid_json_exception.h"
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

using json = nlohmann::json;

class NetworkReceiver {
public:
	NetworkReceiver(MatchingEngine* engine, TcpConnection* connection);
	// Blocks until data has been received
	void run();
private:
	MatchingEngine* engine_;
	TcpConnection* connection_;

	Order deserialiseOrder(const json& data) const;

	OrderType orderTypeFromString(const std::string& string) const;

	OrderSide orderSideFromString(const std::string& string) const;

	void validate(const json& data) const;
};