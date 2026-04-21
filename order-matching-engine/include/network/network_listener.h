#pragma once
#include "common/listener.h"
#include "network/tcp_connection.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class NetworkListener : public Listener {
public:
	NetworkListener(TcpConnection* connection);

	~NetworkListener() = default;

	void onOrderAccepted(Order order);

	void onOrderRejected(Order order, std::string reason);

	void onTrade(Fill fill);

	void onOrderUpdated(Order order);
private:
	TcpConnection* connection_;

	std::string serialiseOrderAcceptedEvent(const Order& order) const;

	std::string serialiseOrderRejectedEvent(const Order& order, const std::string& reason) const;

	std::string serialiseOrderUpdatedEvent(const Order& order) const;

	std::string serialiseTradeEvent(const Fill& fill) const;
};