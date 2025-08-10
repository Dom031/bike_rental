/**
 * @file rentalshop.h
 * @brief Declaration of the RentalShop class for managing bike rentals.
 *
 * The RentalShop class handles bike rentals, manages inventory,
 * tracks earnings, and generates daily rental reports.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 25/11/2024
 * @date Last Modified: 08/12/2024
 */

#ifndef RENTALSHOP_H
#define RENTALSHOP_H

#include <vector>
#include "push_bike.h"
#include "electric_bike.h"
#include "mountain_bike.h"

/**
 * @class RentalShop
 * @brief Manages bike rentals, inventory, and earnings for the shop.
 *
 * This class provides functionality for processing rentals, resetting bikes
 * for a new day, and generating daily rental reports.
 */
class RentalShop
{
private:
  std::vector<PushBike> pushBikes;         ///< List of push bikes available for rent.
  std::vector<ElectricBike> electricBikes; ///< List of electric bikes available for rent.
  std::vector<MountainBike> mountainBikes; ///< List of mountain bikes available for rent.
  float earnings;                          ///< Total earnings from bike rentals.
  int missedRentals;                       ///< Count of missed rental requests.

public:
  /**
   * @brief Default constructor for the RentalShop class.
   *
   * Initializes the rental shop with 30 push bikes and 10 electric bikes.
   */
  RentalShop();

  /**
   * @brief Processes a rental request.
   *
   * Attempts to rent a bike of the specified type for the given time period.
   * Updates earnings and missed rentals as needed.
   *
   * @param bikeType The type of bike to rent ("PushBike" or "ElectricBike").
   * @param startTime The start time of the rental (in hours).
   * @param endTime The end time of the rental (in hours).
   * @return True if the rental was successful, false otherwise.
   */
  bool processRental(const std::string &bikeType, float startTime, float endTime);

  /**
   * @brief Resets the shop's bikes and data for a new day.
   *
   * Resets the availability of all bikes and clears daily earnings and missed rental counts.
   */
  void dailyReset();

  /**
   * @brief Generates a report of the day's rentals.
   *
   * Creates a `.dat` file with details of the day's earnings and missed rentals.
   * Displays an error message if the file cannot be created.
   *
   * @param date The date for which the report is generated.
   */
  void generateReport(const std::string &date) const;
};

#endif // RENTALSHOP_H
