/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*    BitcoinExchange.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-10 11:12:24 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-10 11:12:24 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fstream>
#include <iostream>
#include <exception>
#include "BitcoinExchange.hpp"

void	BitcoinExchange::fillExchangeDB() {
	std::ifstream DataFile("data.csv");
	if(!DataFile.is_open()) {
		throw std::runtime_error("Error: file not found");
	}
	std::string header;
	std::string line;
	DataFile >> header;
	if(header != "date,exchange_rate") {
		throw std::runtime_error("Error: invalid header in db");
	}
	while(DataFile >> line) {
		size_t	pos = line.find(",");
		if(pos == std::string::npos) {
			std::runtime_error("Error: wrong delimiter");
		}
		std::string date = line.substr(0, pos);
		double exchangeRate = std::strtod(line.substr(pos + 1, line.size()).c_str(), NULL);
		_exchangeDB[date] = exchangeRate;
	}
}

BitcoinExchange::BitcoinExchange() {
	// try {
		fillExchangeDB();
	// } catch() {

	// }
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _exchangeDB(other._exchangeDB) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
	if(this != &other) {
		_exchangeDB = other._exchangeDB;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

int check_value(double count) {
	if(count < 0) {
		std::cout << "Error: not a positive number." << std::endl;
		return 0;
	} else if(count > 1000) {
		std::cout << "Error: too large a number." << std::endl;
		return 0;
	}
	return 1;
}

int check_date(std::string date) {
	(void)date;
	return 1;
}

void BitcoinExchange::compute(std::ifstream &inputFile) {
	std::string line;
	std::string header;
	double result;
	// inputFile >> header;
	std::getline(inputFile, header);
	if(header != "date | value") {
		throw std::runtime_error("Error: invalid header in input, Found: '" + header + "'");
	}

	while(std::getline(inputFile, line)) {
		size_t	pos = line.find(" | ");
		if(pos == std::string::npos) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		std::string date = line.substr(0, pos);
		double count = std::strtod(line.substr(pos + 3).c_str(), NULL);
		if(!check_date(date) || !check_value(count)) {
			continue;
		}
		// std::cout << "DEBUG: " << line.substr(pos + 3) << std::endl;

		try {
			result = _exchangeDB.at(date) * count;
			// std::cout << date << " => " << count << " = " << _exchangeDB.at(date) * count << std::endl;
		}
		catch(std::out_of_range){
			std::map<std::string, float>::iterator it = _exchangeDB.lower_bound(date);
			if (it == _exchangeDB.begin() && it->first != date) {
			} else {
				if (it->first != date)
					--it;
				result = it->second * count;
				// std::cout << date << " => " << count << " = " << it->second * count << std::endl;
			}
		}
		std::cout << date << " => " << count << " = " << result << std::endl;
	}
}
