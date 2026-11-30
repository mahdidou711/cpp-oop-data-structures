#ifndef SOLVERSUM_H
#define SOLVERSUM_H

#include <vector>

/*
 * SolverSum class
 * ---------------
 * Solves an encoded addition of the form:
 *
 *      word1 + word2 = sum
 *
 * Each letter must be replaced with a different digit.
 *
 * Two modes are available:
 *   - normal mode: plain exhaustive search;
 *   - optimized mode: search with a column-by-column partial check.
 */
class SolverSum {
private:
    // Number of available digits: 0, 1, ..., 9.
    static constexpr int setSize = 10;

    /*
     * Solving mode.
     * false: normal version, used as the reference.
     * true : optimized version.
     */
    bool optimizedMode;

    /*
     * Output mode.
     * false: does not print the solutions, useful for timing.
     * true : prints the solutions found, useful for debugging.
     */
    bool verboseMode;

    // First operand of the addition, stored in reverse order.
    std::vector<char> n1;

    // Second operand of the addition, stored in reverse order.
    std::vector<char> n2;

    // Expected result, stored in reverse order.
    std::vector<char> s;

    // Distinct letters used in the addition.
    std::vector<char> letters;

    /*
     * values[i] holds the digit assigned to letters[i].
     * The value -1 means the letter is not assigned yet.
     */
    std::vector<int> values;

    /*
     * usedDigits[d] is true if digit d is already used.
     * This prevents two different letters from receiving the same digit.
     */
    std::vector<bool> usedDigits;

    // Number of solutions found.
    int solutionCount;

    /*
     * Builds a reversed number from a C string.
     * Example: "SEND" becomes {'D', 'N', 'E', 'S'}.
     */
    void buildReversedNumber(const char* str, std::vector<char>& dest);

    /*
     * Adds a letter to letters only if it is not already present.
     */
    void addLetterIfAbsent(char c);

    /*
     * Used by the normal version.
     * Reads a number back in the natural order of the word.
     */
    void addLettersFromNumber(const std::vector<char>& number);

    /*
     * Normal version: letters are extracted word by word.
     * Example for SEND + MORE = MONEY:
     *   S E N D M O R Y
     */
    void buildLettersByWords();

    /*
     * Optimized version: letters are extracted column by column.
     * Example for SEND + MORE = MONEY:
     *   D E Y N R O S M
     *
     * This order allows the first columns to be checked earlier.
     */
    void buildLettersByColumns();

    /*
     * Returns the maximum length among n1, n2 and s.
     */
    int maxLength() const;

    /*
     * Gets the digit of a given column.
     * If the number has no such column, the digit is taken as 0.
     * If the letter exists but is not assigned yet, the method returns false.
     */
    bool getDigitAtColumn(const std::vector<char>& number,
                          int column,
                          int& digit) const;

    /*
     * Partial check used by the optimized version.
     * Tests the columns that are already fully assigned.
     */
    bool partialCheck() const;

    /*
     * Checks whether a letter starts one of the three numbers.
     * Such a letter cannot be 0.
     */
    bool isLeadingLetter(char c) const;

    /*
     * Returns the index of a letter in the letters vector.
     */
    int indexOfLetter(char c) const;

    /*
     * Returns the digit currently assigned to a letter.
     */
    int digitOf(char c) const;

    /*
     * Converts a number stored in reverse order to an integer.
     */
    long long valueOf(const std::vector<char>& number) const;

    /*
     * Prints a solution if verboseMode is true.
     * main disables this output to keep the display concise.
     */
    void printCurrentSolution(long long v1, long long v2, long long vs) const;

    /*
     * Methods of the backtracking skeleton.
     */
    bool ExplorationIsOver(int niveau);
    bool IsPossible(int choix, int niveau);
    void Include(int choix, int niveau);
    void Exclude(int choix, int niveau);
    void CheckSol(int choix, int niveau);

public:
    /*
     * Constructor.
     * optimized = false: normal version.
     * optimized = true : optimized version.
     * verbose = false  : solution output disabled.
     */
    SolverSum(const char* num1,
              const char* num2,
              const char* sum,
              bool optimized = false,
              bool verbose = false);

    /*
     * Runs the exhaustive search.
     */
    void Backtracking(int niveau);

    /*
     * Returns the number of solutions found.
     */
    int getSolutionCount() const;
};

#endif