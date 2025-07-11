/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   contact.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 16:47:38 by thkumara          #+#    #+#             */
/*   Updated: 2025/07/09 17:25:12 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "contact.hpp"
#include <iostream>
#include <iomanip>

std::string Contact::format(const std::string &str) const
{
    if (str.length() > 10) {
        return str.substr(0, 9) + ".";
    } else {
        return str;
    }
}
void    Contact::setContact()
{
    std::cout << "Enter First name:";
    std::getline (std::cin, firstName);
    std::cout << "Enter Last name:";
    std::getline (std::cin, lastName);
    std::cout << "Enter Nick name:";
    std::getline (std::cin, nickName);
    std::cout << "Enter phone number:";
    std::getline (std::cin, phoneNumber);
    std::cout << "Enter Darkest Secret:";
    std::getline (std::cin, darkestSecret);
}
void    Contact::displayContact(int index) const
{
    std::cout << "|" << std::setw(10) << index
                << "|" << std::setw(10) << format(firstName)
                << "|" << std::setw(10) << format(lastName)
                << "|" << std::setw(10) << format(nickName)
                << "|" << std::endl;    
}

void    Contact::displayFullContact() const
{
    std::cout << "First name:" << firstName << std::endl;
    std::cout << "Last name:" << lastName << std::endl;
    std::cout << "Nick name:" << nickName << std::endl;
    std::cout << "Phone number:" << phoneNumber << std::endl;
    std::cout << "Darkest Secret:" << darkestSecret << std::endl;
}