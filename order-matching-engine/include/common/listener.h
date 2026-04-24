#pragma once
#include <iostream>
#include "../engine/order.h"
#include "../engine/fill.h"

class Listener {
public:
	virtual ~Listener() = default;

	virtual void onOrderAccepted(Order order) = 0;

	virtual void onOrderRejected(Order order, std::string reason) = 0;

	virtual void onTrade(Fill fill) = 0;

	virtual void onOrderUpdated(Order order) = 0;
};