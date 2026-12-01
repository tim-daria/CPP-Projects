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
#include <list>
#include "MutantStack.hpp"

int main( void ) {
	std::cout << "Test 1: example from the assignment" << std::endl;
	MutantStack<int> mstack;
	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
	std::cout << *it << std::endl;
	// *it = 0;
	++it;
	}
	std::stack<int> s(mstack);

	std::cout << "Test 2: test with const_iterator" << std::endl;
	MutantStack<int> const_mstack;
	const_mstack.push(5);
	const_mstack.push(17);
	std::cout << const_mstack.top() << std::endl;
	const_mstack.pop();
	std::cout << const_mstack.size() << std::endl;
	const_mstack.push(3);
	const_mstack.push(5);
	const_mstack.push(737);
	const_mstack.push(0);
	MutantStack<int>::const_iterator c_it = const_mstack.begin();
	MutantStack<int>::const_iterator c_ite = const_mstack.end();
	++c_it;
	--c_it;
	while (c_it != c_ite)
	{
	std::cout << *c_it << std::endl;
	// *c_it = 0;
	++c_it;
	}
	MutantStack<int> s_copy;
	s_copy.push(5);
	s_copy.push(17);
	std::cout << s_copy.size() << std::endl;
	s_copy = mstack;
	std::cout << s_copy.size() << std::endl;

	std::cout << "Test 3: test with std::list" << std::endl;
	MutantStack<int, std::list<int> > m_list;
	m_list.push(5);
	m_list.push(17);
	std::cout << m_list.top() << std::endl;
	m_list.pop();
	std::cout << m_list.size() << std::endl;
	m_list.push(3);
	m_list.push(5);
	m_list.push(737);
	m_list.push(0);
	MutantStack<int, std::list<int> >::iterator l_it = m_list.begin();
	MutantStack<int, std::list<int> >::iterator l_ite = m_list.end();
	++l_it;
	--l_it;
	while (l_it != l_ite)
	{
	std::cout << *l_it << std::endl;
	++l_it;
	}
	return 0;
}
