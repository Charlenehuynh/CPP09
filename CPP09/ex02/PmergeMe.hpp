#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <string>
#include <stdexcept>

class PmergeMe {
public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	void parseArgs(int argc, char **argv);
	void sort();
	void printBefore() const;
	void printAfter() const;

private:
	std::vector<int> _vec;
	std::deque<int>  _deq;

	// Ford-Johnson for vector
	void fjSortVec(std::vector<int> &arr);
	// Ford-Johnson for deque
	void fjSortDeq(std::deque<int> &arr);

	// Jacobsthal sequence helper
	static std::vector<int> jacobsthal(int n);
};

#endif
