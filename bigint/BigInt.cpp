#include "BigInt.h"

#include <iostream>
#include <iomanip>    // std::setw
#include <limits>
#include <cmath>
#include <climits>
#include <cassert>
#include <cstring>    // memset, memcpy
#include <algorithm>  // std::max

// Native integer types
int puissanceInt(int n)
{
    int p = 1;
    for (int i = 0; i < n; ++i) p *= n;
    return p;
}

int serieInt(int n)
{
    int s = 0;
    for (int k = 1; k <= n; ++k) s += puissanceInt(k);
    return s;
}

long long puissanceLong(int n)
{
    long long p = 1;
    for (int i = 0; i < n; ++i) p *= static_cast<long long>(n);
    return p;
}

long long serieLong(int n)
{
    long long s = 0;
    for (int k = 1; k <= n; ++k) s += puissanceLong(k);
    return s;
}

static int bits_signed_type(std::size_t bytes)
{
    return static_cast<int>(bytes * CHAR_BIT);
}

void test_types_natifs()
{
    std::cout << "=== Native integer types ===\n\n";

    const int b_int = bits_signed_type(sizeof(int));
    const int b_ll  = bits_signed_type(sizeof(long long));

    std::cout << "int size             : " << b_int << " bits\n";
    std::cout << "long long size       : " << b_ll  << " bits\n";
    std::cout << "int max              : " << std::numeric_limits<int>::max() << "\n";
    std::cout << "long long max        : " << std::numeric_limits<long long>::max() << "\n\n";

    const double bits_10_10 = std::ceil(10.0 * std::log2(10.0));
    const double bits_1000_1000 = std::ceil(1000.0 * std::log2(1000.0));

    std::cout << "Bits needed ~ for 10^10       : " << bits_10_10 << " bits (positive value)\n";
    std::cout << "Bits needed ~ for 1000^1000   : " << bits_1000_1000 << " bits (positive value)\n\n";

    std::cout << std::setw(4)  << "n"
              << std::setw(20) << "S(n) as int"
              << std::setw(26) << "S(n) as long long"
              << "\n";

    for (int n = 1; n <= 12; ++n)
    {
        const int si = serieInt(n);
        const long long sll = serieLong(n);

        std::cout << std::setw(4)  << n
                  << std::setw(20) << si
                  << std::setw(26) << sll
                  << "\n";
    }

    std::cout << "\nExpected: S(10) = 10405071317 (does not fit in a 32-bit int).\n\n";
}

// BigInt: constructors, =, ==, +
BigInt::BigInt() : numDigits(0)
{
    std::memset(vals, 0, sizeof(vals));
}

BigInt::BigInt(int n) : numDigits(0)
{
    assert(n >= 0);
    std::memset(vals, 0, sizeof(vals));

    int i = 0;
    while (n > 0)
    {
        assert(i < N);
        vals[i] = static_cast<char>(n % 10);
        n /= 10;
        ++i;
    }
    numDigits = i; // if n == 0, numDigits = 0
}

BigInt::BigInt(long long n) : numDigits(0)
{
    assert(n >= 0);
    std::memset(vals, 0, sizeof(vals));

    int i = 0;
    while (n > 0)
    {
        assert(i < N);
        vals[i] = static_cast<char>(n % 10);
        n /= 10;
        ++i;
    }
    numDigits = i; // if n == 0, numDigits = 0
}

BigInt::BigInt(const BigInt& other) : numDigits(other.numDigits)
{
    std::memcpy(vals, other.vals, sizeof(vals));
}

BigInt& BigInt::operator=(const BigInt& other)
{
    if (this != &other)
    {
        numDigits = other.numDigits;
        std::memcpy(vals, other.vals, sizeof(vals));
    }
    return *this;
}

void BigInt::normalize()
{
    int i = N - 1;
    while (i >= 0 && vals[i] == 0) --i;
    numDigits = i + 1; // if i == -1, numDigits = 0
}

bool BigInt::operator==(const BigInt& other) const
{
    if (numDigits != other.numDigits) return false;

    for (int i = 0; i < numDigits; ++i)
    {
        if (vals[i] != other.vals[i]) return false;
    }
    return true;
}

BigInt BigInt::operator+(const BigInt& other) const
{
    BigInt res;

    const int maxDigits = std::max(numDigits, other.numDigits);
    int carry = 0;

    int i = 0;
    for (; i < maxDigits; ++i)
    {
        int s = carry;
        s += (i < numDigits) ? vals[i] : 0;
        s += (i < other.numDigits) ? other.vals[i] : 0;

        res.vals[i] = static_cast<char>(s % 10);
        carry = s / 10;
    }

    if (carry != 0)
    {
        assert(i < N);
        res.vals[i] = static_cast<char>(carry);
        ++i;
    }

    res.normalize();
    return res;
}

// Single operator<<, compatible with std::setw
std::ostream& operator<<(std::ostream& os, const BigInt& b)
{
    // Width requested by std::setw(w) for THIS insertion
    std::streamsize w = os.width();
    os.width(0); // prevents setw from applying to the first character

    if (w <= 0)
    {
        // Full output
        if (b.numDigits == 0)
        {
            os.put('0');
            return os;
        }
        for (int i = b.numDigits; i-- > 0; )
        {
            os.put(static_cast<char>('0' + b.vals[i]));
        }
        return os;
    }

    // Prints the last w digits (zero-padded on the left if needed)
    if (w > BigInt::N) w = BigInt::N;

    for (std::streamsize i = w; i-- > 0; )
    {
        const int idx = static_cast<int>(i);
        const char digit = (idx < b.numDigits) ? b.vals[idx] : 0;
        os.put(static_cast<char>('0' + digit));
    }
    return os;
}

// Tests
void test_constr()
{
    std::cout << "=== test_constr() ===\n";

    BigInt a;
    BigInt b(14560);
    BigInt c(b);
    BigInt d; d = b;

    std::cout << "a = " << a << "\n";
    std::cout << "b = " << b << "\n";
    std::cout << "c = " << c << "\n";
    std::cout << "d = " << d << "\n";

    assert(b == c);
    assert(b == d);

    BigInt e(0);
    std::cout << "e = " << e << "\n";
    assert(e == a);

    std::cout << "OK\n\n";
}

void test_addition()
{
    std::cout << "=== test_addition() ===\n";

    {
        BigInt b1(100), b2(1), b3(101);
        assert(b1 + b2 == b3);
        assert(b2 + b1 == b3);
    }
    {
        BigInt b1(100), b2(0), b3(100);
        assert(b1 + b2 == b3);
        assert(b2 + b1 == b3);
    }
    {
        BigInt b1(99), b2(1), b3(100);
        assert(b1 + b2 == b3);
        assert(b2 + b1 == b3);
    }

    std::cout << "OK\n\n";
}

// Multiplication
BigInt BigInt::multDigit(char digit) const
{
    assert(0 <= digit && digit <= 9);

    BigInt res;
    if (numDigits == 0 || digit == 0) return res;

    int carry = 0;
    int i = 0;

    for (; i < numDigits; ++i)
    {
        const int p = static_cast<int>(vals[i]) * static_cast<int>(digit) + carry;
        res.vals[i] = static_cast<char>(p % 10);
        carry = p / 10;
    }

    while (carry != 0)
    {
        assert(i < N);
        res.vals[i] = static_cast<char>(carry % 10);
        carry /= 10;
        ++i;
    }

    res.normalize();
    return res;
}

void BigInt::shiftNpos(int n)
{
    assert(n >= 0);
    if (n == 0 || numDigits == 0) return;

    assert(numDigits + n <= N);

    for (int i = numDigits - 1; i >= 0; --i) vals[i + n] = vals[i];
    for (int i = 0; i < n; ++i) vals[i] = 0;

    numDigits += n;
}

BigInt BigInt::operator*(const BigInt& other) const
{
    BigInt temp;

    if (numDigits == 0 || other.numDigits == 0) return temp;

    for (int j = 0; j < other.numDigits; ++j)
    {
        const char digit = other.vals[j];
        BigInt partial = this->multDigit(digit);
        partial.shiftNpos(j);
        temp = temp + partial;
    }

    temp.normalize();
    return temp;
}

void test_mult()
{
    std::cout << "=== test_mult() ===\n";

    {
        BigInt b1(2345), b2(143), b3(335335);
        assert(b1 * b2 == b3);
        assert(b2 * b1 == b3);
    }
    {
        BigInt x(98765), z(0);
        assert(x * z == z);
        assert(z * x == z);
    }
    {
        BigInt x(123456), one(1);
        assert(x * one == x);
        assert(one * x == x);
    }
    {
        BigInt a(999), b(9), c(8991);
        assert(a * b == c);
        assert(b * a == c);
    }

    std::cout << "OK\n\n";
}

// puissanceBigInt / serieBigInt / test_euler48
BigInt puissanceBigInt(int n)
{
    assert(n >= 0);
    if (n == 0) return BigInt(1);

    BigInt result(1);
    BigInt base(n);
    int exp = n;

    while (exp > 0)
    {
        if (exp & 1) result = result * base;

        exp >>= 1;
        if (exp > 0) base = base * base; // avoids a useless final squaring
    }
    return result;
}

BigInt serieBigInt(int n)
{
    assert(n >= 0);

    BigInt s(0);
    for (int k = 1; k <= n; ++k)
    {
        s = s + puissanceBigInt(k);
    }
    return s;
}

void test_euler48()
{
    std::cout << "=== test_euler48() ===\n";

    BigInt s10 = serieBigInt(10);
    BigInt ref(10405071317LL);
    std::cout << "S(10) = " << s10 << "\n";
    assert(s10 == ref);

    BigInt s1000 = serieBigInt(1000);
    std::cout << "Last 10 digits of S(1000): "
              << std::setw(10) << s1000 << "\n";

    std::cout << "OK\n\n";
}
