#pragma once
#include <stdexcept>

class InvalidJsonException : public std::runtime_error {
	using std::runtime_error::runtime_error;
};