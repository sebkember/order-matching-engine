#include "network/tcp_connection.h"

TcpConnection::TcpConnection(asio::io_context& io_context) : 
	socket_(io_context),
	acceptor_(io_context, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), PORT))
{
	// Blocks until client connects
	acceptor_.accept(socket_);
};

void TcpConnection::send(const std::string& message) {
	try {
		asio::write(socket_, asio::buffer(message + "\n"));
	}
	catch (const std::runtime_error& e) {
		spdlog::log(spdlog::level::err, "Failed to send message: {}", e.what());
		throw;
	}
}

std::string TcpConnection::receive() {
	try {
		// TODO: Put as instance variable
		asio::streambuf buffer;
		asio::read_until(socket_, buffer, "\n");
		std::istream stream(&buffer);
		std::string message;
		std::getline(stream, message);
		return message;
	}
	catch (const std::runtime_error& e) {
		spdlog::log(spdlog::level::err, "Failed to receive message: {}", e.what());
		throw;
	}
}
