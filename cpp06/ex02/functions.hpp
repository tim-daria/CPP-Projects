/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   functions.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-07 21:58:10 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-07 21:58:10 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <random>
#include <iostream>

#include "Classes.hpp"


Base *generate(void);
void identify(Base *p);
void identify(Base &p);

template <typename From, typename To>
bool check_reference_cast(From &value);

