#include "BigInt.h"

int main()
{
    // Native integer types
    test_types_natifs();

    // Construction and addition
    test_constr();
    test_addition();

    // Multiplication
    test_mult();

    // Large power series
    test_euler48();

    return 0;
}
