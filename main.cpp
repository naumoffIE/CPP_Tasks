#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>

#include "task1.h"
#include "task2.h"

using namespace std;

int main()
{
    srand(time(nullptr));

    cout << "===== TASK 1 =====\n\n";

    int l = 2;
    int m = 3;
    int n = 4;

    int*** mtrx = new int** [l];

    for (int i = 0; i < l; i++) {
        mtrx[i] = new int* [m];

        for (int j = 0; j < m; j++) {
            mtrx[i][j] = new int[n];

            for (int k = 0; k < n; k++) {
                mtrx[i][j][k] = rand() % 5;

                cout << mtrx[i][j][k] << " ";
            }
            cout << "\n";
        }
        cout << "\n";
    }
    int z = 3;
    cout << "Searching value: " << z << "\n\n";
    vector<vector<int>> result =
        findElements(
            mtrx,
            l,
            m,
            n,
            z
        );
    if (result.empty())
    {
        cout << "Element not found\n";
    }
    else
    {
        cout << "Coordinates:\n";

        for (const auto& pos : result)
        {
            cout
                << "("
                << pos[0]
                << ", "
                << pos[1]
                << ", "
                << pos[2]
                << ")\n";
        }
    }

    for (int i = 0; i < l; i++)
    {
        for (int j = 0; j < m; j++)
            delete[] mtrx[i][j];

        delete[] mtrx[i];
    }
    delete[] mtrx;

    cout << "\n\n===== TASK 2 =====\n\n";
    int N = rand() % 8 + 3;
    Matrix matrix(N);
    bool clockwise = rand() % 2;
    cout << "Matrix size: "
        << N
        << " x "
        << N
        << "\n";
    if (clockwise)
    {
        cout << "Clockwise spiral\n\n";

        matrix.fillClockwise();
    }
    else
    {
        cout
            << "Counterclockwise spiral\n\n";

        matrix.fillCounterClockwise();
    }
    matrix.print();
    return 0;
}