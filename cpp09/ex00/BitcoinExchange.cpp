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
#include <cstdlib>
#include <cctype>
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
			throw std::runtime_error("Error: wrong delimiter");
		}
		std::string date = line.substr(0, pos);
		double exchangeRate = std::strtod(line.substr(pos + 1, line.size()).c_str(), NULL);
		_exchangeDB[date] = exchangeRate;
	}
}

BitcoinExchange::BitcoinExchange() {
	fillExchangeDB();
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _exchangeDB(other._exchangeDB) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
	if(this != &other) {
		_exchangeDB = other._exchangeDB;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

static bool	isLeapYear(int year) {
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static bool	isDigits(const std::string &s, size_t start, size_t len) {
	for(size_t i = 0; i < len; ++i) {
		if(!std::isdigit(static_cast<unsigned char>(s[start + i]))) {
			return false;
		}
	}
	return true;
}

static bool	check_date(const std::string &date) {
	if(date.size() != 10 || date[4] != '-' || date[7] != '-') {
		return false;
	}
	if(!isDigits(date, 0, 4) || !isDigits(date, 5, 2) || !isDigits(date, 8, 2)) {
		return false;
	}
	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());
	static const int	daysInMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if(month < 1 || month > 12) {
		return false;
	}
	if(day < 1 || day > daysInMonth[month] + (month == 2 && isLeapYear(year) ? 1 : 0)) {
		return false;
	}
	return true;
}

static void	printBadInput(const std::string &line) {
	std::cout << "Error: bad input => " << line << std::endl;
}

static bool	check_value(const std::string &line, const std::string &s, double &out) {
	size_t	dots = 0;
	double	v;

	if(s.empty() || s == ".") {
		printBadInput(line);
		return false;
	}
	if(s[0] == '-') {
		std::cout << "Error: not a positive number." << std::endl;
		return false;
	}
	for(size_t i = 0; i < s.size(); ++i) {
		if(!std::isdigit(static_cast<unsigned char>(s[i])) && s[i] != '.') {
			printBadInput(line);
			return false;
		}
		if(s[i] == '.') {
			++dots;
		}
	}
	if(dots > 1) {
		printBadInput(line);
		return false;
	}
	v = std::strtod(s.c_str(), NULL);
	if(v > 1000) {
		std::cout << "Error: too large number." << std::endl;
		return false;
	}
	out = v;
	return true;
}

void BitcoinExchange::compute(std::ifstream &inputFile) {
	std::string line;
	std::string header;
	std::getline(inputFile, header);
	if(header.empty() && inputFile.eof()) {
		return;
	}
	if(header != "date | value") {
		throw std::runtime_error("Error: invalid header in input");
	}

	while(std::getline(inputFile, line)) {
		size_t	pos = line.find(" | ");
		if(pos == std::string::npos || line.find(" | ", pos + 3) != std::string::npos) {
			printBadInput(line);
			continue;
		}
		std::string date = line.substr(0, pos);
		std::string valueStr = line.substr(pos + 3);
		double	count;
		if(!check_date(date)) {
			printBadInput(line);
			continue;
		}
		if(!check_value(line, valueStr, count)) {
			continue;
		}

		std::map<std::string, float>::iterator it = _exchangeDB.lower_bound(date);
		if(it != _exchangeDB.begin() && it->first != date) {
			--it;
		}
		if(it->first > date) {
			std::cout << "Error: too early date." << std::endl;
			continue;
		}
		std::cout << date << " => " << count << " = " << static_cast<double>(it->second) * count << std::endl;
	}
}
