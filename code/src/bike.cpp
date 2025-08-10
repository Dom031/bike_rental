/**
 * @file Bike.cpp
 * @brief Implementation of the Bike class.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 19/11/2024
 * @date Last Modified: 12/12/2024
 */

#include "../include/bike.h"

// Constructor initializes the type and availability status.
Bike::Bike(const std::string &type, bool isAvailable) : type(type), isAvailable(isAvailable) {}

// Returns the current availability status of the bike.
bool Bike::getAvailability() const
{
  return isAvailable;
}

// Destructor for proper cleanup (trivial in this implementation).
Bike::~Bike() {}

// Marks the bike as borrowed by setting availability to false, if applicable.
void Bike::borrowBike()
{
  if (isAvailable)
  {
    isAvailable = false;
  }
}

// Marks the bike as returned by setting availability to true, if applicable.
void Bike::returnBike()
{
  if (!isAvailable)
  {
    isAvailable = true;
  }
}
