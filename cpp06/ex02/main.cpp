/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-07 22:19:16 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-07 22:19:16 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <iostream>
#include <cstdlib>
#include <ctime>

#include "Classes.hpp"
#include "functions.hpp"

int main(void)
{
	srand(time(NULL));
	Base *ptr = generate();
	Base &ref = *ptr;
	std::cout << "by pointer: ";
	identify(ptr);
	std::cout << "by reference: ";
	identify(ref);
	delete ptr;
	return 0;
}
