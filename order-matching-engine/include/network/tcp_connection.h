#pragma once
#include <iostream>

class TcpConnection {
public:
	void send(const std::string& message);

	std::string receive();
private:

};