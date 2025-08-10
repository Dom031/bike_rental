#ifndef MOUNTAIN_BIKE_H
#define MOUNTAIN_BIKE_H
#include "bike.h"

class MountainBike : public Bike
{
public:
    MountainBike();
    void dailyReset() override;
    float calculateRentalCost(float hours) const;
};

#endif // MOUNTAIN_BIKE_H