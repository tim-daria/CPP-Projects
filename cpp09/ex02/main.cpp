/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-14 15:52:07 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-14 15:52:07 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <sstream>
#include "PmergeMe.hpp"

int	main(int argc, char **argv) {
	if(argc < 2) {
		std::cerr << "Error" << std::endl;
		return 1;
	}
	try {
		PmergeMe P;

		std::istringstream input(argv[1]);
		P.initialize(input);
		P.printSequence("Before: ", P.getInput());
		P.sort();
	} catch(std::exception &e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
	return 0;
}
