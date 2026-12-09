/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   functions.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-07 21:58:10 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-07 21:58:10 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <random>
#include <iostream>

#include "Classes.hpp"


Base *generate(void) {
	int random_value = rand() % 3;
	switch (random_value)
	{
	case 0:
		std::cout << "generated: A" << std::endl;
		return new A();
	case 1:
		std::cout << "generated: B" << std::endl;
		return new B();
	case 2:
		std::cout << "generated: C" << std::endl;
		return new C();
	default:
		return nullptr;
	}
}

void identify(Base *p) {
	if (dynamic_cast<A*>(p)) {
		std::cout << "A" << std::endl;
	} else if (dynamic_cast<B*>(p)) {
		std::cout << "B" << std::endl;
	} else if (dynamic_cast<C*>(p)) {
		std::cout << "C" << std::endl;
	} else {
		std::cout << "Unknown" << std::endl;
	}
}

void identify(Base &p){
	try {
		(void)dynamic_cast<A&>(p);
		std::cout << "A" << std::endl;
		return;
	} catch(std::bad_cast &e) {}
	try {
		(void)dynamic_cast<B&>(p);
		std::cout << "B" << std::endl;
		return;
	} catch(std::bad_cast &e) {}
	try {
		(void)dynamic_cast<C&>(p);
		std::cout << "C" << std::endl;
		return;
	} catch(std::bad_cast &e) {}
	std::cout << "Unknown" << std::endl;
}
