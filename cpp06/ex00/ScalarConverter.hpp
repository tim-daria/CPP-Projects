/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-08 08:00:18 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-08 08:00:18 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>


class ScalarConverter {
	private:
	ScalarConverter();
	ScalarConverter(const ScalarConverter& other);
	ScalarConverter &operator=(const ScalarConverter& other);
	~ScalarConverter();

	enum Type {CHAR, INT, FLOAT, DOUBLE, INVALID};
	static Type detectType(const std::string& s);
	static bool isInt(const std::string& s);
	static bool isDoubleFormat(const std::string& s);
	static void printFloat(float f);
	static void printDouble(double d);
	static void fromDouble(const std::string& s);
	static void fromFloat(const std::string& s);
	static void fromInt(const std::string& s);
	static void fromChar(const std::string& s);

	public:
		static void convert(const std::string& value);
};
