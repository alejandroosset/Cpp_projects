/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aosset-o <aosset-o@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 18:57:47 by aosset-o          #+#    #+#             */
/*   Updated: 2026/12/01 18:48:37 by aosset-o         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <vector>
#include <deque>
#include <limits>

class PmergeMe
{
private:
    struct Element
    {
        int value;
        std::size_t id;
    };

    std::vector<Element> vec;
    std::deque<Element> deque;
    
    //Vec functions
    void CreateVec(int ac, char *av[]);
    void SortPairsVec();
    std::size_t FindInsertPositionVec(const std::vector<Element> &chain, std::size_t right, int value);
    std::size_t FindElementPositionVec(const std::vector<Element> &chain, std::size_t id);
    void SplitPairsVec(const std::vector<Element> &values, std::vector<Element> &Winners, std::vector<Element> &Losers);
    void BuildPendingVec(const std::vector<Element> &Winners, const std::vector<Element> &originalWinners,
        const std::vector<Element> &Losers, std::vector<Element> &pending);
    void InsertPendingVec(std::vector<Element> &chain, const std::vector<Element> &pending, const std::vector<Element> &Winners);
    void SortVector(std::vector<Element> &values);

    //Deque functions
    void CreatDeq(int ac, char *av[]);
    void SortPairsDeq();
    static std::size_t FindInsertPositionDeq(const std::deque<Element> &chain, std::size_t right, int value);
    std::size_t FindElementPositionDeq(const std::deque<Element> &chain, std::size_t id);
    void SplitPairsDeq(const std::deque<Element> &values, std::deque<Element> &Winners, std::deque<Element> &Losers);
    void BuildPendingDeq(const std::deque<Element> &Winners, const std::deque<Element> &originalWinners,
        const std::deque<Element> &Losers, std::deque<Element> &pending);
    void InsertPendingDeq(std::deque<Element> &chain, const std::deque<Element> &pending, const std::deque<Element> &Winners);
    void SortDeque(std::deque<Element> &values);    
public:
    PmergeMe();
    PmergeMe(const PmergeMe &other);
    PmergeMe &operator=(const PmergeMe &other);
    ~PmergeMe();

    void run(int argc, char *argv[]);
    void printVec() const;
    // void printDeq() const;
};

void ParseInput(int ac, char *av[]);
#endif