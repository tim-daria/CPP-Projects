/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-09 10:31:34 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-09 10:31:34 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Data.hpp"

Data::Data() : _id(0), _name("") {}

Data::Data(int id, const std::string &name) : _id(id), _name(name) {}

Data::Data(const Data &other) : _id(other._id), _name(other._name) {}

Data &Data::operator=(const Data &other) {
	if(this != &other) {
		_id = other._id;
		_name = other._name;
	}
	return *this;
}

Data::~Data() {}

const std::string &Data::getName() const {
	return _name;
}
