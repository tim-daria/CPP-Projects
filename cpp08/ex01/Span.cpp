/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-11-30 20:37:00 by dtimofee          #+#    #+#             */
/*   Updated: 2026-11-30 20:37:00 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Span.hpp"

#include <iostream>
#include <algorithm>
#include <climits>
#include <iterator>

Span::Span() : _max_length(0) {}

Span::Span(unsigned int max_length) : _max_length(max_length) {}

Span::Span(const Span &other) : _max_length(other._max_length), _numbers(other._numbers) {}

Span& Span::operator=(const Span &other) {
	if (this != &other) {
		_max_length = other._max_length;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span() {}

void Span::addNumber(int number) {
	if (_numbers.size() == _max_length) {
		throw SpanIsFullException();
	}
	_numbers.push_back(number);
}

void Span::addNumbers(std::vector<int>::const_iterator first,
                      std::vector<int>::const_iterator last) {
	if (_numbers.size() + std::distance(first, last) > _max_length) {
		throw SpanIsFullException();
	}
	_numbers.insert(_numbers.end(), first, last);
}

int Span::shortestSpan() const {
	if (_numbers.size() < 2) {
		throw SpanTooShortException();
	}
	std::vector<int> sorted(_numbers);
	std::sort(sorted.begin(), sorted.end());
	int shortest_span = INT_MAX;
	int previous = *sorted.begin();
	for (std::vector<int>::const_iterator it = sorted.begin() + 1; it != sorted.end(); ++it) {
		if (*it - previous < shortest_span) {
			shortest_span = *it - previous;
		}
		previous = *it;
	}
	return shortest_span;
}

int Span::longestSpan() const {
	if (_numbers.size() < 2) {
		throw SpanTooShortException();
	}
	int min_val = *_numbers.begin();
	int max_val = *_numbers.begin();
	for (std::vector<int>::const_iterator it = _numbers.begin(); it != _numbers.end(); ++it) {
		if (*it < min_val) {
			min_val = *it;
		}
		if (*it > max_val) {
			max_val = *it;
		}
	}

	return max_val - min_val;
}

const char *SpanIsFullException::what() const throw() {
    return "This number can't be added: not enough space";
}

const char *SpanTooShortException::what() const throw() {
    return "It's not possible to count shortest/longest distance, span is too short";
}
