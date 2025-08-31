#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <set>

#include"Robot.h"
#include"Warehouse.h"

Warehouse::Warehouse() { std::cout << "Warehouse object created." << '\n'; }

Warehouse::~Warehouse() { std::cout << "Destructing Warehouse object." << '\n'; }

void Warehouse::LoadWarehouse(std::string fileName)
{
    // Read from the file
    std::ifstream inputFile{ fileName };

    // Error if file couldn't be opened
    if (!inputFile)
    {
        std::cerr << "Error: File could not be opened for reading!\n";
        return;
    }

    // Local variables
    std::string line;
    int r = 0;
    int c = 0;
    Position2D pos;

    // Read data
    while (std::getline(inputFile, line))
    {
        if (r == 0)
        {
            m_cols = int(line.size());
        }
        c = 0;
        for (char ch : line)
        {
            if (ch != '\n')
            {
                m_data.push_back(ch);

                if (ch == '#')
                {
                    pos.x = r;
                    pos.y = c;
                    m_walls.insert(pos);
                }
                else if (ch == 'O')
                {
                    pos.x = r;
                    pos.y = c;
                    m_boxes.insert(pos);
                }
            }
            c++;
        }
        r++;
    }
    m_rows = r;

    if (!inputFile.eof())
    {
        std::cerr << "Error: Problem reading the file!\n";
        return;
    }

    std::cout << "Warehouse data successfully loaded.\n";
    std::cout << "Warehouse size: " << m_rows << "x" << m_cols << "\n";
    std::cout << "\n";

    inputFile.close();

    return;
}

void Warehouse::AddBox(Position2D& pos)
{
    m_boxes.insert(pos);
}

void Warehouse::RemoveBox(Position2D& pos)
{
    m_boxes.erase(pos);
}

void Warehouse::DisplayWarehouse()
{
    for (size_t r = 0; r < m_rows; r++)
    {
        for (size_t c = 0; c < m_cols; c++)
        {
            std::cout << m_data[(r * m_cols) + c];
        }
        std::cout << "\n";
    }
    std::cout << "\n";
    return;
}

Position2D Warehouse::GetRobotPosition()
{
    Position2D robotPosition{};
    for (size_t r = 0; r < m_rows; r++)
    {
        for (size_t c = 0; c < m_cols; c++)
        {
            if (m_data[(r * m_cols) + c] == '@')
            {
                robotPosition.x = int(r);
                robotPosition.y = int(c);
            }
        }
    }
    return robotPosition;
}

void Warehouse::PrintBoxCoordinates()
{
    int sum = 0;

    for (const auto& boxPosition : m_boxes)
    {
        sum += boxPosition.x * 100 + boxPosition.y;
    }
    std::cout << "Sum of all box GPS coordinates: " << sum << "\n";
    return;
}

bool Warehouse::IsWall(const Position2D& pos)
{
    if (m_walls.find(pos) != m_walls.end())
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Warehouse::IsBox(const Position2D& pos)
{
    if (m_boxes.find(pos) != m_boxes.end())
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Warehouse::IsEmpty(const Position2D& pos)
{
    if ( !(IsWall(pos)) && !(IsBox(pos)) )
    {
        return true;
    }
    else
    {
        return false;
    }
}

void Warehouse::ExecuteInstruction(const char& instruction,
                                   Robot& robot)
{
    Position2D movementDirection;
    Position2D robotPosition = robot.GetPosition();
    Position2D firstPosition;
    Position2D nextPosition;

    switch (instruction)
    {
    case '<':
        movementDirection = { 0, -1 };
        break;
    case '>':
        movementDirection = { 0, 1 };
        break;
    case 'v':
        movementDirection = { 1, 0 };
        break;
    case '^':
        movementDirection = { -1, 0 };
        break;
    }

    firstPosition = robotPosition + movementDirection;

    if ( IsWall(firstPosition) )
    {
        return;
    }
    else if ( IsEmpty(firstPosition) )
    {
        robot.SetPosition(firstPosition);
        m_data[(firstPosition.x * m_cols) + firstPosition.y] = '@';
        m_data[(robotPosition.x * m_cols) + robotPosition.y] = '.';
        return;
    }
    else
    {
        nextPosition = firstPosition + movementDirection;
        while ( IsBox(nextPosition) )
        {
            nextPosition = nextPosition + movementDirection;
        }
        if ( IsWall(nextPosition) )
        {
            return;
        }
        else
        {
            AddBox(nextPosition);
            m_data[(nextPosition.x * m_cols) + nextPosition.y] = 'O';

            RemoveBox(firstPosition);
            robot.SetPosition(firstPosition);
            m_data[(firstPosition.x * m_cols) + firstPosition.y] = '@';
            m_data[(robotPosition.x * m_cols) + robotPosition.y] = '.';
        }
        return;
    }
}