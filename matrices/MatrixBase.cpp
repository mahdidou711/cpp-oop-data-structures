#include "LinearMatrix.h"
#include "DynMatrix.h"
#include <cassert>

// ==========================
// LinearMatrix
// ==========================

LinearMatrix::LinearMatrix()
{
    rows = 0;
    cols = 0;
    data = nullptr;
}

LinearMatrix::LinearMatrix(int r, int c)
{
    assert(r >= 0);
    assert(c >= 0);

    rows = r;
    cols = c;

    const int n = rows * cols;
    data = (n > 0) ? new typevar[n] : nullptr;
}

LinearMatrix::LinearMatrix(const LinearMatrix& other)
{
    rows = other.rows;
    cols = other.cols;

    const int n = rows * cols;
    data = (n > 0) ? new typevar[n] : nullptr;

    for (int k = 0; k < n; ++k)
        data[k] = other.data[k];
}

LinearMatrix& LinearMatrix::operator=(const LinearMatrix& other)
{
    if (this == &other)
        return *this;

    delete[] data;

    rows = other.rows;
    cols = other.cols;

    const int n = rows * cols;
    data = (n > 0) ? new typevar[n] : nullptr;

    for (int k = 0; k < n; ++k)
        data[k] = other.data[k];

    return *this;
}

LinearMatrix::~LinearMatrix()
{
    delete[] data;
    data = nullptr;
    rows = 0;
    cols = 0;
}

typevar* LinearMatrix::at(int i, int j)
{
    assert(i >= 0 && i < rows);
    assert(j >= 0 && j < cols);
    return &data[i * cols + j];
}

typevar LinearMatrix::get(int i, int j) const
{
    assert(i >= 0 && i < rows);
    assert(j >= 0 && j < cols);
    return data[i * cols + j];
}



LinearMatrix LinearMatrix::add(const SafeMatrix& param) const
{
    assert(rows == param.getRows());
    assert(cols == param.getCols());

    LinearMatrix res(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            *res.at(i, j) = this->get(i, j) + param.get(i, j);

    return res;
}

LinearMatrix LinearMatrix::mult(const SafeMatrix& param) const
{
    assert(cols == param.getRows());

    LinearMatrix res(rows, param.getCols());
    res.fill(static_cast<typevar>(0));  // fill is provided by SafeMatrix

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < param.getCols(); ++j)
        {
            typevar sum = static_cast<typevar>(0);
            for (int k = 0; k < cols; ++k)
                sum += this->get(i, k) * param.get(k, j);

            *res.at(i, j) = sum;
        }
    }
    return res;
}
void LinearMatrix::print(std::ostream& str)
{
    str << "LinearMatrix (" << rows << "x" << cols << ")\n";
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            str << this->get(i, j);
            if (j + 1 < cols) str << ' ';
        }
        str << '\n';
    }
}

// ==========================
// DynMatrix
// ==========================

DynMatrix::DynMatrix()
{
    rows = 0;
    cols = 0;
    data = nullptr;
}

void DynMatrix::alloc(int r, int c)
{
    rows = r;
    cols = c;

    if (rows == 0 || cols == 0)
    {
        data = nullptr;
        return;
    }

    data = new typevar*[rows];
    for (int i = 0; i < rows; ++i)
        data[i] = new typevar[cols];
}

void DynMatrix::dealloc()
{
    if (!data) return;

    for (int i = 0; i < rows; ++i)
        delete[] data[i];

    delete[] data;
    data = nullptr;
}

DynMatrix::DynMatrix(int r, int c)
{
    assert(r >= 0);
    assert(c >= 0);
    data = nullptr;
    alloc(r, c);
}

DynMatrix::DynMatrix(const DynMatrix& other)
{
    data = nullptr;
    alloc(other.rows, other.cols);

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            *at(i, j) = other.get(i, j);
}

DynMatrix& DynMatrix::operator=(const DynMatrix& other)
{
    if (this == &other)
        return *this;

    dealloc();
    alloc(other.rows, other.cols);

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            *at(i, j) = other.get(i, j);

    return *this;
}

DynMatrix::~DynMatrix()
{
    dealloc();
    rows = 0;
    cols = 0;
}

typevar* DynMatrix::at(int i, int j)
{
    assert(i >= 0 && i < rows);
    assert(j >= 0 && j < cols);
    return &data[i][j];
}

typevar DynMatrix::get(int i, int j) const
{
    assert(i >= 0 && i < rows);
    assert(j >= 0 && j < cols);
    return data[i][j];
}



DynMatrix DynMatrix::add(const DynMatrix& param) const
{
    assert(rows == param.rows);
    assert(cols == param.cols);

    DynMatrix res(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            *res.at(i, j) = this->get(i, j) + param.get(i, j);

    return res;
}

DynMatrix DynMatrix::mult(const DynMatrix& param) const
{
    assert(cols == param.rows);

    DynMatrix res(rows, param.cols);
    res.fill(static_cast<typevar>(0));

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < param.cols; ++j)
        {
            typevar sum = static_cast<typevar>(0);
            for (int k = 0; k < cols; ++k)
                sum += this->get(i, k) * param.get(k, j);

            *res.at(i, j) = sum;
        }
    }
    return res;
}

void DynMatrix::print(std::ostream& str)
{
    str << "DynMatrix (" << rows << "x" << cols << ")\n";
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            str << this->get(i, j);
            if (j + 1 < cols) str << ' ';
        }
        str << '\n';
    }
}