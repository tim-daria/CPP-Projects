/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-11-30 20:25:35 by dtimofee          #+#    #+#             */
/*   Updated: 2026-11-30 20:25:35 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <vector>
#include <exception>

class Span
{
	private:
	unsigned int _max_length;
	std::vector<int> _numbers;

	public:
	Span();
	Span(unsigned int max_length);
	Span(const Span &other);
	Span &operator=(const Span &other);
	~Span();

	void addNumber(int number);
	template <typename It>
	void addNumbers(It first, It last) {
		for (It it = first; it != last; ++it)
			addNumber(*it);
	}
	int shortestSpan() const;
	int longestSpan() const;
};

class SpanIsFullException: public std::exception {
	public:
	const char *what() const throw();
};

class SpanTooShortException: public std::exception {
	public:
	const char *what() const throw();
};
