#pragma once
#include "MatrixBase.h"
#include <ostream>
#include <cassert>

class DynMatrix : public SafeMatrix
{
private:
    typevar** data;

    typevar* at(int i, int j) override;
    void print(std::ostream& str) override;

    void alloc(int r, int c);
    void dealloc();

public:
    DynMatrix();
    DynMatrix(int r, int c);
    DynMatrix(const DynMatrix& other);
    DynMatrix& operator=(const DynMatrix& other);
    ~DynMatrix();

    typevar get(int i, int j) const override;

    DynMatrix add(const DynMatrix& param) const;
    DynMatrix mult(const DynMatrix& param) const;
};