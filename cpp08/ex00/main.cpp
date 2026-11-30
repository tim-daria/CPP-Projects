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

#include <vector>
#include <list>
#include <set>
#include <deque>
#include "easyfind.hpp"

// helper: prints the found value,
// or catches and prints the exception message
template <typename C>
void check(C &c, int value) {
	try {
		typename C::iterator it = easyfind(c, value);
		std::cout << "Found: " << *it << " at position "
		     << std::distance(c.begin(), it) << std::endl;
	} catch (ValueNotFound const& e) {
		std::cout << value << ": " << e.what() << std::endl;
	}
}

int main( void ) {
	// 1. vector:
	std::vector<int> v;
	v.push_back(0);
	v.push_back(12);
	v.push_back(34);
	v.push_back(-56);
	check(v, 12);   // found
	check(v, 42);   // not found -> exception

	// 2. empty vector: nothing can be found
	std::vector<int> v0;
	check(v0, 12);  // not found -> exception

	// 3. list with duplicates: must find the FIRST occurrence
	std::list<int> l;
	l.push_back(1);
	l.push_back(2);
	l.push_back(3);
	l.push_back(2);
	l.push_back(5);
	check(l, 2);    // two 2s -> the first one is found
	check(l, 42);   // not found -> exception

	// 4. set:
	std::set<int> s;
	s.insert(1);
	s.insert(3);
	s.insert(11);
	s.insert(34);
	s.insert(4567);
	s.insert(56);
	check(s, 56);   // found
	check(s, 42);   // not found -> exception

	return 0;
}
