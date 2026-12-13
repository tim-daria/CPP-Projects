/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-10 11:12:32 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-10 11:12:32 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <fstream>

#include "BitcoinExchange.hpp"

int	main(int argc, char **argv) {
	if(argc != 2) {
		std::cout << "Error: could not open file." << std::endl;
		return 1;
	}
	std::ifstream InputFile(argv[1]);
	if(!InputFile.is_open()) {
		std::cout << "Error: could not open file." << std::endl;
		return 1;
	}

	try {
		BitcoinExchange btc;
		btc.compute(InputFile);
	} catch(std::exception &e) {
		std::cerr << "Exception: '" << e.what() << "'" << std::endl;
		return 1;
	}
	return 0;
}
