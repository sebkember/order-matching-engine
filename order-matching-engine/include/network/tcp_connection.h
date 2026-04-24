#pragma once
#include <iostream>
#include <asio.hpp>
#include <spdlog/spdlog.h>

class TcpConnection {
public:
	// Blocks until client connects
	TcpConnection(asio::io_context& io_context);

	void send(const std::string& message);

	// Blocks until data arrives
	std::string receive();
private:
	static const asio::ip::port_type PORT = 12345;

	asio::ip::tcp::socket socket_;
	asio::ip::tcp::acceptor acceptor_;
};