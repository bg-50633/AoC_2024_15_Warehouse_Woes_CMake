#include <iostream>
#include <vector>
#include <fstream>

#include"Robot.h"

Position2D::Position2D(int x_val, int y_val)
{
    x = x_val;
    y = y_val;
}

Position2D operator+(const Position2D& p1, const Position2D& p2)
{
    return Position2D(p1.x + p2.x, p1.y + p2.y);
}

bool operator<(const Position2D& p1, const Position2D& p2) 
{
    if (p1.x != p2.x)
    {
        return (p1.x < p2.x);
    }
    else
    {
        return (p1.y < p2.y);
    }
}

Robot::Robot() { std::cout << "Robot object created." << '\n'; }

Robot::~Robot() { std::cout << "Destructing Robot object." << '\n'; }

void Robot::LoadInstructions(std::string fileName)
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
    char ch;
    int charCount = 0;

    while (inputFile.get(ch))
    {
        if (ch != '\n')
        {
            m_instructions.push_back(ch);
            charCount++;
        }
    }

    if (!inputFile.eof())
    {
        std::cerr << "Error: Problem reading the file!\n";
        return;
    }

    std::cout << "Robot instructions successfully loaded.\n";
    std::cout << "Total number of characters read: " << charCount << "\n";
    std::cout << "\n";

    inputFile.close();

    return;
}

void Robot::DisplayPosition()
{
    std::cout << "Current robot position: \n" << "X: " << m_position.x << ", Y: " << m_position.y << "\n";
    std::cout << "\n";
    return;
}

void Robot::SetPosition(Position2D setPosition)
{
    m_position.x = setPosition.x;
    m_position.y = setPosition.y;
    return;
}

const std::vector<char> Robot::GetInstructions() const { return m_instructions; }

const Position2D Robot::GetPosition() const { return m_position; }