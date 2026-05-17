#pragma once
#include <vector>

class Matrix
{
private:
    int size;
    std::vector<std::vector<int>> data;

public:
    Matrix(int n);

    void fillClockwise();
    void fillCounterClockwise();

    void print() const;
};