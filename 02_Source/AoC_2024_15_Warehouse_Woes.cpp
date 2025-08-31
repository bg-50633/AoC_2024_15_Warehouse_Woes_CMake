// AoC_2024_15_Warehouse_Woes.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include"Robot.h"
#include"Warehouse.h"

int main()
{
    // Create required object instances
    Warehouse warehouse;
    Robot robot;

    // Load Warehouse object
    warehouse.LoadWarehouse("Map.txt");

    // Display the loaded Warehouse
    warehouse.DisplayWarehouse();

    // Load Robot instructions
    robot.LoadInstructions("RobotMovements.txt");

    // Print initial robot position
    robot.SetPosition(warehouse.GetRobotPosition());
    robot.DisplayPosition();

    // Calculate map layout after robot movements
    for (char instruction : robot.GetInstructions())
    {
        warehouse.ExecuteInstruction(instruction, robot);
    }

    // Display final warehouse layout
    warehouse.DisplayWarehouse();

    // Print final robot position
    robot.DisplayPosition();

    // Print box coordinates
    warehouse.PrintBoxCoordinates();
    std::cout << "\n";
        
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
