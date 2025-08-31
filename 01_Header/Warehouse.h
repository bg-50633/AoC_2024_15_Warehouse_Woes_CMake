#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <set>

#include"Robot.h"

class Warehouse
{
public:
    Warehouse();

    ~Warehouse();

    void LoadWarehouse(std::string fileName);

    void AddBox(Position2D& pos);

    void RemoveBox(Position2D& pos);

    void DisplayWarehouse();

    Position2D GetRobotPosition();

    void PrintBoxCoordinates();

    bool IsWall(const Position2D& pos);

    bool IsBox(const Position2D& pos);

    bool IsEmpty(const Position2D& pos);

    void ExecuteInstruction(const char& instruction,
                            Robot& robot);

private:
    std::vector<char> m_data{};
    size_t m_rows{};
    size_t m_cols{};
    std::set<Position2D> m_walls;
    std::set<Position2D> m_boxes;
};
#endif // WAREHOUSE_H