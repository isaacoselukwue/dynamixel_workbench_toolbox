#include <DynamixelWorkbench.h>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>

/**
 * @brief Pings a Dynamixel motor to check for its presence.
 * @param dxl_wb Reference to the initialized DynamixelWorkbench object.
 * @param dxl_id The ID of the motor to ping.
 * @param motor_name A descriptive name for the motor used in log messages.
 * @return True if the ping is successful, false otherwise.
 */
bool pingMotor(DynamixelWorkbench &dxl_wb, uint8_t dxl_id, const char *motor_name)
{
    const char *log = nullptr;
    uint16_t model_number = 0;
    bool result = dxl_wb.ping(dxl_id, &model_number, &log);
    if (result)
    {
        printf("Succeeded to ping '%s' (ID: %d, Model: %d)\n", motor_name, dxl_id, model_number);
    }
    else
    {
        printf("Failed to ping '%s' (ID: %d): %s\n", motor_name, dxl_id, log);
    }
    return result;
}

/**
 * @brief Reads data from a specific register of a Dynamixel motor.
 * @param dxl_wb Reference to the initialized DynamixelWorkbench object.
 * @param dxl_id The ID of the motor to read from.
 * @param address The address of the register to read.
 * @param length The number of bytes to read (1, 2, or 4).
 * @return The value read from the register. Returns 0 on failure.
 */
uint32_t readRegister(DynamixelWorkbench &dxl_wb, uint8_t dxl_id, uint16_t address, uint16_t length)
{
    const char *log = nullptr;
    uint32_t read_value = 0;
    bool result = dxl_wb.readRegister(dxl_id, address, length, &read_value, &log);
    if (result)
    {
        printf("Succeeded to read from ID %d, Address %d: %u\n", dxl_id, address, read_value);
    }
    else
    {
        printf("Failed to read from ID %d, Address %d: %s\n", dxl_id, address, log);
    }
    return read_value;
}

/**
 * @brief Writes data to a specific register of a Dynamixel motor.
 * @param dxl_wb Reference to the initialized DynamixelWorkbench object.
 * @param dxl_id The ID of the motor to write to.
 * @param address The address of the register to write to.
 * @param length The number of bytes to write (1, 2, or 4).
 * @param value The data to write to the register.
 * @return True if the write is successful, false otherwise.
 */
bool writeRegister(DynamixelWorkbench &dxl_wb, uint8_t dxl_id, uint16_t address, uint16_t length, uint32_t value)
{
    const char *log = nullptr;
    bool result = dxl_wb.writeRegister(dxl_id, address, length, value, &log);
    if (result)
    {
        printf("Succeeded to write to ID %d, Address %d, Value %u\n", dxl_id, address, value);
    }
    else
    {
        printf("Failed to write to ID %d, Address %d: %s\n", dxl_id, address, log);
    }
    return result;
}

int main(int argc, char *argv[])
{
    const char *port_name = "/dev/ttyUSB0";
    int baud_rate = 57600;

    if (argc < 3)
    {
        printf("Please provide port name and baud rate as arguments (e.g., /dev/ttyUSB0 57600)\n");
        return 0;
    }
    else
    {
        port_name = argv[1];
        baud_rate = atoi(argv[2]);
    }

    DynamixelWorkbench dxl_wb;
    const char *log;
    if (!dxl_wb.init(port_name, baud_rate, &log))
    {
        printf("Failed to initialize Dynamixel Workbench: %s\n", log);
        return -1;
    }
    printf("Succeeded to initialize Dynamixel Workbench (Port: %s, Baud: %d)\n", port_name, baud_rate);

    // Define motor IDs and their descriptive names
    const uint8_t vacuum_6_id = 6;
    const uint8_t vacuum_7_id = 7;
    const uint8_t vacuum_8_id = 8;

    // --- Ping Motors ---
    printf("\n--- Pinging Motors ---\n");
    pingMotor(dxl_wb, vacuum_6_id, "Vacuum 6");
    pingMotor(dxl_wb, vacuum_7_id, "Vacuum 7");
    pingMotor(dxl_wb, vacuum_8_id, "Vacuum 8");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // --- Example: Turn on LED for Vacuum 7 ---
    printf("\n--- Writing to Registers ---\n");
    // To turn on the LED, we write '1' to the 'LED' register (address 25 for PH42-020-S300-R)
    uint16_t led_address = 25;
    uint16_t led_data_length = 1; // The LED register is 1 byte
    writeRegister(dxl_wb, vacuum_7_id, led_address, led_data_length, 1);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // --- Example: Read the LED status ---
    printf("\n--- Reading from Registers ---\n");
    readRegister(dxl_wb, vacuum_7_id, led_address, led_data_length);
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // --- Example: Turn off LED for Vacuum 7 ---
    printf("\n--- Writing to Registers ---\n");
    writeRegister(dxl_wb, vacuum_7_id, led_address, led_data_length, 0);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // --- Example: Read Goal Position from Vacuum 6 ---
    printf("\n--- Reading from Registers ---\n");
    // 'Goal Position' is at address 28 and is 4 bytes for PH42-020-S300-R
    uint16_t goal_pos_address = 28;
    uint16_t goal_pos_length = 4;
    readRegister(dxl_wb, vacuum_6_id, goal_pos_address, goal_pos_length);

    return 0;
}