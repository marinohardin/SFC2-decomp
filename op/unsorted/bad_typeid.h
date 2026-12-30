#ifndef OP_UNSORTED_BAD_TYPEID_H
#define OP_UNSORTED_BAD_TYPEID_H

#include "exception.h"

// The C runtime's class; the inline bodies are what __non_rtti_object's constructors expand.
class bad_typeid : public exception
{
public:
// MATCH-ONLY: the unit that holds the out-of-line copies sets the switch.
#ifdef BAD_TYPEID_OUT_OF_LINE
	bad_typeid(const char* what);
	bad_typeid(const bad_typeid& that);
#else
	bad_typeid(const char* what) : exception(what) {}
	bad_typeid(const bad_typeid& that) : exception(that) {}
#endif
};

#endif
