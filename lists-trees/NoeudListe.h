#pragma once  // prevents multiple inclusion of this file

template <class T> class NoeudListe{  // declares the generic class NoeudListe (list node)

private:
	NoeudListe* prev;  // pointer to the previous node
	NoeudListe* next;  // pointer to the next node
	T val;             // value stored in the node

public:

	NoeudListe(NoeudListe* p, NoeudListe* n, const T& v){  // node constructor
		prev = p;   // initializes the pointer to the previous node
		next = n;   // initializes the pointer to the next node
		val = v;    // initializes the stored value
	}

	void setNext(NoeudListe* n){ next = n;}     // sets the pointer to the next node
	void setPrev(NoeudListe* p){ prev = p;}     // sets the pointer to the previous node
	void setVal(const T& v){ val = v;}          // sets the stored value

	NoeudListe* getNext(){ return next;}  // returns the pointer to the next node
	NoeudListe* getPrev(){ return prev;}  // returns the pointer to the previous node
	T getVal(){ return val;}              // returns the stored value

};  // end of class NoeudListe