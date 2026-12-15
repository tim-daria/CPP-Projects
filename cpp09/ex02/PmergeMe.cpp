/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-14 15:52:01 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-14 15:52:01 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sstream>
#include <iostream>
#include <limits>
#include <exception>
#include <sys/time.h>
#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _input(other._input) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
	if(this != &other) {
		_input = other._input;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

static bool isDigits(const std::string &s) {
	if (s.empty()) {
		return false;
	}
	for (size_t i = 0; i < s.size(); ++i) {
		if (!isdigit(static_cast<unsigned char>(s[i]))) {
			return false;
		}
	}
	return true;
}

const std::vector<int> &PmergeMe::getInput() const {
	return _input;
}

void PmergeMe::initialize(int argc, char **argv) {
	for(int i = 1; i < argc; i++) {
		if (!isDigits(argv[i])) {
			throw std::runtime_error("Error");
		}
		errno = 0;
		long num = std::strtol(argv[i], NULL, 10);
		if(errno == ERANGE || num <= 0 || num > INT_MAX) {
			throw std::runtime_error("Error");
		}
		_input.push_back(static_cast<int>(num));
	}
	if (_input.empty()) {
		throw std::runtime_error("Error");
	}
	printSequence("Before: ", _input);
}

static void sortVec(std::vector<int> &v)
{
    if (v.size() < 2)
        return;

    std::vector<std::pair<int, int> > pairs;
    std::vector<int> winners;
    for (size_t i = 0; i + 1 < v.size(); i += 2)
    {
        pairs.push_back(std::make_pair(std::max(v[i], v[i + 1]),
                                       std::min(v[i], v[i + 1])));
        winners.push_back(pairs.back().first);
    }
    sortVec(winners);

    std::vector<std::pair<int, int> > sorted;
    for (size_t i = 0; i < winners.size(); ++i)
    {
        size_t j = 0;
        while (pairs[j].first != winners[i])
            ++j;
        sorted.push_back(pairs[j]);
        pairs.erase(pairs.begin() + j);
    }

    std::vector<int> chain(1, sorted[0].second);
    chain.insert(chain.end(), winners.begin(), winners.end());

    size_t count = sorted.size();
    size_t total = count + v.size() % 2;
    size_t prev = 1, curr = 3;
    while (prev < total)
    {
        for (size_t i = std::min(curr, total); i > prev; --i)
        {
            int item = v.back();
            std::vector<int>::iterator end = chain.end();
            if (i <= count)
            {
                item = sorted[i - 1].second;
                end = std::find(chain.begin(), chain.end(), sorted[i - 1].first);
            }
            chain.insert(std::lower_bound(chain.begin(), end, item), item);
        }
        size_t next = curr + 2 * prev;
        prev = curr;
        curr = next;
    }
    v.swap(chain);
}

void PmergeMe::printSequence(std::string msg, const std::vector<int> &vector) {
	std::cout << msg;
	for(std::vector<int>::const_iterator it = vector.begin(); it != vector.end(); it++) {
		std::cout << *it << " ";
	}
	std::cout << std::endl;
}

static double nowUs()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return tv.tv_sec * 1000000.0 + tv.tv_usec;
}

void PmergeMe::sort() {
	double t0 = nowUs();
	std::vector<int> _vector(_input.begin(), _input.end());
	sortVec(_vector);
	double tVec = nowUs() - t0;
	printSequence("After: ", _vector);
	std::cout << "Time to process a range of " << _vector.size() << " elements with std::vector: " << tVec << " us" << std::endl;
}
