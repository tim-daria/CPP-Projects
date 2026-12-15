/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtimofee <dtimofee@student.42berlin.de>    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-14 15:52:04 by dtimofee          #+#    #+#             */
/*   Updated: 2026-12-14 15:52:04 by dtimofee         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <vector>
#include <deque>

class PmergeMe {
	private:
	std::vector<int> _input;

	public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	const std::vector<int> &getInput() const;
	void printSequence(std::string msg, const std::vector<int> &vector);
	void initialize(std::istringstream &input);
	void sort();
};
