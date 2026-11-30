#pragma once  // prevents multiple inclusion of the file

#include <algorithm>  // provides std::max
#include <iostream>   // provides std::ostream
#include <vector>     // provides std::vector

template <class T>    // declares a generic type T
class Arbre;          // declares the class before its full definition

template <class T>    // declares a generic type T
std::ostream& operator<<(std::ostream& os, const Arbre<T>& a);  // output operator prototype

template <class T>    // declares a generic type T
class Arbre {         // start of class Arbre (binary tree)

private:              // start of private members
    Arbre<T>* left;   // pointer to the left subtree
    Arbre<T>* right;  // pointer to the right subtree
    T val;            // value stored in the current node

public:               // start of public members
    friend std::ostream& operator<< <>(std::ostream& os, const Arbre<T>& a);  // makes operator<< a friend of the class

    Arbre(const Arbre&) = delete;             // forbids copying
    Arbre& operator=(const Arbre&) = delete;  // forbids assignment

    Arbre(const T& v) : left(nullptr), right(nullptr), val(v) {}  // builds a leaf node

    Arbre(const std::vector<T>& vals, int first, int last)        // builds a balanced tree from a sorted vector
        : left(nullptr), right(nullptr), val(vals[(first + last) / 2]) {  // initializes the members in declaration order
        int mid = (first + last) / 2;                             // computes the middle index

        if (first < mid) {                                        // if there is a left part
            left = new Arbre<T>(vals, first, mid - 1);            // recursively builds the left subtree
        }

        if (mid < last) {                                         // if there is a right part
            right = new Arbre<T>(vals, mid + 1, last);            // recursively builds the right subtree
        }
    }

    T getVal() const { return val; }              // returns the node value
    Arbre<T>* getLeft() const { return left; }    // returns the left subtree
    Arbre<T>* getRight() const { return right; }  // returns the right subtree

    void setVal(const T& v) { val = v; }        // sets the node value
    void setLeft(Arbre<T>* l) { left = l; }     // sets the left pointer
    void setRight(Arbre<T>* r) { right = r; }   // sets the right pointer

    void insert(const T& v) {                   // iterative insertion into a binary search tree
        Arbre<T>* courant = this;               // starts at the current root

        while (true) {                          // loops until the right position is found
            if (v < courant->val) {             // if the value belongs on the left
                if (courant->left == nullptr) { // if the slot is free
                    courant->left = new Arbre<T>(v);  // creates a new node on the left
                    break;                      // ends the insertion
                } else {                        // otherwise
                    courant = courant->left;    // goes down to the left
                }
            } else {                            // otherwise the value goes to the right
                if (courant->right == nullptr) { // if the slot is free
                    courant->right = new Arbre<T>(v); // creates a new node on the right
                    break;                       // ends the insertion
                } else {                         // otherwise
                    courant = courant->right;    // goes down to the right
                }
            }
        }
    }

    void insert_rec(const T& v) {              // recursive insertion
        if (v < val) {                         // if the value belongs on the left
            if (left == nullptr) {             // if the left subtree does not exist
                left = new Arbre<T>(v);        // creates the left node
            } else {                           // otherwise
                left->insert_rec(v);           // continues recursively on the left
            }
        } else {                               // otherwise the value goes to the right
            if (right == nullptr) {            // if the right subtree does not exist
                right = new Arbre<T>(v);       // creates the right node
            } else {                           // otherwise
                right->insert_rec(v);          // continues recursively on the right
            }
        }
    }

    int depth() const {                                         // computes the tree depth
        if (left == nullptr && right == nullptr) {              // if the node is a leaf
            return 1;                                           // its depth is 1
        }

        if (left == nullptr) {                                  // if only the right subtree exists
            return 1 + right->depth();                          // right subtree depth + 1
        }

        if (right == nullptr) {                                 // if only the left subtree exists
            return 1 + left->depth();                           // left subtree depth + 1
        }

        return 1 + std::max(left->depth(), right->depth());     // otherwise takes the larger of the two depths
    }

    void exportToVector(std::vector<T>& param) const {          // exports the values by in-order traversal
        if (left != nullptr) {                                  // if there is a left subtree
            left->exportToVector(param);                        // exports the left subtree first
        }

        param.push_back(val);                                   // then appends the current value

        if (right != nullptr) {                                 // if there is a right subtree
            right->exportToVector(param);                       // finally exports the right subtree
        }
    }

    ~Arbre() {                // destructor
        delete left;          // recursively frees the left subtree
        delete right;         // recursively frees the right subtree
    }
};

template <class T>            // declares a generic type T
std::ostream& operator<<(std::ostream& os, const Arbre<T>& a) {  // prints the tree by in-order traversal
    if (a.left != nullptr) {                                     // if there is a left subtree
        os << *(a.left) << '\n';                                 // prints the left subtree followed by a line break
    }

    os << a.val;                                                 // prints the current value

    if (a.right != nullptr) {                                    // if there is a right subtree
        os << '\n' << *(a.right);                                // prints a line break followed by the right subtree
    }

    return os;                                                   // returns the stream to allow chaining
}