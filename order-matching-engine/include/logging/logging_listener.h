#pragma once
#include "common/listener.h"
#include "spdlog/async.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"

class LoggingListener : public Listener {
public:
	static const int QUEUE_SIZE = 8192;
	static const int NUMBER_OF_THREADS = 1;

	LoggingListener();

	~LoggingListener() override = default;

	void onOrderAccepted(Order order) override;

	void onOrderRejected(Order order, std::string reason) override;

	void onTrade(Fill fill) override;

	void onOrderUpdated(Order order) override;
private:

	std::shared_ptr<spdlog::logger> logger;
};