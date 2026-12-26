#if !defined( fn_0050cc11_entry_h )
#define fn_0050cc11_entry_h

#include <list>

#include "unsorted/fn_0050cc11_type.h"
#include "unsorted/fn_0050de56_element.h"

// MATCH-ONLY: fn_0050de56_element under a name of its own, for the entry's list below. 0x0050d0fa
// builds that list, and the list's node allocation (0x0050de91) is claimed as a free function, so
// the call names the library's member; with the element's own name two units would each emit it.
struct fn_0050cc11_entry_element : public fn_0050de56_element
{
};

// HYPOTHESIS: an entry of fn_0050cc11_type's list at +0x18, 0x1c bytes by the allocation in
// 0x0050d0fa: the numbers of the two objects it links, a kind, its names, and two objects.
struct fn_0050cc11_entry
{
	fn_0050cc11_entry( unsigned short param_1, unsigned short param_2, long param_3, fn_0050cc11_type *param_4, fn_0050cc11_type *param_5 )
	{
		field_0 = param_1;
		field_2 = param_2;
		field_4 = param_3;
		field_14 = param_4;
		field_18 = param_5;
	}

	unsigned short							field_0;
	unsigned short							field_2;
	long									field_4;
	std::list<fn_0050cc11_entry_element>	field_8;	// of fn_0050de56_element (0x0050d0fa)
	fn_0050cc11_type						*field_14;
	fn_0050cc11_type						*field_18;
};

typedef char fn_0050cc11_entry_size_is_0x1c[ sizeof( fn_0050cc11_entry ) == 0x1c ? 1 : -1 ];

#endif
