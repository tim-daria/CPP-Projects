/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   easyfind.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-03-24 10:28:49 by dtimofee          #+#    #+#             */
/*   Updated: 2026-03-24 10:28:49 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <algorithm>
#include <exception>
#include <iostream>

class ValueNotFound : public std::exception {
   public:
       ValueNotFound() {}
       virtual ~ValueNotFound() throw() {}

       virtual const char* what() const throw() {
           return "Value not found";
       }
};

template <typename T>
typename T::iterator easyfind(T &container, int value) {
	typename T::iterator it = std::find(container.begin(), container.end(), value);
	if (it == container.end()) {
		throw ValueNotFound();
	}
	return it;
}
