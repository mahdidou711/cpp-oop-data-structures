#include "SolverSum.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

/*
 * Data of one test case.
 */
struct TestCase {
    const char* name;
    const char* num1;
    const char* num2;
    const char* sum;
};

/*
 * Runs one resolution and returns only the execution time.
 *
 * optimized = false: normal version.
 * optimized = true : optimized version.
 */
double runTest(const TestCase& test, bool optimized)
{
    const auto start = std::chrono::high_resolution_clock::now();

    /*
     * The last argument is false so that solutions are not printed.
     * The goal here is only to compare execution times.
     */
    SolverSum solver(test.num1, test.num2, test.sum, optimized, false);
    solver.Backtracking(0);

    const auto stop = std::chrono::high_resolution_clock::now();

    const std::chrono::duration<double, std::milli> elapsed = stop - start;
    return elapsed.count();
}

int main()
{
    const TestCase tests[] = {
        {"A+A=B", "A", "A", "B"},
        {"COCA+COLA=LOVE", "COCA", "COLA", "LOVE"},
        {"SEND+MORE=MONEY", "SEND", "MORE", "MONEY"}
    };

    std::cout << std::left
              << std::setw(22) << "Addition"
              << std::right
              << std::setw(15) << "Normal(ms)"
              << std::setw(15) << "Optimized(ms)"
              << '\n';

    std::cout << std::string(52, '-') << '\n';

    for (const TestCase& test : tests) {
        const double normalTime = runTest(test, false);
        const double optimizedTime = runTest(test, true);

        std::cout << std::left
                  << std::setw(22) << test.name
                  << std::right
                  << std::setw(15) << std::fixed << std::setprecision(3) << normalTime
                  << std::setw(15) << std::fixed << std::setprecision(3) << optimizedTime
                  << '\n';
    }

    return 0;
}