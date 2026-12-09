/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-09 10:21:48 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-09 10:21:48 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>

class Data {
	private:
	int	_id;
	std::string	_name;

	public:
	Data();
	Data(int id, const std::string &name);
	Data(const Data &other);
	Data &operator=(const Data &other);
	~Data();

	const std::string &getName() const;
};
