//	fn_00525bd0_elem.h: the element of the list 0x00525bd0 inserts into, shared by its two users.
// Evidence:  0x005257b2 fills one and 0x00525bd0 copies its 0x18 bytes (original name unknown)

#ifndef fn_00525bd0_elem_h
#define fn_00525bd0_elem_h 1

#include <list>

// HYPOTHESIS: as fn_00525b71_elem, for the list of 0x00525bd0; 0x18 bytes. The members are what
// 0x005257b2 stores: an entity's ID, two copies of a scaled strength, a value of 0 or 65000, the
// result of 0x005254a3 and a float.
struct fn_00525bd0_elem
{
	int field_00;
	int field_04;
	int field_08;
	int field_0c;
	bool field_10;
	float field_14;
};

#endif // fn_00525bd0_elem_h
