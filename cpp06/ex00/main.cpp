/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-08 09:27:54 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-08 09:27:54 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <iostream>

int	main(int argc, char** argv) {
	if (argc != 2) {
		std::cout << "Bad program usage - please enter an argument" << std::endl;
	}
	else {
		ScalarConverter::convert(argv[1]);
	}
	return 0;
}
