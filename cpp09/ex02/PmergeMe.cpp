/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:52:01 by dtimofee          #+#    #+#             */
/*   Updated: 2026/12/16 13:09:59 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sstream>
#include <iostream>
#include <climits>
#include <stdexcept>
#include <algorithm>
#include <sys/time.h>
#include <cerrno>
#include "PmergeMe.hpp"

typedef std::pair<int, int> Pair;
typedef std::vector<Pair> PairVec;
typedef std::deque<Pair> PairDeq;

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _input(other._input) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
	if(this != &other) {
		_input = other._input;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

const std::vector<int> &PmergeMe::getInput() const {
	return _input;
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

static void makePairs(const std::vector<int> &v, PairVec &pairs, std::vector<int> &winners) {
	for (size_t i = 0; i + 1 < v.size(); i += 2)
    {
        pairs.push_back(std::make_pair(std::max(v[i], v[i + 1]),
                                       std::min(v[i], v[i + 1])));
        winners.push_back(pairs.back().first);
    }
}

static PairVec orderPairs(PairVec &pairs, const std::vector<int> &winners) {
	PairVec sorted;

	for (size_t i = 0; i < winners.size(); ++i)
    {
        size_t j = 0;
        while (pairs[j].first != winners[i])
            ++j;
        sorted.push_back(pairs[j]);
        pairs.erase(pairs.begin() + j);
    }
	return sorted;
}

static void sortVector(std::vector<int> &v)
{
    if (v.size() < 2)
        return;

    PairVec pairs;
    std::vector<int> winners;
	makePairs(v, pairs, winners);
    sortVector(winners);

    PairVec sorted = orderPairs(pairs, winners);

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

static void makePairs(const std::deque<int> &v, PairDeq &pairs, std::deque<int> &winners) {
	for (size_t i = 0; i + 1 < v.size(); i += 2)
    {
        pairs.push_back(std::make_pair(std::max(v[i], v[i + 1]),
                                       std::min(v[i], v[i + 1])));
        winners.push_back(pairs.back().first);
    }
}

static PairDeq orderPairs(PairDeq &pairs, const std::deque<int> &winners) {
	PairDeq sorted;

	for (size_t i = 0; i < winners.size(); ++i)
    {
        size_t j = 0;
        while (pairs[j].first != winners[i])
            ++j;
        sorted.push_back(pairs[j]);
        pairs.erase(pairs.begin() + j);
    }
	return sorted;
}

static void sortDeque(std::deque<int> &d)
{
	if (d.size() < 2)
		return;

    PairDeq pairs;
    std::deque<int> winners;
    makePairs(d, pairs, winners);
    sortDeque(winners);

	PairDeq sorted = orderPairs(pairs, winners);

    std::deque<int> chain(1, sorted[0].second);
    chain.insert(chain.end(), winners.begin(), winners.end());

    size_t count = sorted.size();
    size_t total = count + d.size() % 2;
    size_t prev = 1, curr = 3;
    while (prev < total)
    {
        for (size_t i = std::min(curr, total); i > prev; --i)
        {
            int item = d.back();
            std::deque<int>::iterator end = chain.end();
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
    d.swap(chain);
}

void PmergeMe::sort() {
	double v0 = nowUs();
	std::vector<int> _vector(_input.begin(), _input.end());
	sortVector(_vector);
	double tVec = nowUs() - v0;

	double d0 = nowUs();
	std::deque<int> _deque(_input.begin(), _input.end());
	sortDeque(_deque);
	double tDeq = nowUs() - d0;

	if (!std::equal(_vector.begin(), _vector.end(), _deque.begin())) {
		std::cerr << "vector and deque differ" << std::endl;
	}
	printSequence("After: ", _vector);
	std::cout << "Time to process a range of " << _vector.size() << " elements with std::vector: " << tVec << " us" << std::endl;
	std::cout << "Time to process a range of " << _deque.size() << " elements with std::deque: " << tDeq << " us" << std::endl;
}
