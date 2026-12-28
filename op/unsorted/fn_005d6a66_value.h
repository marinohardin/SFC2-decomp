//	fn_005d6a66_value.h: a counted pointer in a tree node, released by 0x005d6a66.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d6a66_value_h
#define fn_005d6a66_value_h 1

class fn_0046de63_Object;

// HYPOTHESIS: the value a node of fn_005d92b9_object holds at +0x0c; 0x005d6a66 destroys it
// in place.
class fn_005d6a66_value
{
public:
	void fn_005d6a66();

	fn_0046de63_Object* m_00;
};

#ifdef FN_005D6A66_VALUE_INLINE	// MATCH-ONLY: for the units that expand the body or hold the claimed copy; the others only call it
#include "unsorted/fn_0046de63_Object.h"

// HYPOTHESIS: releases the counted pointer the value holds.
// MATCH-ONLY: VC6 weighs a body before it expands it: with the two locals 0x005d8afc calls it in
// the early return and expands it at the end, as in the original; with a plain test of m_00 it
// expands both.
// FUNCTION: STARFLEETOP 0x005d6a66
inline void fn_005d6a66_value::fn_005d6a66()
{
	fn_0046de63_Object* object = m_00;
	fn_0046de63_Object* none = NULL;
	if( object != none )
	{
		object->fn_0046de63();
	}
}
#endif

#endif
