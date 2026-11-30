#include <iostream>  // provides std::cout and std::endl
#include <vector>    // provides std::vector

#include "Liste.h"   // provides the Liste class definition
#include "Arbre.h"   // provides the Arbre class definition

int main() {  // program entry point
    Liste<int> l;  // creates an empty list of integers

    int x = 5, y = 6, z = 7;  // declares three values to insert into the list
    l.insert_first(y);        // inserts 6 at the beginning of the list
    l.insert_first(x);        // inserts 5 at the beginning, hence before 6
    l.insert_last(z);         // inserts 7 at the end of the list

    std::cout << l << '\n';  // prints the list followed by a single line break

    int vals[] = {3, 1, 5, 4, 8, 7};  // declares the values to insert into the tree
    Arbre<int> a(vals[0]);            // creates the tree root with value 3

    for (int i = 1; i < 6; ++i) {     // iterates over the remaining array values
        a.insert_rec(vals[i]);        // inserts each value recursively
    }

    std::cout << a << '\n';  // prints the tree in order followed by a single line break
    std::cout << "Tree depth: " << a.depth() << std::endl;                 // prints the depth of the whole tree
    std::cout << "Left branch depth: " << a.getLeft()->depth() << std::endl;   // prints the depth of the left branch
    std::cout << "Right branch depth: " << a.getRight()->depth() << std::endl;  // prints the depth of the right branch

    std::vector<int> b;   // declares a vector receiving the sorted tree values
    a.exportToVector(b);  // exports the tree values into the vector by in-order traversal

    for (std::size_t i = 0; i < b.size(); ++i) {  // iterates over the vector without signed/unsigned warnings
        std::cout << b[i];                        // prints the current value
        if (i + 1 < b.size()) {                   // adds a space except after the last element
            std::cout << ' ';
        }
    }
    std::cout << '\n';  // adds a line break after printing the vector

    Arbre<int> balanced(b, 0, static_cast<int>(b.size()) - 1);  // builds a balanced tree from the sorted vector

    std::cout << balanced << '\n';  // prints the balanced tree followed by a single line break
    std::cout << "Tree depth: " << balanced.depth() << std::endl;                 // prints the depth of the balanced tree
    std::cout << "Left branch depth: " << balanced.getLeft()->depth() << std::endl;   // prints the depth of the left branch
    std::cout << "Right branch depth: " << balanced.getRight()->depth() << std::endl;  // prints the depth of the right branch

    return 0;  // ends the program normally
}