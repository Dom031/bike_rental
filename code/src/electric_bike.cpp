/**
 * @file electric_bike.cpp
 * @brief Implementation of the ElectricBike class.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 07/12/2024
 * @date Last Modified: 12/12/2024
 */

#include "../include/electric_bike.h"

// Initializes the ElectricBike with type "Electric Bike" and a battery level of 5 hours.
ElectricBike::ElectricBike() : Bike("Electric Bike", true), batteryLevel(5.0f) {}

// Resets the bike's availability and battery level at the end of the day.
void ElectricBike::dailyReset()
{
  isAvailable = true;
  batteryLevel = 5.0f;
}

// Calculates the total rental cost (£3 per hour).
float ElectricBike::calculateRentalCost(float hours) const
{
  if (hours < 0.0f)
  {
    return 0.0f;
  }
  return hours * 3.0f;
}

// Checks if the bike has enough battery life for the given rental time.
bool ElectricBike::checkBatteryLevel(float rentalHours) const
{
  return batteryLevel >= rentalHours;
}

// Reduces the battery level by the specified number of hours.
void ElectricBike::drainBattery(float rentalHours)
{
  batteryLevel -= rentalHours;
}
