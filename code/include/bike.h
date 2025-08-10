/**
 * @file Bike.h
 * @brief Defines the Bike class interface for the rental shop system.
 *
 * This class provides a blueprint for bikes, including the core methods
 * for borrowing, returning and resetting their avbailability status.
 * It serves as a base class for the 2 bike types for the brief : PushBike and ElectricBike.
 *
 * Module: 6COM2014-0901-2024 - Software Engineering Techniques
 * Tutor: Dr. Barry D. Nichols
 *
 * @author: Domingos Neto <dn22aau@herts.ac.uk>
 * @date Created: 19/11/2024
 * @date Last Modified: 07/12/2024
 */

#ifndef BIKE_H
#define BIKE_H
#include <string> 

/**
 * @class Bike
 * @brief Abstract base class for all bikes in the rental system.
 *
 * This class defines common properties shared by all bike types.
 */
class Bike
{
protected:
  std::string type; ///< The type of bike
  bool isAvailable; ///< The availability status.

public:
  /**
   * @brief Constructor for the Bike class.
   * @param type The type of bike.
   * @param isAvailable The availability status.
   */
  Bike(const std::string &type, bool isAvailable);

  /**
   * @brief Virtual destructor for the Bike class.
   */
  virtual ~Bike(); // destructor

  /**
   * @brief Gets the availability status of the bike.
   * @return True if the bike is available, false otherwise.
   */
  bool getAvailability() const;

  /**
   * @brief Marks the bike as borrowed if available.
   */
  void borrowBike();

  /**
   * @brief Marks the bike as returned if borrowed.
   */
  void returnBike();

  /**
   * @brief Pure virtual method to reset the daily logic
   *
   * Must be implemented in the derived classes to
   * handle type-specific daily reset logic. For pushbikes reset availability.
   * For electric bikes, reset the battery level.
   */
  virtual void dailyReset() = 0;
};

#endif // bike_h
