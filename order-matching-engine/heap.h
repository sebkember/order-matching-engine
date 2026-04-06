#pragma once

template <class T> 
class Heap {
public:
	virtual ~Heap() = default;

	virtual void push(const T& element) = 0;

	virtual void pop() = 0;

	virtual const T& top() const = 0;

	virtual bool empty() const = 0;

	virtual size_t size() const = 0;
};
