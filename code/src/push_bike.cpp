/**
 * @file push_bike.cpp
 * @brief Implementation of the PushBike class for the rental shop system.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 07/12/2024
 * @date Last Modified: 12/12/2024
 */

#include "../include/push_bike.h"

// Constructs a new PushBike object with default attributes.
PushBike::PushBike() : Bike("Push Bike", true) {}

// Resets the bike's availability at the end of the day.
void PushBike::dailyReset()
{
    isAvailable = true;
}

// Calculates the total rental cost (£1 per hour).
float PushBike::calculateRentalCost(float hours) const
{
  if (hours < 0.0f)
    {
      return 0.0f;
    }
 return hours * 1.0f;
}
