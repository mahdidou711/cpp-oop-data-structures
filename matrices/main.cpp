#include "DynMatrix.h"
#include "LinearMatrix.h"
#include <iostream>
using namespace std;

void test_LinearMat()
{
    cout << "=== test_LinearMat ===\n";

    LinearMatrix A(2, 3);
    A.fill(1.0f);
    cout << A << endl;

    LinearMatrix B(2, 3);
    B.fill(2.0f);

    LinearMatrix C = A.add(B);
    cout << "A + B:\n" << C << endl; // 3 everywhere

    LinearMatrix M(2, 3);
    M.fill(1.0f);
    LinearMatrix N(3, 2);
    N.fill(2.0f);

    LinearMatrix R = M.mult(N);
    cout << "M * N:\n" << R << endl; // 6 everywhere

    LinearMatrix S;
    {
        LinearMatrix T(2, 2);
        T.fill(7.0f);
        S = T;
    }
    cout << "Deep copy (S):\n" << S << endl;
}

void test_DynMat()
{
    cout << "=== test_DynMat ===\n";

    DynMatrix A(2, 3);
    A.fill(1.0f);
    cout << A << endl;

    DynMatrix B(2, 3);
    B.fill(2.0f);
    DynMatrix C = A.add(B);
    cout << "A + B:\n" << C << endl; // 3 everywhere

    DynMatrix M(2, 3);
    M.fill(1.0f);
    DynMatrix N(3, 2);
    N.fill(2.0f);
    DynMatrix R = M.mult(N);
    cout << "M * N:\n" << R << endl; // 6 everywhere

    DynMatrix S;
    {
        DynMatrix T(2, 2);
        T.fill(7.0f);
        S = T;
    }
    cout << "Deep copy (S):\n" << S << endl;
}

void test_poly()
{
    cout << "=== test_poly ===\n";

    SafeMatrix** s = new SafeMatrix*[2];
    s[0] = new DynMatrix(3,3);
    s[1] = new LinearMatrix(3,3);

    // dynamic dispatch through the base class
    for(int i = 0; i < 2; i++){
        s[i]->fill(i+5);
        cout << *s[i] << endl;
    }

    // mixed-type addition
    LinearMatrix lm(3,3);
    lm.fill(0.5);

    for(int i = 0; i < 2; i++){
        LinearMatrix result = lm.add(*s[i]); // compiles thanks to add(const SafeMatrix&)
        cout << result << endl;
    }

    // release
    delete s[0];
    delete s[1];
    delete[] s;
}

int main()
{
    test_LinearMat();
    test_DynMat();
    test_poly();
    return 0;
}