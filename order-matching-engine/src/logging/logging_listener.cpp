#include "logging/logging_listener.h"

LoggingListener::LoggingListener() {
	spdlog::init_thread_pool(QUEUE_SIZE, NUMBER_OF_THREADS);

	auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
	auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/async_log.txt", true);

	consoleSink->set_level(spdlog::level::debug);
	fileSink->set_level(spdlog::level::debug);

	std::vector<spdlog::sink_ptr> sinks = { consoleSink, fileSink };

	logger = std::make_shared<spdlog::async_logger>(
		"async_logger",
		sinks.begin(),
		sinks.end(),
		spdlog::thread_pool(),
		spdlog::async_overflow_policy::overrun_oldest
	);

	logger->set_level(spdlog::level::debug);
}

void LoggingListener::onOrderAccepted(Order order) {
	logger->debug("ORDER ACCEPTED\n{}", order);
}

void LoggingListener::onOrderRejected(Order order, std::string reason) {
	logger->debug("ORDER REJECTED\nReason: {}\n{}", reason, order);
}

void LoggingListener::onTrade(Fill fill) {
	logger->debug("TRADE EXECUTED\n{}", fill);
}

void LoggingListener::onOrderUpdated(Order order) {
	logger->debug("ORDER UPDATED\n{}", order);
}