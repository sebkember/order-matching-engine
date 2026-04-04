#pragma once
#include "order.h"

// Note that the Comparator returns true if a comes before b in the ordering
// But std::priority queue outputs the 'last' items in this ordering
struct AskComparator {
	bool operator() (const Order& a, const Order& b) const {
		if (a.price != b.price) {
			return a.price > b.price;
		}

		// First ask has priority if the price is the same
		return a.timestamp > b.timestamp;
	}
};

struct BidComparator {
	bool operator() (const Order& a, const Order& b) const {
		if (a.price != b.price) {
			return a.price < b.price;
		}

		// First bid has priority if the price is the same
		return a.timestamp > b.timestamp;
	}
};