/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-07 21:41:38 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-07 21:41:38 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

#include "Serializer.hpp"

int main()
{
	Data d(1, "data");

	std::cout << d.getName() << std::endl;
	uintptr_t d_serialized = Serializer::serialize(&d);
	Data* d_unserizlied = Serializer::deserialize(d_serialized);

	std::cout << (d_unserizlied == &d) << std::endl;
	std::cout << d.getName() << std::endl;

	return 0;
}
