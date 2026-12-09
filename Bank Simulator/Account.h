#pragma once
#include <string>

class Account
{
public:
	// Banking information
	std::string accountNumber;

	int pin = 0;

	int balance = 0;

	// Customer information
	std::string firstName;

	std::string lastName;

	std::string email;
};
