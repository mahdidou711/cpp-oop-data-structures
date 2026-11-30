#include "fract.h"
#include <iostream>
#include <cassert> 

void test_constructeurs() {
    std::cout<<"test_constructeurs() :\n\n";
    fract f1; // default constructor
    f1.print();
    fract f2(5); // single-argument constructor
    f2.print();
    fract f3(3, 4); // two-argument constructor
    f3.print();

    fract f4(f3); // copy constructor
    f4.print();
    f1 = f2; // assignment operator
    f1.print();
    //fract f5(3, 0); // zero denominator test
    //f5.print();
    
}

void test_set(){
    std::cout<<"getter and setter test :\n\n";
    fract f3(3, 4); // two-argument constructor
    f3.print();
    assert(f3.get_num() == 3); // tests get_num
    assert(f3.get_den() == 4); // tests get_den
    f3.set_num(7); // tests set_num
    assert(f3.get_num() == 7); // checks set_num
    f3.set_den(8); // tests set_den
    assert(f3.get_den() == 8); // checks set_den
    assert(numerateur(f3) == 7); // tests the numerateur function
    assert(denominateur(f3) == 8); // tests the denominateur function
    //f3.set_den(0); // tests set_den with zero
}

void test_counter(){
    std::cout<<"test_counter() :\n\n";
    fract a(1,2);
    a.print();
    fract b(3,4);
    b.print();
    fract c(b);
    c.print();
    assert(a.get_id() == 1); // checks the instance identifier of a
    assert(id(b) == 2); // checks the instance identifier of b
    assert(c.get_id() == 3); // checks the instance identifier of c
}

void test_alloc_dyn(){
    
}

int main() {
    //test_constructeurs();
    //test_set();
    test_counter();
    return 0;

} 

