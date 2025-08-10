#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../include/bike.h"
#include "../include/push_bike.h"
#include "../include/electric_bike.h"
#include "../include/rental_shop.h"
#include <fstream>
#include <string>
#include <cstdio>

// ---------------------- PushBike Class Tests ----------------------
TEST_CASE("PushBike Class Tests", "[PushBike]")
{
    PushBike bike;

    SECTION("Daily Reset Functionality")
    {
        bike.borrowBike();
        REQUIRE_FALSE(bike.getAvailability());
        bike.dailyReset();
        REQUIRE(bike.getAvailability());
    }

    SECTION("Calculate Rental Cost")
    {
        REQUIRE(bike.calculateRentalCost(3.0f) == Approx(3.0f)); // £1 per hour
        REQUIRE(bike.calculateRentalCost(0.0f) == Approx(0.0f)); // Zero hours
    }

    SECTION("Boundary and Invalid Hours")
    { // Negativve rental hours should be handled as zero cost.
        REQUIRE(bike.calculateRentalCost(-2.0f) == Approx(0.0f));
        REQUIRE(bike.calculateRentalCost(1000.0f) == Approx(1000.0f));
    }
}

// ---------------------- ElectricBike Class Tests ----------------------
TEST_CASE("ElectricBike Class Tests", "[ElectricBike]")
{
    ElectricBike bike;

    SECTION("Daily Reset Functionality")
    {
        bike.borrowBike();
        bike.drainBattery(3.0f);
        REQUIRE_FALSE(bike.getAvailability());
        REQUIRE_FALSE(bike.checkBatteryLevel(3.0f)); // Insufficient battery.
        bike.dailyReset();
        REQUIRE(bike.getAvailability());
        REQUIRE(bike.checkBatteryLevel(5.0f)); // Fully recharged.
    }

    SECTION("Calculate Rental Cost")
    {
        REQUIRE(bike.calculateRentalCost(3.0f) == Approx(9.0f)); // £3 per hour
    }

    SECTION("Battery Drain Functionality")
    {
        bike.drainBattery(3.0f);
        REQUIRE(bike.checkBatteryLevel(2.0f));
        REQUIRE_FALSE(bike.checkBatteryLevel(3.0f));
    }

    SECTION("Boundary and Invalid Hours")
    {
        // Negative rental hours should result in no battery drain.
        bike.drainBattery(-3.0f);
        REQUIRE(bike.checkBatteryLevel(5.0f)); // Battery remains full.

        // Excessive battery drain should not underflow the battery level.
        bike.drainBattery(10.0f);
        REQUIRE_FALSE(bike.checkBatteryLevel(1.0f)); // Battery is completely drained.
    }
}

// ---------------------- RentalShop Class Tests ----------------------
TEST_CASE("RentalShop Class Tests", "[RentalShop]")
{
    RentalShop shop;

    SECTION("Process Rental - PushBike")
    {
        REQUIRE(shop.processRental("push bike", 8.0f, 10.0f));       // Valid rental
        REQUIRE_FALSE(shop.processRental("push bike", 10.0f, 8.0f)); // Invalid rental time
    }

    SECTION("Process Rental - ElectricBike")
    {
        REQUIRE(shop.processRental("electric bike", 9.0f, 11.0f));        // Valid rental
        REQUIRE_FALSE(shop.processRental("electric bike", 11.0f, 18.0f)); // Battery too low
    }

    SECTION("Daily Reset Functionality")
    {
        for (int i = 0; i < 10; ++i)
        {
            shop.processRental("electric bike", 10.0f, 15.0f); // deplete all batteries
        }

        REQUIRE_FALSE(shop.processRental("electric bike", 10.0f, 14.0f)); // No bikes available
        shop.dailyReset();
        REQUIRE(shop.processRental("electric bike", 8.0f, 10.0f)); // Bikes reset to available
    }

    SECTION("Generate Report")
    {
        shop.processRental("push bike", 8.0f, 10.0f);
        shop.processRental("electric bike", 9.0f, 11.0f);

        shop.generateReport("test_date");

        std::ifstream report("test_date.dat");
        REQUIRE(report.is_open());

        std::string line;
        std::getline(report, line);
        REQUIRE(line == "Rental Report for test_date");

        report.close();
        std::remove("test_date.dat");
    }

    SECTION("Stress Test - Multiple Rentals")
    {
        for (int i = 0; i < 100; ++i)
        {
            shop.processRental("push bike", 8.0f, 9.0f);
            shop.processRental("electric bike", 9.0f, 10.0f);
        }
        REQUIRE(shop.processRental("push bike", 10.0f, 11.0f));           // Process Rental should always return the borrowed bike so this should still pass.
        REQUIRE_FALSE(shop.processRental("electric bike", 11.0f, 12.0f)); // Battery too low
    }

    SECTION("Invalid Input Tests")
    {
        // Invalid bike type.
        REQUIRE_FALSE(shop.processRental("invalid bike", 8.0f, 10.0f));
    }
}

// ---------------------- Integration Tests ----------------------
TEST_CASE("Integration Tests", "[Integration][RentalShop]")
{
    RentalShop shop;

    SECTION("Full Day Simulation")
    {
        // Simulate a day of rentals.
        shop.processRental("push bike", 8.0f, 10.0f);
        shop.processRental("electric bike", 9.0f, 11.0f);
        shop.dailyReset();
        shop.generateReport("integration_test");

        // Validate report contents.
        std::ifstream report("integration_test.dat");
        REQUIRE(report.is_open());

        std::string line;
        std::getline(report, line);
        REQUIRE(line == "Rental Report for integration_test");

        report.close();
        std::remove("integration_test.dat");
    }
}
