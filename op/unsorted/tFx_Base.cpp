// Unit:      unsorted/tFx_Base.cpp
// Functions: 0x004ecd72 to 0x004ed256, 11 in op/UNITS.tsv
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/fn_008cc620_object.h"

void fn_00509a9a();
void fn_00509dff();
void fn_005d80e0(void *);
// MATCH-ONLY: these three calls pass nothing, while the symbol table gives 0x005d80e0 one argument.
// HYPOTHESIS: an empty function that several originals were folded into.
typedef void (*fn_005d80e0_NoArg)();

extern tFx_Base *g_0092f470;
extern long g_0092f5fc[7];

// FUNCTION: STARFLEETOP 0x004ecee3
void fn_004ecee3()
{
	static tObject_0040ce21 report("Not-So-Holy Beans");
	fn_00509a9a();
	fn_00509dff();
	tFx_Base *next;
	for (tFx_Base *fx = g_0092f470; fx != 0; fx = next) {
		next = fx->field_04;
		fx->vfunction4();
	}
	((fn_005d80e0_NoArg)fn_005d80e0)();
	((fn_005d80e0_NoArg)fn_005d80e0)();
	((fn_005d80e0_NoArg)fn_005d80e0)();
	for (int i = 0; i < 7; i++) {
		long handle = g_0092f5fc[i];
		if (handle != 0) {
			g_0092f5fc[i] = 0;
			g_008cc620->vfunction1(handle);
		}
	}
}
