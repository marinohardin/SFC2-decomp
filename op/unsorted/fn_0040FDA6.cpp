// The class is in unsorted/tControlMgr__tEntityControlCreator.h; empty lines keep the line numbers.
#include "unsorted/tControlMgr__tEntityControlCreator.h"


















int fn_0040f9ea(char *a, char *b);

// HYPOTHESIS: __stdcall (the original pops both arguments); it may be a member that ignores this.
// FUNCTION: STARFLEETOP 0x0040fda6
void * __stdcall fn_0040fda6(void *a, char *name)
{
	for (tControlMgr::tEntityControlCreator *p = g_008e07d0; p; p = p->m04)
	{
		if (fn_0040f9ea(p->vfunction2(), name) == 0)
			return p->vfunction1(a);
	}
	return 0;
}
