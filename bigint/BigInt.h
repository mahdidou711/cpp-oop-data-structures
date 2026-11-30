#ifndef BIGINT_H
#define BIGINT_H

#include <iostream>   // std::ostream

// Native integer types
int puissanceInt(int n);
int serieInt(int n);

long long puissanceLong(int n);
long long serieLong(int n);

void test_types_natifs();

// Arbitrary-precision unsigned integer
class BigInt
{
private:
    static constexpr int N = 3004;

    char vals[N];     // digits, order: units, tens, ...
    int  numDigits;   // 0 means the value is 0

    void normalize();

    // Multiplication helpers
    BigInt multDigit(char digit) const;
    void shiftNpos(int n);

public:
    // Construction, assignment, comparison, addition
    BigInt();
    explicit BigInt(int n);
    explicit BigInt(long long n);

    BigInt(const BigInt& other);
    BigInt& operator=(const BigInt& other);

    bool operator==(const BigInt& other) const;

    BigInt operator+(const BigInt& other) const;

    // Multiplication
    BigInt operator*(const BigInt& other) const;

    // Stream output (supports std::setw)
    friend std::ostream& operator<<(std::ostream& os, const BigInt& b);
};

// Tests
void test_constr();
void test_addition();
void test_mult();

// Free functions
BigInt puissanceBigInt(int n);
BigInt serieBigInt(int n);
void test_euler48();

#endif // BIGINT_H
