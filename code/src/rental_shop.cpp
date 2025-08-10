/**
 * @file rental_shop.cpp
 * @brief Implementation of the RentalShop class for managing bike rentals.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 25/11/2024
 * @date Last Modified: 12/12/2024
 */

#include "../include/rental_shop.h"
#include <iostream>
#include <fstream>
#include <iomanip>

const int PUSH_BIKES = 30;     ///< Total number of push bikes in the shop.
const int ELECTRIC_BIKES = 10; ///< Total number of electric bikes in the shop.
const int MOUTAIN_BIKES = 5;   ///< Total number of mountain bikes in the shop.

// Constructs a rental shop with default inventory: 30 push bikes and 10 electric bikes.
RentalShop::RentalShop() : earnings(0), missedRentals(0)
{
    for (int i = 0; i < PUSH_BIKES; i++)
    {
        pushBikes.push_back(PushBike());
    }
    for (int i = 0; i < ELECTRIC_BIKES; i++)
    {
        electricBikes.push_back(ElectricBike());
    }
}

// Processes a rental request for the specified bike type and rental period.
bool RentalShop::processRental(const std::string &bikeType, float startTime, float endTime)
{
    float rentalHours = endTime - startTime;

    if (rentalHours <= 0)
    {
        return false; // Invalid rental period.
    }
    if (bikeType == "push bike")
    {
        for (auto &bike : pushBikes)
        {
            if (bike.getAvailability())
            {
                bike.borrowBike();
                earnings += bike.calculateRentalCost(rentalHours);
                bike.returnBike();
                return true;
            }
        }
    }
    else if (bikeType == "electric bike")
    {
        for (auto &bike : electricBikes)
        {
            if (bike.getAvailability() && bike.checkBatteryLevel(rentalHours))
            {
                bike.drainBattery(rentalHours);
                bike.borrowBike();
                earnings += bike.calculateRentalCost(rentalHours);
                bike.returnBike();
                return true;
            }
        }
    }
    else if (bikeType == "mountain bike")
    {
        for (auto &bike : mountainBikes)
        {
            if (bike.getAvailability())
            {
                bike.borrowBike();
                earnings += bike.calculateRentalCost(rentalHours);
                bike.returnBike();
                return true;
            }
        }
    }

    missedRentals++; // Increment missed rentals if no bike is available.
    return false;
}

// Resets all bikes' availability and shop statistics for the next day.
void RentalShop::dailyReset()
{
    for (auto &bike : pushBikes)
    {
        bike.dailyReset();
    }
    for (auto &bike : electricBikes)
    {
        bike.dailyReset();
    }
    earnings = 0;
    missedRentals = 0;
}

// Generates a report of the day's rentals and writes it to a `.dat` file.
void RentalShop::generateReport(const std::string &date) const
{
    std::ofstream reportfile(date + ".dat");

    if (reportfile.is_open())
    {
        reportfile << "Rental Report for " << date << std::endl;
        reportfile << "Total Earnings: £" << std::fixed << std::setprecision(2) << earnings << std::endl;
        reportfile << "Missed Rentals: " << missedRentals << std::endl;
    }
    else
    {
        std::cerr << "Error: Could not open file " << date << ".dat" << std::endl;
    }
}
