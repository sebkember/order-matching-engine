#pragma once
#include "common/listener.h"
#include "network/tcp_connection.h"

class NetworkListener : public Listener {
public:
	~NetworkListener() = default;

	void onOrderAccepted(Order order);

	void onOrderRejected(Order order, std::string reason);

	void onTrade(Fill fill);

	void onOrderUpdated(Order order);
private:
	TcpConnection* connection;
};