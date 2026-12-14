/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*    RPN.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-13 15:30:39 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-14 15:48:05 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stack>
#include <sstream>

class RPN {
	private:
	std::stack<double> _executionStack;

	public:
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	double compute(std::istringstream &expression);
};

template<typename T>
bool isCorrectStack(const std::stack<T> &stack);
