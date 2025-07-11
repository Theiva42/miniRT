/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phonebook.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 14:37:40 by thkumara          #+#    #+#             */
/*   Updated: 2025/07/09 17:07:51 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "phonebook.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

PhoneBook::PhoneBook() : totalContacts(0), oldestIndex(0) {}

void PhoneBook::addContact()
{
    if (totalContacts < 8)
        contacts[totalContacts++].setContact();
    else
    {
        std::cout << "Phonebook is full. Overwriting the first contact" << std::endl;
        contacts[oldestIndex++ % 8].setContact();
    }
}
void PhoneBook::searchContacts() const
{
    std::cout << "|     Index|  First Name|   Last Name|   Nickname" << std::endl;
    for (int i = 0; i < totalContacts && i < 8; i++)
        contacts[i].displayContact(i);
    std::cout << "Enter index to view full contact details: ";
    std::string input;
    std::getline(std::cin, input);
    int index;
    std::stringstream ss(input);
    ss >> index;
    if (ss.fail() || !ss.eof()) {
        std::cout << "Invalid input!" << std::endl;
        return;
    }
    if (index >= 0 && index < totalContacts)
        contacts[index].displayFullContact();
    else
        std::cout << "Invalid index" << std::endl;
}