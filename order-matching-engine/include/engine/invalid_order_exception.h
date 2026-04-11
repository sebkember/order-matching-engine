#pragma once
#include <stdexcept>

class InvalidOrderException : public std::runtime_error {
	using std::runtime_error::runtime_error;
};