#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <climits>

PmergeMe::PmergeMe() {}
PmergeMe::PmergeMe(const PmergeMe &o) : _vec(o._vec), _deq(o._deq) {}
PmergeMe &PmergeMe::operator=(const PmergeMe &o) {
	if (this != &o) { _vec = o._vec; _deq = o._deq; }
	return *this;
}
PmergeMe::~PmergeMe() {}

void PmergeMe::parseArgs(int argc, char **argv) {
	for (int i = 1; i < argc; ++i) {
		std::istringstream ss(argv[i]);
		long n;
		if (!(ss >> n) || !ss.eof())
			throw std::runtime_error("Error");
		if (n <= 0 || n > INT_MAX)
			throw std::runtime_error("Error");
		_vec.push_back(static_cast<int>(n));
		_deq.push_back(static_cast<int>(n));
	}
	if (_vec.empty())
		throw std::runtime_error("Error");
}

void PmergeMe::printBefore() const {
	std::cout << "Before:";
	for (size_t i = 0; i < _vec.size(); ++i)
		std::cout << " " << _vec[i];
	std::cout << std::endl;
}

void PmergeMe::printAfter() const {
	std::cout << "After:";
	for (size_t i = 0; i < _vec.size(); ++i)
		std::cout << " " << _vec[i];
	std::cout << std::endl;
}

// Jacobsthal numbers: 0, 1, 1, 3, 5, 11, 21, 43, ...
// Used to determine the insertion order for Ford-Johnson
std::vector<int> PmergeMe::jacobsthal(int n) {
	std::vector<int> j;
	j.push_back(0);
	j.push_back(1);
	while (true) {
		int next = j[j.size()-1] + 2 * j[j.size()-2];
		if (next > n) break;
		j.push_back(next);
	}
	return j;
}

// ---- Ford-Johnson for std::vector ----

void PmergeMe::fjSortVec(std::vector<int> &arr) {
	int n = static_cast<int>(arr.size());
	if (n <= 1) return;

	// Step 1: Pair up elements, sort each pair (larger goes to main chain)
	bool hasStraggler = (n % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = arr[n - 1];

	// Build pairs: (larger, smaller)
	std::vector<std::pair<int,int> > pairs;
	for (int i = 0; i + 1 < n - (hasStraggler ? 1 : 0); i += 2) {
		int a = arr[i], b = arr[i+1];
		if (a < b) std::swap(a, b);
		pairs.push_back(std::make_pair(a, b));
	}

	// Step 2: Recursively sort larger elements (main chain)
	std::vector<int> main_chain;
	for (size_t i = 0; i < pairs.size(); ++i)
		main_chain.push_back(pairs[i].first);
	fjSortVec(main_chain);

	// Re-order pairs according to sorted main chain
	// (match each main element back to its pair)
	std::vector<std::pair<int,int> > sorted_pairs;
	for (size_t i = 0; i < main_chain.size(); ++i) {
		for (size_t j = 0; j < pairs.size(); ++j) {
			if (pairs[j].first == main_chain[i]) {
				sorted_pairs.push_back(pairs[j]);
				pairs.erase(pairs.begin() + j);
				break;
			}
		}
	}

	// Step 3: Build pend (smaller elements) and insert using Jacobsthal order
	// main starts with sorted_pairs[0].second (pend[0]) prepended
	std::vector<int> pend;
	for (size_t i = 0; i < sorted_pairs.size(); ++i)
		pend.push_back(sorted_pairs[i].second);

	// Insert pend[0] at the beginning (it's smaller than main_chain[0])
	main_chain.insert(main_chain.begin(), pend[0]);

	// Insert remaining pend elements using Jacobsthal order
	int pend_size = static_cast<int>(pend.size());
	std::vector<int> jac = jacobsthal(pend_size);
	std::vector<bool> inserted(pend_size, false);
	inserted[0] = true;

	for (size_t ji = 2; ji < jac.size(); ++ji) {
		int idx = jac[ji] - 1; // 0-based
		if (idx < pend_size && !inserted[idx]) {
			// Insert pend[idx] into main_chain via binary search
			// upper bound: its paired main element (now in main_chain at position idx)
			std::vector<int>::iterator pos = std::lower_bound(
				main_chain.begin(), main_chain.end(), pend[idx]);
			main_chain.insert(pos, pend[idx]);
			inserted[idx] = true;
		}
		// Also insert all non-inserted between prev jacobsthal and current
		int prev = (ji > 0 ? jac[ji-1] : 0);
		for (int k = jac[ji] - 1; k >= prev; --k) {
			if (k < pend_size && !inserted[k]) {
				std::vector<int>::iterator pos = std::lower_bound(
					main_chain.begin(), main_chain.end(), pend[k]);
				main_chain.insert(pos, pend[k]);
				inserted[k] = true;
			}
		}
	}
	// Insert any remaining
	for (int i = 0; i < pend_size; ++i) {
		if (!inserted[i]) {
			std::vector<int>::iterator pos = std::lower_bound(
				main_chain.begin(), main_chain.end(), pend[i]);
			main_chain.insert(pos, pend[i]);
		}
	}

	// Step 4: Insert straggler if any
	if (hasStraggler) {
		std::vector<int>::iterator pos = std::lower_bound(
			main_chain.begin(), main_chain.end(), straggler);
		main_chain.insert(pos, straggler);
	}

	arr = main_chain;
}

// ---- Ford-Johnson for std::deque ----

void PmergeMe::fjSortDeq(std::deque<int> &arr) {
	int n = static_cast<int>(arr.size());
	if (n <= 1) return;

	bool hasStraggler = (n % 2 != 0);
	int straggler = 0;
	if (hasStraggler)
		straggler = arr[n - 1];

	std::deque<std::pair<int,int> > pairs;
	for (int i = 0; i + 1 < n - (hasStraggler ? 1 : 0); i += 2) {
		int a = arr[i], b = arr[i+1];
		if (a < b) std::swap(a, b);
		pairs.push_back(std::make_pair(a, b));
	}

	std::deque<int> main_chain;
	for (size_t i = 0; i < pairs.size(); ++i)
		main_chain.push_back(pairs[i].first);
	fjSortDeq(main_chain);

	std::deque<std::pair<int,int> > sorted_pairs;
	for (size_t i = 0; i < main_chain.size(); ++i) {
		for (size_t j = 0; j < pairs.size(); ++j) {
			if (pairs[j].first == main_chain[i]) {
				sorted_pairs.push_back(pairs[j]);
				pairs.erase(pairs.begin() + j);
				break;
			}
		}
	}

	std::deque<int> pend;
	for (size_t i = 0; i < sorted_pairs.size(); ++i)
		pend.push_back(sorted_pairs[i].second);

	main_chain.push_front(pend[0]);

	int pend_size = static_cast<int>(pend.size());
	std::vector<int> jac = jacobsthal(pend_size);
	std::vector<bool> inserted(pend_size, false);
	inserted[0] = true;

	for (size_t ji = 2; ji < jac.size(); ++ji) {
		int idx = jac[ji] - 1;
		if (idx < pend_size && !inserted[idx]) {
			std::deque<int>::iterator pos = std::lower_bound(
				main_chain.begin(), main_chain.end(), pend[idx]);
			main_chain.insert(pos, pend[idx]);
			inserted[idx] = true;
		}
		int prev = (ji > 0 ? jac[ji-1] : 0);
		for (int k = jac[ji] - 1; k >= prev; --k) {
			if (k < pend_size && !inserted[k]) {
				std::deque<int>::iterator pos = std::lower_bound(
					main_chain.begin(), main_chain.end(), pend[k]);
				main_chain.insert(pos, pend[k]);
				inserted[k] = true;
			}
		}
	}
	for (int i = 0; i < pend_size; ++i) {
		if (!inserted[i]) {
			std::deque<int>::iterator pos = std::lower_bound(
				main_chain.begin(), main_chain.end(), pend[i]);
			main_chain.insert(pos, pend[i]);
		}
	}

	if (hasStraggler) {
		std::deque<int>::iterator pos = std::lower_bound(
			main_chain.begin(), main_chain.end(), straggler);
		main_chain.insert(pos, straggler);
	}

	arr = main_chain;
}

void PmergeMe::sort() {
	fjSortVec(_vec);
	fjSortDeq(_deq);
}
