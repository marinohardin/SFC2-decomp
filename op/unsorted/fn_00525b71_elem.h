//	fn_00525b71_elem.h: the element of the list 0x00525b71 inserts into, shared by its two users.
// Evidence:  the 0x1c bytes 0x00525b71 copies and 0x00524dfa fills (original name unknown)

#ifndef fn_00525b71_elem_h
#define fn_00525b71_elem_h 1

#include <list>

// HYPOTHESIS: a ship's entry in a formation. 0x00524dfa clears the 0x1c bytes, then sets the
// ship's ID, the values below and two flags.
struct fn_00525b71_elem
{
	int field_00;
	int field_04;
	int field_08;
	int field_0c;
	int field_10;
	int field_14;
	bool field_18;
	bool field_19;
};

// Defined in unsorted/fn_00525000.cpp; declared here so that it stays a call.
template<> std::list<fn_00525b71_elem>::iterator std::list<fn_00525b71_elem>::insert( iterator _P, const fn_00525b71_elem& _X );

#endif // fn_00525b71_elem_h
