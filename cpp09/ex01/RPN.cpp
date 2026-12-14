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

static double add(double left, double right) {
	return left + right;
}

static double sub(double left, double right) {
	return left - right;
}

static double mul(double left, double right) {
	return left * right;
}

static double divide(double left, double right) {
	return left / right;
}

typedef double (*Operation)(double, double);

static Operation getOperator(char c) {
	if(c == '+') {
		return add;
	}
	if(c == '-') {
		return sub;
	}
	if(c == '*') {
		return mul;
	}
	if(c == '/') {
		return divide;
	}
	return 0;
}

double RPN::applyOperator(Operation op) {
	double right = _executionStack.top();
	_executionStack.pop();
	double left = _executionStack.top();
	_executionStack.pop();
	return op(left, right);
}

double RPN::compute(std::istringstream &expression) {
	std::string token;
	while(expression >> token) {
		if(token.size() != 1) {
			throw std::runtime_error("Error");
		}
		if(std::isdigit(static_cast<unsigned char>(token[0]))) {
			_executionStack.push(strtod(token.c_str(), NULL));
		} else if(getOperator(token[0]) == 0) {
			throw std::runtime_error("Error");
		} else if(isCorrectStack(_executionStack)) {
			_executionStack.push(applyOperator(getOperator(token[0])));
		} else {
			throw std::runtime_error("Error");
		}
	}
	if(_executionStack.size() != 1) {
		throw std::runtime_error("Error");
	}
	return _executionStack.top();
}
