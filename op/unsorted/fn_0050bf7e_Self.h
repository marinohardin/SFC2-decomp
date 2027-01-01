//	fn_0050bf7e_Self.h: a timer: whether it runs, when it was started and how long it lasts.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0050bf7e_Self_h
#define fn_0050bf7e_Self_h 1

#include "unsorted/fn_0052486f_Owner.h"

// HYPOTHESIS: the flag and its constructor (0x0052486f) are those of fn_0052486f_Owner: the four
// timers' initializers call it.
struct fn_0050bf7e_Self : fn_0052486f_Owner
{
	float	m04;
	float	m08;
};

#endif	// fn_0050bf7e_Self_h
