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
#include <string>


class ScalarConverter {
	private:
	ScalarConverter();
	ScalarConverter(const ScalarConverter& other);
	ScalarConverter &operator=(const ScalarConverter& other);
	~ScalarConverter();

	enum Type {CHAR, INT, FLOAT, DOUBLE, INVALID};
	static Type detectType(const std::string& s);

	public:
		static void convert(const std::string& value);
};
