/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 08:00:28 by dtimofee          #+#    #+#             */
/*   Updated: 2026/12/09 15:28:22 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include <limits>
#include <climits>
#include <cerrno>

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter &other) { (void)other; }

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other) { (void)other; return *this; }

ScalarConverter::~ScalarConverter() {}

bool ScalarConverter::isInt(const std::string& s) {
	size_t i = 0;
	if(s[i] == '+' || s[i] == '-') {
		i++;
	}
	if (i == s.size()) {
		return false;
	}
	for(; i < s.size(); i++) {
		if(!std::isdigit(static_cast<unsigned char>(s[i]))) {
			return false;
		}
	}
	return true;
}

bool ScalarConverter::isDoubleFormat(const std::string& s) {
	size_t i = 0, dots = 0, digits = 0;
	if(s[i] == '+' || s[i] == '-') {
		i++;
	}
	for(; i < s.size(); i++) {
		if(s[i] == '.') {
			dots++;
		} else if(std::isdigit(static_cast<unsigned char>(s[i]))) {
			digits++;
		} else {
			return false;
		}
	}
	return dots == 1 && digits > 0;
}

void ScalarConverter::printFloat(float f) {
	std::cout << "float: ";
	if (f != f) {
		std::cout << "nanf";
	} else if (f == std::numeric_limits<float>::infinity()) {
		std::cout << "+inff";
	} else if (f == -std::numeric_limits<float>::infinity()) {
		std::cout << "-inff";
	} else {
		std::cout << std::fixed << std::setprecision(7) << f << "f";
	}
	std::cout << std::endl;
}

void ScalarConverter::printDouble(double d) {
	std::cout << "double: ";
	if (d != d) {
		std::cout << "nan";
	} else if (d == std::numeric_limits<double>::infinity()) {
		std::cout << "+inf";
	} else if (d == -std::numeric_limits<double>::infinity()) {
		std::cout << "-inf";
	} else {
		std::cout << std::fixed << std::setprecision(7) << d;
	}
	std::cout << std::endl;
}

void ScalarConverter::fromDouble(const std::string& s) {
	double d = std::strtod(s.c_str(), NULL);

	std::cout << "char: ";
	if (d != d || d < 0.0 || d > 127.0) {
		std::cout << "impossible";
	} else if (!std::isprint(static_cast<int>(d))) {
		std::cout << "Non displayable";
	} else {
		std::cout << "'" << static_cast<char>(d) << "'";
	}
	std::cout << std::endl;
	std::cout << "int: ";
	if (d != d || d < -2147483648.0 || d >= 2147483648.0) {
		std::cout << "impossible";
	} else {
		std::cout << static_cast<int>(d);
	}
	std::cout << std::endl;
	printFloat(static_cast<float>(d));
	printDouble(d);
}

void ScalarConverter::fromFloat(const std::string& s) {
	float f = static_cast<float>(std::strtod(s.c_str(), NULL));

	std::cout << "char: ";
	if (f != f || f < 0.0f || f > 127.0f) {
		std::cout << "impossible";
	} else if (!std::isprint(static_cast<int>(f))) {
		std::cout << "Non displayable";
	} else {
		std::cout << "'" << static_cast<char>(f) << "'";
	}
	std::cout << std::endl;
	std::cout << "int: ";
	if (f != f || f < -2147483648.0f || f >= 2147483648.0f) {
		std::cout << "impossible";
	} else {
		std::cout << static_cast<int>(f);
	}
	std::cout << std::endl;
	printFloat(f);
	printDouble(static_cast<double>(f));
}

void ScalarConverter::fromInt(const std::string& s) {
	int i = static_cast<int>(std::strtol(s.c_str(), NULL, 10));

	std::cout << "char: ";
	if (i < 0 || i > 127) {
		std::cout << "impossible";
	} else if (!std::isprint(i)) {
		std::cout << "Non displayable";
	} else {
		std::cout << "'" << static_cast<char>(i) << "'";
	}
	std::cout << std::endl;
	std::cout << "int: " << i << std::endl;
	printFloat(static_cast<float>(i));
	printDouble(static_cast<double>(i));
}

void ScalarConverter::fromChar(const std::string& s) {
	char c = s[0];

	std::cout << "char: '" << c << "'" << std::endl;
	std::cout << "int: " << static_cast<int>(c) << std::endl;
	printFloat(static_cast<float>(c));
	printDouble(static_cast<double>(c));
}

ScalarConverter::Type ScalarConverter::detectType(const std::string& s) {
	if(s.empty()) {
		return INVALID;
	} else if(s == "-inff" || s == "+inff" || s == "nanf") {
		return FLOAT;
	} else if(s == "-inf" || s == "+inf" || s == "nan") {
		return DOUBLE;
	} else if(s.size() == 1 && !std::isdigit(s[0])) {
		return CHAR;
	} else if(isInt(s)) {
		errno = 0;
		long v = std::strtol(s.c_str(), NULL, 10);
		if (errno == ERANGE || v < INT_MIN || v > INT_MAX) {
			return DOUBLE;
		}
		return INT;
	} else if(s[s.size() - 1] == 'f' && isDoubleFormat(s.substr(0, s.size() - 1))) {
		return FLOAT;
	} else if(isDoubleFormat(s)) {
		return DOUBLE;
	} else {
		return INVALID;
	}
}

void ScalarConverter::convert(const std::string& value) {
	switch(detectType(value)) {
		case CHAR:
		fromChar(value);
		break;
		case INT:
		fromInt(value);
		break;
		case FLOAT:
		fromFloat(value);
		break;
		case DOUBLE:
		fromDouble(value);
		break;
		case INVALID:
			std::cout << "Invalid input" << std::endl;
	}
}
