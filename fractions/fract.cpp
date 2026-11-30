#include <iostream> // standard input/output
#include "fract.h" // fract class definition
#include<cassert> // for assertions

int fract::gid = 0; // initializes the class-wide counter
void fract::print_trace(const char* msg) const {
#ifdef ENABLE_DBG
  std::cout<<msg<<'\n';
#else
  (void)msg; // silences the unused-parameter warning
#endif
}

fract::fract() : num(0), den(1), id(++gid) {
  print_trace("fract::fract() default constructor");
}

fract::fract(int n) : num(n), den(1), id(++gid) {
  print_trace("fract::fract(int n) single-argument constructor");
}

fract::fract(int n, int d) : num(n), den(d), id(++gid) {
  print_trace("fract::fract(int n, int d) two-argument constructor");
  assert(d != 0); // checks that the denominator is not zero
}

fract::fract(const fract& src) : num(src.num), den(src.den), id(++gid) {
  print_trace("fract::fract(const fract& src) copy constructor");
  assert(src.den != 0); // checks that the source denominator is not zero
}

fract& fract::operator=(const fract& src) {
  print_trace("fract& fract::operator=(const fract& src) assignment operator");
  if (this != &src) { // guards against self-assignment
    num = src.num;
    den = src.den;
    assert(src.den != 0); // checks that the source denominator is not zero
  }
  return *this; // returns the current object to allow chaining such as a = b = c;
}

void fract :: print() const {
  print_trace("fract::print() method printing the fraction");
  std::cout<<"#"<<id<<" ["<<num<<"/"<<den<<"]\n";
}

fract::~fract() {
  std::cout<<"fract::~fract() destructor\n\n";
}

int fract::get_num() const {
  std::cout<<"fract::get_num() method returning the numerator\n\n";
  return num;
}

int fract::get_den() const {
  std::cout<<"fract::get_den() method returning the denominator\n\n";
  return den;
}

void fract::set_num(int n) {
  std::cout<<"fract::set_num(int n) method setting the numerator\n\n";
  num = n;
}

void fract::set_den(int d) {
  std::cout<<"fract::set_den(int d) method setting the denominator\n\n";
  assert(d != 0); // checks that the new denominator is not zero
  den = d;
}

int fract::get_id() const {
  print_trace("int fract::get_id() method returning the instance identifier");
  return id;
}
int numerateur(const fract& f) {
  std::cout<<"int numerateur(const fract& f) function returning the numerator of a fraction\n\n";
  return f.get_num();
}

int denominateur(const fract& f) {
    std::cout<<"int denominateur(const fract& f) function returning the denominator of a fraction\n\n";
    return f.get_den();
}
int id(const fract& f) {
  std::cout<<"int id(const fract& f) function returning the instance identifier of a fraction\n\n";
  return f.get_id();
}

