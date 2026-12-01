/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aosset-o <aosset-o@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 18:57:47 by aosset-o          #+#    #+#             */
/*   Updated: 2026/12/01 16:57:27 by aosset-o         ###   ########.fr       */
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
    static std::size_t FindInsertPositionVec(const std::vector<Element> &chain, std::size_t right, int value);
    static std::size_t FindElementPositionVec(const std::vector<Element> &chain, std::size_t id);
    static void SplitPairsVec(const std::vector<Element> &values, std::vector<Element> &Winners, std::vector<Element> &Losers);
    static void BuildPendingVec(const std::vector<Element> &Winners, const std::vector<Element> &originalWinners,
        const std::vector<Element> &Losers, std::vector<Element> &pending);
    static void InsertPendingVec(std::vector<Element> &chain, const std::vector<Element> &pending, const std::vector<Element> &Winners);
    static void SortVector(std::vector<Element> &values);

    //Deque functions
    static void SortDeque(std::deque<Element> &values);

public:
    PmergeMe();
    PmergeMe(const PmergeMe &other);
    PmergeMe &operator=(const PmergeMe &other);
    ~PmergeMe();

    void run(int argc, char *argv[]);
    void printVec() const;
};

void ParseInput(int ac, char *av[]);
#endif