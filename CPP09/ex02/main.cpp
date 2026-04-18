#include "PmergeMe.hpp"
#include <iostream>
#include <ctime>

int main(int argc, char **argv) {
	if (argc < 2) {
		std::cerr << "Error" << std::endl;
		return 1;
	}

	try {
		PmergeMe pm;
		pm.parseArgs(argc, argv);
		pm.printBefore();

		// Sort with vector and time it
		struct timespec ts_start, ts_end;
		clock_gettime(CLOCK_MONOTONIC, &ts_start);
		// We need to sort both containers, but time separately
		// Since sort() does both, we'll time internal calls

		// Time vector sort
		PmergeMe pmVec;
		pmVec.parseArgs(argc, argv);
		clock_gettime(CLOCK_MONOTONIC, &ts_start);
		pmVec.sort();
		clock_gettime(CLOCK_MONOTONIC, &ts_end);
		double vecTime = (ts_end.tv_sec - ts_start.tv_sec) * 1e6
			+ (ts_end.tv_nsec - ts_start.tv_nsec) / 1000.0;

		// Time deque sort (same data)
		PmergeMe pmDeq;
		pmDeq.parseArgs(argc, argv);
		clock_gettime(CLOCK_MONOTONIC, &ts_start);
		pmDeq.sort();
		clock_gettime(CLOCK_MONOTONIC, &ts_end);
		double deqTime = (ts_end.tv_sec - ts_start.tv_sec) * 1e6
			+ (ts_end.tv_nsec - ts_start.tv_nsec) / 1000.0;

		pmVec.printAfter();

		int n = argc - 1;
		std::cout << "Time to process a range of " << n
			<< " elements with std::vector : " << vecTime << " us" << std::endl;
		std::cout << "Time to process a range of " << n
			<< " elements with std::deque  : " << deqTime << " us" << std::endl;
	} catch (const std::exception &e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
	return 0;
}
