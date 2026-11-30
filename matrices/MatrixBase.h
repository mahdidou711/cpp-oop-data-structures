#pragma once
#include <iostream>
#define typevar float

using namespace std;

class SafeMatrix {
private:
    // pointer to a matrix cell
    virtual typevar* at(int i, int j) = 0;

    // used by operator<<
    virtual void print(std::ostream& str) = 0;

protected:
    int rows;
    int cols;

public:
    // returns the value of a matrix cell
    virtual typevar get(int i, int j) const = 0;

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    virtual ~SafeMatrix()=default; ;

    // fill implemented once in the base class
    virtual void fill(typevar val)
    {
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                *at(i, j) = val;
    }

    // stream output operator
    friend std::ostream& operator<<(std::ostream& str, SafeMatrix& paramMat)
    {
        paramMat.print(str);
        return str;
    }
};