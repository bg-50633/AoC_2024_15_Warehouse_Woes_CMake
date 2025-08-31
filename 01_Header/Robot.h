#ifndef ROBOT_H
#define ROBOT_H

#include <iostream>
#include <vector>
#include <fstream>

struct Position2D
{
    int x;
    int y;

    Position2D(int x_val = 0, int y_val = 0);
};

Position2D operator+(const Position2D& p1, const Position2D& p2);

bool operator<(const Position2D& p1, const Position2D& p2);

class Robot
{
public:
    Robot();

    ~Robot();

    void LoadInstructions(std::string fileName);

    void DisplayPosition();

    void SetPosition(Position2D setPosition);

    const std::vector<char> GetInstructions() const;

    const Position2D GetPosition() const;

private:
    std::vector<char> m_instructions{};
    Position2D m_position;
};
#endif // ROBOT_H