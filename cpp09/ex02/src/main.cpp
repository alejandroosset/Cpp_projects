/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aosset-o <aosset-o@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 18:57:51 by aosset-o          #+#    #+#             */
/*   Updated: 2026/11/30 17:00:31 by aosset-o         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int main(int ac, char *av[])
{
    PmergeMe sort;
    try
    {
        sort.run(ac, av);
        sort.printPairs();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }    
}