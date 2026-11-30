#include "SolverSum.h"

#include <cassert>
#include <cstring>
#include <iostream>

/*
 * SolverSum constructor.
 *
 * The three words are first stored in reverse order.
 * Then, depending on the selected mode, the letters are extracted:
 *   - word by word for the normal version;
 *   - column by column for the optimized version.
 */
SolverSum::SolverSum(const char* num1, const char* num2,const char* sum,bool optimized,bool verbose)
    : optimizedMode(optimized),
      verboseMode(verbose),
      n1(),
      n2(),
      s(),
      letters(),
      values(),
      usedDigits(setSize, false),
      solutionCount(0)
{
    buildReversedNumber(num1, n1);
    buildReversedNumber(num2, n2);
    buildReversedNumber(sum, s);

    if (optimizedMode) {
        buildLettersByColumns();
    } else {
        buildLettersByWords();
    }

    // At most 10 distinct letters can be encoded with the digits 0 to 9.
    assert(letters.size() <= setSize);

    // Each letter has one slot in values.
    values.assign(letters.size(), -1);
}

/*
 * Stores a string in reverse order.
 *
 * Example:
 *   str = "COCA"
 *   dest = {'A', 'C', 'O', 'C'}
 */
void SolverSum::buildReversedNumber(const char* str, std::vector<char>& dest)
{
    const int length = static_cast<int>(std::strlen(str));

    for (int i = length - 1; i >= 0; --i) {
        dest.push_back(str[i]);
    }
}

/*
 * Adds a letter only if it is not already present.
 */
void SolverSum::addLetterIfAbsent(char c)
{
    for (char existing : letters) {
        if (existing == c) {
            return;
        }
    }

    letters.push_back(c);
}

/*
 * Used to build the letter list word by word.
 *
 * Numbers are stored in reverse order, so rbegin/rend are used
 * to read the word back in its natural order.
 */
void SolverSum::addLettersFromNumber(const std::vector<char>& number)
{
    for (auto it = number.rbegin(); it != number.rend(); ++it) {
        addLetterIfAbsent(*it);
    }
}

/*
 * ============================================================
 * Normal version:
 * letters extracted word by word.
 * ============================================================
 */
void SolverSum::buildLettersByWords()
{
    addLettersFromNumber(n1);
    addLettersFromNumber(n2);
    addLettersFromNumber(s);
}

/*
 * ============================================================
 * Optimized version:
 * letters extracted column by column.
 *
 * Since the addition proceeds from right to left, this order allows
 * the first columns to be checked sooner.
 * ============================================================
 */
void SolverSum::buildLettersByColumns()
{
    const int maxLen = maxLength();

    for (int column = 0; column < maxLen; ++column) {
        if (column < static_cast<int>(n1.size())) {
            addLetterIfAbsent(n1[column]);
        }

        if (column < static_cast<int>(n2.size())) {
            addLetterIfAbsent(n2[column]);
        }

        if (column < static_cast<int>(s.size())) {
            addLetterIfAbsent(s[column]);
        }
    }
}

/*
 * Computes the maximum length among the three numbers.
 */
int SolverSum::maxLength() const
{
    int maxLen = static_cast<int>(n1.size());

    if (static_cast<int>(n2.size()) > maxLen) {
        maxLen = static_cast<int>(n2.size());
    }

    if (static_cast<int>(s.size()) > maxLen) {
        maxLen = static_cast<int>(s.size());
    }

    return maxLen;
}

/*
 * Gets the digit of a number at a given column.
 *
 * If the column exceeds the length of the number, the digit is taken as 0.
 * Example: in SEND + MORE = MONEY, column 4 does not exist for SEND.
 */
bool SolverSum::getDigitAtColumn(const std::vector<char>& number,
                                 int column,
                                 int& digit) const
{
    if (column >= static_cast<int>(number.size())) {
        digit = 0;
        return true;
    }

    const int index = indexOfLetter(number[column]);
    assert(index != -1);

    if (values[index] == -1) {
        return false;
    }

    digit = values[index];
    return true;
}

/*
 * ============================================================
 * Partial check.
 *
 * Only checks the columns whose letters are all assigned.
 * If a complete column breaks the addition with carry,
 * the current branch is pruned.
 * ============================================================
 */
bool SolverSum::partialCheck() const
{
    int carry = 0;
    const int maxLen = maxLength();

    for (int column = 0; column < maxLen; ++column) {
        int d1 = 0;
        int d2 = 0;
        int ds = 0;

        const bool ok1 = getDigitAtColumn(n1, column, d1);
        const bool ok2 = getDigitAtColumn(n2, column, d2);
        const bool oks = getDigitAtColumn(s, column, ds);

        /*
         * If a letter of the column is not assigned yet,
         * the column cannot be tested.
         * The branch is therefore kept for now.
         */
        if (!ok1 || !ok2 || !oks) {
            return true;
        }

        const int columnSum = d1 + d2 + carry;

        if ((columnSum % 10) != ds) {
            return false;
        }

        carry = columnSum / 10;
    }

    // Once every column has been checked, no carry may remain.
    return carry == 0;
}

/*
 * Checks whether c is a leading letter.
 *
 * Since words are stored in reverse order, the first letter
 * of the original word is the last element of the vector.
 *
 * Example:
 *   SEND -> {'D', 'N', 'E', 'S'}
 *   so the leading letter is n1.back() = 'S'.
 */
bool SolverSum::isLeadingLetter(char c) const
{
    if (n1.size() > 1 && n1.back() == c) {
        return true;
    }

    if (n2.size() > 1 && n2.back() == c) {
        return true;
    }

    if (s.size() > 1 && s.back() == c) {
        return true;
    }

    return false;
}

/*
 * Finds the index of letter c in letters.
 */
int SolverSum::indexOfLetter(char c) const
{
    for (int i = 0; i < static_cast<int>(letters.size()); ++i) {
        if (letters[i] == c) {
            return i;
        }
    }

    return -1;
}

/*
 * Returns the digit assigned to a letter.
 */
int SolverSum::digitOf(char c) const
{
    const int index = indexOfLetter(c);

    assert(index != -1);
    assert(values[index] != -1);

    return values[index];
}

/*
 * Converts a number stored in reverse order to an integer.
 *
 * Example:
 *   {'D', 'N', 'E', 'S'} becomes D + 10N + 100E + 1000S.
 */
long long SolverSum::valueOf(const std::vector<char>& number) const
{
    long long value = 0;
    long long power = 1;

    for (char c : number) {
        value += digitOf(c) * power;
        power *= 10;
    }

    return value;
}

/*
 * Optional printing of a solution.
 * main disables this output so that only timings are shown.
 */
void SolverSum::printCurrentSolution(long long v1,
                                     long long v2,
                                     long long vs) const
{
    if (!verboseMode) {
        return;
    }

    for (int i = 0; i < static_cast<int>(letters.size()); ++i) {
        std::cout << letters[i] << '=' << values[i] << ' ';
    }

    std::cout << "| " << v1 << " + " << v2 << " = " << vs << '\n';
}

/*
 * End of a branch: every letter has received a digit.
 */
bool SolverSum::ExplorationIsOver(int niveau)
{
    if (niveau == static_cast<int>(letters.size())) {
        CheckSol(0, niveau);
        return true;
    }

    return false;
}

/*
 * Checks whether the digit choix can be assigned to the letter of the current level.
 *
 * Constraints:
 *   1. the digit must not already be used;
 *   2. a leading letter cannot be 0.
 */
bool SolverSum::IsPossible(int choix, int niveau)
{
    if (usedDigits[choix]) {
        return false;
    }

    if (choix == 0 && isLeadingLetter(letters[niveau])) {
        return false;
    }

    return true;
}

/*
 * Temporarily assigns a digit to a letter.
 */
void SolverSum::Include(int choix, int niveau)
{
    values[niveau] = choix;
    usedDigits[choix] = true;
}

/*
 * Undoes the temporary assignment.
 */
void SolverSum::Exclude(int choix, int niveau)
{
    values[niveau] = -1;
    usedDigits[choix] = false;
}

/*
 * Checks a complete assignment.
 */
void SolverSum::CheckSol(int choix, int niveau)
{
    (void)choix;
    (void)niveau;

    const long long v1 = valueOf(n1);
    const long long v2 = valueOf(n2);
    const long long vs = valueOf(s);

    if (v1 + v2 == vs) {
        ++solutionCount;
        printCurrentSolution(v1, v2, vs);
    }
}

/*
 * ============================================================
 * Backtracking.
 *
 * Normal version:
 *   always continues after Include.
 *
 * Optimized version:
 *   after Include, checks the columns already known.
 *   If a column is wrong, the branch is pruned.
 * ============================================================
 */
void SolverSum::Backtracking(int k)
{
    if (ExplorationIsOver(k)) {
        return;
    }

    for (int i = 0; i < setSize; ++i) {
        if (IsPossible(i, k)) {
            Include(i, k);

            if (!optimizedMode || partialCheck()) {
                Backtracking(k + 1);
            }

            Exclude(i, k);
        }
    }
}

/*
 * Returns the number of solutions found.
 */
int SolverSum::getSolutionCount() const
{
    return solutionCount;
}