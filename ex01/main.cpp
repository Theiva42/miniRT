/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 16:56:38 by thkumara          #+#    #+#             */
/*   Updated: 2025/07/14 15:59:18 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PhoneBook.hpp"
#include <iostream>

int main() 
{
    PhoneBook PhoneBook;
    std::string command;

    while (true) 
    {
        std::cout << "Enter command (ADD / SEARCH / EXIT): ";
        if (!std::getline(std::cin, command))
        {
            std::cout << "\nEOF detected. Exiting PhoneBook." << std::endl;
            break;
        }
        if (command == "ADD")
            PhoneBook.addContact();
        else if (command == "SEARCH")
            PhoneBook.searchContacts();
        else if (command == "EXIT")
            break;
        else
            std::cout << "Invalid command." << std::endl;
    }

    return 0;
}
