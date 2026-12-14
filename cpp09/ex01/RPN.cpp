/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*    RPN.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-13 15:30:44 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-14 15:48:05 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string>
#include <cctype>
#include <cstdlib>
#include <stdexcept>
#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN &other) : _executionStack(other._executionStack) {}

RPN &RPN::operator=(const RPN &other) {
	if(this != &other) {
		_executionStack = other._executionStack;
	}
	return *this;
}

RPN::~RPN() {}

template<typename T>
bool isCorrectStack(const std::stack<T> &stack) {
	return stack.size() >= 2;
}

double RPN::compute(std::istringstream &expression) {
	std::string token;
	while(expression >> token) {
		if(token.size() == 1 && std::isdigit(static_cast<unsigned char>(token[0]))) {
			_executionStack.push(strtod(token.c_str(), NULL));
		} else if(token.size() == 1 && isCorrectStack(_executionStack)) {
			double right = _executionStack.top();
			_executionStack.pop();
			double left = _executionStack.top();
			_executionStack.pop();
			switch(token[0]) {
				case '+':
					_executionStack.push(left + right);
					break;
				case '-':
					_executionStack.push(left - right);
					break;
				case '*':
					_executionStack.push(left * right);
					break;
				case '/':
					_executionStack.push(left / right);
					break;
				default:
					throw std::runtime_error("Error");
			}
		} else {
			throw std::runtime_error("Error");
		}
	}
	if(_executionStack.size() != 1) {
		throw std::runtime_error("Error");
	}
	return _executionStack.top();
}
