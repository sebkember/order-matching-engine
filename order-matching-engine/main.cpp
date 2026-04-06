#include <iostream>
#include "order_book.h"

int main() {
	OrderBook orderBook = OrderBook::createDefault();
	
	Fills f1 = orderBook.submit(Order{ 0, 0, 50, 5.0, 0, OrderType::MARKET, OrderSide::SELL, OrderStatus::OPEN });
	Fills f2 = orderBook.submit(Order{ 1, 0, 50, 5.0, 0, OrderType::MARKET, OrderSide::SELL, OrderStatus::OPEN });
	Fills f3 = orderBook.submit(Order{ 2, 0, 100, 5.0, 0, OrderType::MARKET, OrderSide::BUY, OrderStatus::OPEN });

	for (const Fill& fill : f1) {
		std::cout << fill.orderId << " " << fill.quantity << "\n";
	}

	for (const Fill& fill : f2) {
		std::cout << fill.orderId << " " << fill.quantity << "\n";
	}

	for (const Fill& fill : f3) {
		std::cout << fill.orderId << " " << fill.quantity << "\n";
	}

	return 0;
}