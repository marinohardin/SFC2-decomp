// Unit:      unsorted/__non_rtti_object.cpp
// Functions: 0x00737a25 to 0x00737a47, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "__non_rtti_object.h"















// FUNCTION: STARFLEETOP 0x00737a25
__non_rtti_object::__non_rtti_object(const char* what) : bad_typeid(what)
{
}

// FUNCTION: STARFLEETOP 0x00737a47
__non_rtti_object::__non_rtti_object(const __non_rtti_object& that) : bad_typeid(that)
{
}

// Compiler-made: the class's deleting destructor and its destructor.
// FUNCTION: STARFLEETOP 0x00737a77 ??_G__non_rtti_object@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00737ca1 ??1__non_rtti_object@@UAE@XZ
