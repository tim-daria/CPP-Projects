/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-03-24 10:28:39 by dtimofee          #+#    #+#             */
/*   Updated: 2026-03-24 10:28:39 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <list>
#include "Span.hpp"

int main( void ) {
	std::srand(std::time(0));

	// 1. Example from the assignment: expected 2 and 14
	std::cout << "Test 1: example from the assignment" << std::endl;
	{
		Span sp(5);
		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	// 2. Adding to a full Span -> SpanIsFullException
	std::cout << "Test 2: adding to a full Span" << std::endl;
	{
		Span sp(2);
		sp.addNumber(1);
		sp.addNumber(2);
		try {
			sp.addNumber(3);
		} catch (SpanIsFullException const& e) {
			std::cout << e.what() << std::endl;
		}
	}

	// 3. Empty Span -> SpanTooShortException
	std::cout << "Test 3: empty Span" << std::endl;
	{
		Span sp(5);
		try {
			sp.shortestSpan();
		} catch (SpanTooShortException const& e) {
			std::cout << e.what() << std::endl;
		}
		try {
			sp.longestSpan();
		} catch (SpanTooShortException const& e) {
			std::cout << e.what() << std::endl;
		}
	}

	// 4. Duplicates: expected 0 and 2
	std::cout << "Test 4: duplicates" << std::endl;
	{
		Span sp(5);
		sp.addNumber(5);
		sp.addNumber(5);
		sp.addNumber(7);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	// 5. 10 000 random numbers filled via addNumbers
	std::cout << "Test 5: 10000 numbers via addNumbers" << std::endl;
	{
		std::vector<int> nums;
		for (int i = 0; i < 10000; i++)
			nums.push_back(std::rand() % 100000);
		Span sp(10000);
		sp.addNumbers(nums.begin(), nums.end());
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	// 6. addNumbers that do not fit -> SpanIsFullException
	std::cout << "Test 6: addNumbers that do not fit" << std::endl;
	{
		Span sp(3);
		sp.addNumber(1);
		std::vector<int> nums;
		nums.push_back(2);
		nums.push_back(3);
		nums.push_back(4);
		try {
			sp.addNumbers(nums.begin(), nums.end());
		} catch (SpanIsFullException const& e) {
			std::cout << e.what() << std::endl;
		}
	}

	// 7. Negative numbers: expected 8 and 107
	std::cout << "Test 7: negative numbers" << std::endl;
	{
		Span sp(4);
		sp.addNumber(-100);
		sp.addNumber(-50);
		sp.addNumber(-1);
		sp.addNumber(7);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	// 8. addNumbers: works with list
	std::cout << "Test 8: works with list" << std::endl;
	{
		Span sp(10);
		sp.addNumber(1);
		std::list<int> nums;
		nums.push_back(2);
		nums.push_back(3);
		nums.push_back(4);
		try {
			sp.addNumbers(nums.begin(), nums.end());
			std::cout << sp.shortestSpan() << std::endl;
			std::cout << sp.longestSpan() << std::endl;
		} catch (SpanIsFullException const& e) {
			std::cout << e.what() << std::endl;
		}
	}

	return 0;
}
