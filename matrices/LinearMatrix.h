#pragma once
#include "MatrixBase.h"
#include <ostream>
#include <cassert>

class LinearMatrix : public SafeMatrix
{
private:
    // linearized storage
    typevar* data;

    // internal mutable access
    typevar* at(int i, int j) override;

    // display
    void print(std::ostream& str) override;

public:
    // Rule of Three
    LinearMatrix();
    LinearMatrix(int r, int c);
    LinearMatrix(const LinearMatrix& other);
    LinearMatrix& operator=(const LinearMatrix& other);
    ~LinearMatrix();

    // read access
    typevar get(int i, int j) const override;


    // element-wise sum and matrix product with any SafeMatrix
    LinearMatrix add(const SafeMatrix& param) const;
    LinearMatrix mult(const SafeMatrix& param) const;
};