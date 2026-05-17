#include "task2.h"
#include <iostream>

Matrix::Matrix(int n)
{
    size = n;
    data.resize(size, std::vector<int>(size, 0));
}

void Matrix::fillClockwise()
{
    int top = 0;
    int bottom = size - 1;

    int left = 0;
    int right = size - 1;

    int value = 1;

    while (top <= bottom && left <= right)
    {
        for (int i = left; i <= right; i++)
            data[top][i] = value++;

        top++;

        for (int i = top; i <= bottom; i++)
            data[i][right] = value++;

        right--;

        if (top <= bottom)
        {
            for (int i = right; i >= left; i--)
                data[bottom][i] = value++;

            bottom--;
        }

        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
                data[i][left] = value++;

            left++;
        }
    }
}

void Matrix::fillCounterClockwise()
{
    int top = 0;
    int bottom = size - 1;

    int left = 0;
    int right = size - 1;

    int value = 1;

    while (top <= bottom && left <= right)
    {
        for (int i = top; i <= bottom; i++)
            data[i][left] = value++;

        left++;

        for (int i = left; i <= right; i++)
            data[bottom][i] = value++;

        bottom--;

        if (left <= right)
        {
            for (int i = bottom; i >= top; i--)
                data[i][right] = value++;

            right--;
        }

        if (top <= bottom)
        {
            for (int i = right; i >= left; i--)
                data[top][i] = value++;

            top++;
        }
    }
}

void Matrix::print() const
{
    for (const auto& row : data)
    {
        for (int value : row)
            std::cout << value << "\t";

        std::cout << "\n";
    }
}