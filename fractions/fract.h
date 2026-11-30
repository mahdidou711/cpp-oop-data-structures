#pragma once
#include <iostream>
#define ENABLE_DBG



class fract {
  private:
    int num; // Numerator
    int den; // Denominator
    int id; // Instance identifier
    static int gid; // Class-wide counter
    void print_trace(const char* msg) const; // Prints debug trace messages
  public:
    fract(); // Default constructor
    ~fract(); // Destructor
    fract(const fract& src); // Copy constructor
    fract& operator=(const fract& src); // Assignment operator
    fract(int n); // Single-argument constructor
    fract(int n, int d); // Two-argument constructor
    void print() const; // Prints the fraction
    int get_num() const; // Returns the numerator
    int get_den() const; // Returns the denominator
    void set_num(int n); // Sets the numerator
    void set_den(int d); // Sets the denominator
    int get_id() const; // Returns the instance identifier

  };
int numerateur(const fract& f); // Returns the numerator of a fraction
int denominateur(const fract& f); // Returns the denominator of a fraction
int id(const fract& f); // Returns the instance identifier of a fraction


