// Unit:      unsorted/fn_0050975F.cpp
// Functions: 0x0050975f to 0x00509e09, 14 in op/UNITS.tsv
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the global holds an object whose second virtual returns its replacement.
class fn_00967bc0_Object {
public:
	virtual void vfunction0();
	virtual fn_00967bc0_Object* vfunction1();
};

extern fn_00967bc0_Object* g_00967bc0;

// FUNCTION: STARFLEETOP 0x00509a9a
void fn_00509a9a()
{
	if (g_00967bc0 != 0) {
		g_00967bc0 = g_00967bc0->vfunction1();
	}
}
