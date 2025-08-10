/**
 * @file push_bike.h
 * @brief Declaration of the PushBike class for the rental shop system.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author: Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 07/12/2024
 * @date Last Modified: 08/12/2024
 */

#ifndef PUSH_BIKE_H
#define PUSH_BIKE_H
#include "bike.h"

/**
 * @class PushBike
 * @brief Represents a push bike in the rental shop system with the standard rental pricing
 *
 * This class extends the Bike class and provides the standard rental pricing for push bikes.
 */
class PushBike : public Bike
{
public:
    /**
     * @brief Default constructor for the PushBike class
     *
     * This constructor initializes the push bike with the type "Push Bike" and sets its availability to true.
     */
    PushBike();

    /**
     * @brief resets the bike's availability at the end of the day.
     *
     * Overrides the base class method to set the bike's availability to true.
     */
    void dailyReset() override;

    /**
     * @brief Calculates the cost of renting the bike for a given number of hours.
     * @param hours the number of hours the bike was rented.
     * @return the total cost of renting the bike for the given number of hours. (£1 per hour).
     */
    float calculateRentalCost(float hours) const;
};

#endif // PUSH_BIKE_H