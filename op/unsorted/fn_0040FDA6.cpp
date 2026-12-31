// The class is in unsorted/tControlMgr__tEntityControlCreator.h; empty lines keep the line numbers.
#include "unsorted/tControlMgr__tEntityControlCreator.h"


















int fn_0040f9ea(char *a, char *b);

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040fd9a
void fn_0040fd9a()
{
	atexit(fn_004bd431);
}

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
