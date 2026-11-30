#pragma once  // prevents multiple inclusion of the file

#include "NoeudListe.h"  // provides the definition of NoeudListe<T>
#include <iostream>      // provides std::ostream

template <class T>       // declares a generic type T
class Liste;             // declares class Liste before its full definition

template <class T>       // declares a generic type T
std::ostream& operator<<(std::ostream& os, const Liste<T>& l);  // output operator prototype

template <class T>       // declares a generic type T
class Liste {            // start of class Liste

private:                 // start of private members
    NoeudListe<T>* tete; // head sentinel
    NoeudListe<T>* fin;  // tail sentinel

public:                  // start of public members
    friend std::ostream& operator<< <>(std::ostream& os, const Liste<T>& l);  // makes operator<< a friend of the class

    Liste(const Liste&) = delete;             // forbids copying to avoid a shallow copy of the pointers
    Liste& operator=(const Liste&) = delete;  // forbids assignment to avoid double deletion

    Liste() : tete(nullptr), fin(nullptr) {   // first sets both pointers to nullptr
        tete = new NoeudListe<T>(nullptr, nullptr, T());  // allocates the head sentinel
        fin  = new NoeudListe<T>(nullptr, nullptr, T());  // allocates the tail sentinel
        tete->setNext(fin);                                  // links the head to the tail
        fin->setPrev(tete);                                  // links the tail to the head
    }

    ~Liste() {                                   // list destructor
        NoeudListe<T>* courant = tete;           // starts at the head sentinel
        while (courant != nullptr) {             // continues while a node remains
            NoeudListe<T>* suivant = courant->getNext();  // saves the next node before deletion
            delete courant;                      // deletes the current node
            courant = suivant;                   // moves to the next node
        }
    }

    NoeudListe<T>* getTete() const { return tete; }  // returns the head sentinel
    NoeudListe<T>* getFin() const { return fin; }    // returns the tail sentinel

    void insertafter(const T& val, NoeudListe<T>* location) {  // inserts a value after the node location
        NoeudListe<T>* suivant = location->getNext();          // gets the node following location
        NoeudListe<T>* nouveau = new NoeudListe<T>(nullptr, nullptr, val);  // creates the new node

        nouveau->setNext(suivant);    // links the new node to the next one
        nouveau->setPrev(location);   // links the new node to the previous one
        location->setNext(nouveau);   // links location to the new node
        suivant->setPrev(nouveau);    // links the next node to the new node
    }

    void insert_first(const T& val) {  // inserts a value at the beginning of the list
        insertafter(val, tete);        // inserts right after the head sentinel
    }

    void insert_last(const T& val) {   // inserts a value at the end of the list
        insertafter(val, fin->getPrev());  // inserts after the last real node
    }
};

template <class T>                     // declares a generic type T
std::ostream& operator<<(std::ostream& os, const Liste<T>& l) {  // defines the list output
    NoeudListe<T>* courant = l.tete->getNext();                  // starts at the first data node

    while (courant != l.fin) {                                   // walks up to the tail sentinel
        os << courant->getVal();                                 // prints the current value
        courant = courant->getNext();                            // moves to the next node
        if (courant != l.fin) {                                  // if elements remain to be printed
            os << '\n';                                          // adds a line break
        }
    }

    return os;                                                   // returns the stream to allow chaining
}