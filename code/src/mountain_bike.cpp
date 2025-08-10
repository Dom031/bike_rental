#include "../include/mountain_bike.h"

MountainBike::MountainBike() : Bike("Mountain Bike", true) {}

void MountainBike::dailyReset()
{
    isAvailable = true;
}

float MountainBike::calculateRentalCost(float hours) const
{
    if (hours < 0.0f)
    {
        return 0.0f;
    }
    return hours * 50.0f;
}
