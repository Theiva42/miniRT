/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Contact.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thkumara <thkumara@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/07 16:47:38 by thkumara          #+#    #+#             */
/*   Updated: 2025/07/14 15:59:37 by thkumara         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Contact.hpp"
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
    if (!std::getline(std::cin, firstName)) 
    {
        std::cout << "\nEOF detected. Exiting PhoneBook." << std::endl;
        exit(0);
    }
    std::cout << "Enter Last name:";
    if (!std::getline(std::cin, lastName))
    {
        std::cout << "\nEOF detected. Exiting PhoneBook." << std::endl;
        exit(0);
    }
    std::cout << "Enter Nick name:";
    if (!std::getline(std::cin, nickName))
    {
        std::cout << "\nEOF detected. Exiting PhoneBook." << std::endl;
        exit(0);
    }
    std::cout << "Enter phone number:";
    if (!std::getline(std::cin, phoneNumber))
    {
        std::cout << "\nEOF detected. Exiting PhoneBook." << std::endl;
        exit(0);
    }
    std::cout << "Enter Darkest Secret:";
    if (!std::getline(std::cin, darkestSecret))
    {
        std::cout << "\nEOF detected. Exiting PhoneBook." << std::endl;
        exit(0);
    }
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