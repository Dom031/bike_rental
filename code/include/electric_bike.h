/**
 * @file electric_bike.h
 * @brief Declaration of the ElectricBike class, which extends the Bike class.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author: Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 07/12/2024
 * @date Last Modified: 08/12/2024
 */

#ifndef ELECTRIC_BIKE_H
#define ELECTRIC_BIKE_H

#include "bike.h"

/**
 * @class ElectricBike
 * @brief Represents an electric bike in the rental shop system and has a battery attribute.
 *
 * This class extends the 'Bike' class and adds a battery level attributes and operations.
 */
class ElectricBike : public Bike
{
private:
    float batteryLevel; ///< The battery level of the bike in hours.

public:
    /**
     * @brief Default constructor for the ElectricBike class.
     *
     * Initializes the bike's type, availability status and battery level.
     */
    ElectricBike();

    /**
     * @brief Resets the bike's availability and battery life at the end of the day.
     *
     * Overrides the base class method to reset both availability and battery level.
     */
    void dailyReset() override;

    /**
     * @brief Calculates the rental cost for a given number of hours.
     * @param hours the number of hours the bike was rented for
     * @return the total cost of renting the bike for the given number of hours in pounds (£3 per hour).
     */
    float calculateRentalCost(float hours) const;

    /**
     * @brief Checks if the bike has sufficient battery life for a given rental period.
     * @param hours The number of hours for the rental.
     * @return true if the bike has enough battery life, false otherwise.
     */
    bool checkBatteryLevel(float hours) const;

    /**
     * @brief Drains the battery by a specified number of hours.
     * @param hours the number of hours to drain the battery by.
     */
    void drainBattery(float hours);
};

#endif // ELECTRIC_BIKE_H