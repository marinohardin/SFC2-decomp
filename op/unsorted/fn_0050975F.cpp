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

extern char g_008584a2;
void fn_0050975f(int *view);

// HYPOTHESIS: the parameter is an object whose virtual in slot 9 returns flags.
class fn_00509aaf_View {
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual unsigned long vfunction9();
};

// FUNCTION: STARFLEETOP 0x00509aaf
void fn_00509aaf(fn_00509aaf_View *view)
{
	unsigned long flags = view->vfunction9();
	if ((flags & 0x20) != 0 && g_008584a2 != 0 && g_00967bc0 != 0) {
		fn_0050975f((int *)view);
	}
}
