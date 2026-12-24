#include <iostream>
#include <random>
#include "spdlog/spdlog.h"
#include "engine/order_book.h"
#include "engine/matching_engine.h"
#include "logging/logging_listener.h"
#include "network/network_listener.h"
#include "network/tcp_connection.h"
#include "network/network_receiver.h"

const int NUMBER_OF_ORDERS = 3;
const double MIN_PRICE = 100.0;
const double MAX_PRICE = 101.0;
const uint64_t MIN_QUANTITY = 1;
const uint64_t MAX_QUANTITY = 200;

void testOrderBook() {
	OrderBook orderBook = OrderBook::createDefault();

	Order o1 = { 0, 0, 50, 60000, 0, OrderType::LIMIT, OrderSide::SELL, OrderStatus::OPEN };
	Order o2 = { 1, 0, 25, 50000, 0, OrderType::LIMIT, OrderSide::BUY, OrderStatus::OPEN };
	Order o3 = { 2, 0, 25, 50000, 0, OrderType::MARKET, OrderSide::BUY, OrderStatus::OPEN };
	Order o4 = { 3, 0, 25, 50000, 0, OrderType::MARKET, OrderSide::BUY, OrderStatus::OPEN };

	Fills f1 = orderBook.submit(o1);
	Fills f2 = orderBook.submit(o2);
	Fills f3 = orderBook.submit(o3);
	Fills f4 = orderBook.submit(o4);
}

void testMatchingEngineWithLargeNumberOfOrders() {
	std::random_device rd;

	std::uniform_real_distribution<double> pDist(MIN_PRICE, MAX_PRICE);
	std::default_random_engine re(rd());

	std::mt19937 gen(rd());
	std::uniform_int_distribution<uint64_t> qDist(MIN_QUANTITY, MAX_QUANTITY);


	MatchingEngine engine = MatchingEngine();
	std::unique_ptr<Listener> testListener = std::make_unique<LoggingListener>();
	engine.addListener(testListener.get());	

	/*
	for (uint64_t i = 0; i < NUMBER_OF_ORDERS; i++) {
		engine.process({ i + NUMBER_OF_ORDERS, i, qDist(gen), pDist(re), 0, OrderType::LIMIT, OrderSide::BUY, OrderStatus::OPEN });
		engine.process({ i, i, qDist(gen), pDist(re), 0, OrderType::LIMIT, OrderSide::SELL, OrderStatus::OPEN});
	}*/
}

void testNetwork() {
	asio::io_context io_context;
	spdlog::log(spdlog::level::info, "Setting up TCP connection...");
	TcpConnection connection(io_context);
	spdlog::log(spdlog::level::info, "TCP connection established.");
	MatchingEngine engine = MatchingEngine();
	NetworkReceiver receiver = NetworkReceiver(&engine, &connection);
	NetworkListener networkListener = NetworkListener(&connection);
	LoggingListener loggingListener = LoggingListener();
	engine.addListener(&networkListener);
	engine.addListener(&loggingListener);
	spdlog::log(spdlog::level::info, "Starting network receiver...");
	receiver.run();

}

int main() {
	// testMatchingEngineWithLargeNumberOfOrders();
	// auto start = std::chrono::system_clock::now().time_since_epoch();
	// spdlog::shutdown();
	testNetwork();
	return 0;
}