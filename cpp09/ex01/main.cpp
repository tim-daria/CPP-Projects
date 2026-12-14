/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-13 15:30:07 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-13 15:30:07 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <sstream>
#include "RPN.hpp"

int main(int argc, char **argv) {
	if(argc != 2) {
		std::cout << "Error: wrong number of arguments" << std::endl;
		return 1;
	}
	try {
		RPN rpn;

		std::istringstream input(argv[1]);
		std::cout << rpn.compute(input) << std::endl;
	} catch(std::exception &e) {
		std::cout << e.what() << std::endl;
		return 1;
	}
	return 0;
}
