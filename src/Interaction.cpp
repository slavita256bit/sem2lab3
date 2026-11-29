#include "Interaction.h"
#include <iostream>
#include "Vehicle.h"

// Выбор и ввод поля
bool edit_field(Vehicle& object)
{
    std::cout << static_cast<int>(VehicleField::Brand) << " - " << BRAND_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Year) << " - " << YEAR_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Payload) << " - " << PAYLOAD_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::BodyVolume) << " - " << BODY_VOLUME_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Seats) << " - " << SEATS_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Route) << " - " << ROUTE_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::BatteryCapacity) << " - " << BATTERY_CAPACITY_FIELD_NAME << '\n';
    while (std::cin)
    {
        std::cout << "Параметр ";
        int field = input::read_int(std::cin, static_cast<int>(VehicleField::Brand), static_cast<int>(VehicleField::BatteryCapacity), "параметр");
        if (!std::cin)
            return false;

        if (object.change_field(static_cast<VehicleField>(field)))
            return true;

        if (std::cin)
            std::cerr << "У транспорта нет такого параметра.\n";
    }

    return false;
}
