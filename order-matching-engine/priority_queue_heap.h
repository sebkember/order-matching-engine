#pragma once
#include "heap.h"
#include <queue>

template <
	class T,
	class Comparator
>
class PriorityQueueHeap : public Heap<T> {
public:
	~PriorityQueueHeap() override = default;

	void push(const T& element) override {
		pq_.push(element);
	}

	void pop() override {
		pq_.pop();
	}

	const T& top() const override {
		return pq_.top();
	}

	bool empty() const override {
		return pq_.empty();
	}

	size_t size() const override {
		return pq_.size();
	}

private:
	std::priority_queue<T, std::vector<T>, Comparator> pq_;
};