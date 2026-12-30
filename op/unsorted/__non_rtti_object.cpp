// Unit:      unsorted/__non_rtti_object.cpp
// Functions: 0x00737a25 to 0x00737a47, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "exception.h"

// The C runtime's classes; the inline bodies are what the two constructors expand.
class bad_typeid : public exception
{
public:
	bad_typeid(const char* what) : exception(what) {}
	bad_typeid(const bad_typeid& that) : exception(that) {}
	virtual ~bad_typeid() {}
};

class __non_rtti_object : public bad_typeid
{
public:
	__non_rtti_object(const char* what);
	__non_rtti_object(const __non_rtti_object& that);
};

// FUNCTION: STARFLEETOP 0x00737a25
__non_rtti_object::__non_rtti_object(const char* what) : bad_typeid(what)
{
}

// FUNCTION: STARFLEETOP 0x00737a47
__non_rtti_object::__non_rtti_object(const __non_rtti_object& that) : bad_typeid(that)
{
}
