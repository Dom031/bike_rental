/**
 * @file main.cpp
 * @brief Entry point for the Bike Rental System.
 *
 * This program processes rental requests from an input file and generates
 * daily rental reports using the RentalShop class. It handles input validation,
 * rental processing, and report generation, ensuring proper system functionality.
 *
 * @author Domingos Neto <dn22aau@herts.ac.uk>
 * @version 1.0
 * @date Created: 19/11/2024
 * @date Last Modified: 09/12/2024
 */

#include "include/rental_shop.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

/**
 * @brief Main function for the Bike Rental System.
 *
 * This function reads rental requests from a file, validates input, processes requests,
 * and generates daily rental reports. It uses the RentalShop class to manage rentals.
 * The program terminates gracefully if an error occurs or after processing all input.
 *
 * @param argc The number of command-line arguments.
 * @param argv The array of command-line arguments.
 * @return int 0 if the program executes successfully, non-zero otherwise.
 */
int main(int argc, char *argv[])
{
    // Ensure the program is called with the correct number of arguments.
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    std::string inputFile = argv[1];
    std::ifstream file(inputFile);

    // Validate the input file.
    if (!file.is_open())
    {
        std::cerr << "Error: could not open file " << inputFile << std::endl;
        return 1;
    }

    RentalShop shop;
    std::string line;
    std::string date;

    // Read the first line to retrieve the date.
    if (std::getline(file, line))
    {
        date = line;
        date.erase(std::remove(date.begin(), date.end(), '\n'), date.end());
        date.erase(std::remove(date.begin(), date.end(), '\r'), date.end());
    }
    else
    {
        std::cerr << "Error: could not read date from file" << std::endl;
        return 1;
    }

    // Process rental requests line by line.
    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue; // Skip empty lines.
        }

        // Check for a new date, indicating the start of a new day.
        if (line.find("/") != std::string::npos)
        {
            // Generate a report for the current day.
            std::string sanitizedDate = date;
            std::replace(sanitizedDate.begin(), sanitizedDate.end(), '/', '-');
            shop.generateReport(sanitizedDate);

            // Reset the shop for the new day.
            shop.dailyReset();

            // Update the date.
            date = line;
            date.erase(std::remove(date.begin(), date.end(), '\n'), date.end());
            date.erase(std::remove(date.begin(), date.end(), '\r'), date.end());
            continue;
        }

        // Parse the rental request: format is Bike Type:Start Time:End Time.
        std::istringstream requestStream(line);
        std::string bikeType;
        std::string startTimeStr, endTimeStr;
        float startTime, endTime;

        std::getline(requestStream, bikeType, ':');
        std::getline(requestStream, startTimeStr, ':');
        std::getline(requestStream, endTimeStr, ':');

        // Convert start and end times to float.
        try
        {
            startTime = std::stof(startTimeStr);
            endTime = std::stof(endTimeStr);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: invalid rental request: " << line << std::endl;
            continue; // Skip invalid requests.
        }

        // Process the rental request.
        if (!shop.processRental(bikeType, startTime, endTime))
        {
            // Optional: Log failed rental requests here.
        }
    }

    // Generate the final report for the last day.
    std::string sanitizedDate = date;
    std::replace(sanitizedDate.begin(), sanitizedDate.end(), '/', '-');
    shop.generateReport(sanitizedDate);

    file.close();
    return 0;
};
