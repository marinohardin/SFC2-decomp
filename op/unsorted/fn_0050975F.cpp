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

// HYPOTHESIS: the global holds an allocator-like object whose second virtual releases a pointer.
class fn_008cc620_Object {
public:
	virtual void vfunction0();
	virtual void vfunction1(void *p);
	virtual void* vfunction2(const char *name, int a, int b, int c);
};

extern fn_008cc620_Object* g_008cc620;

// HYPOTHESIS: three owned pointers followed by an active flag byte.
class fn_00509ba2_Holder {
public:
	void* m_ptr[3];
	char m_active;
	void fn_00509b60();
	void fn_00509ba2();
};

void __stdcall fn_00509bd1(fn_00509ba2_Holder *holder, char *arg);

// FUNCTION: STARFLEETOP 0x00509b60
void fn_00509ba2_Holder::fn_00509b60()
{
	if (m_active == 0) {
		m_active = 1;
		m_ptr[0] = 0;
		m_ptr[1] = g_008cc620->vfunction2("assets/textures/spacedustlight.BMP", 1, 0, 0);
		m_ptr[2] = g_008cc620->vfunction2("assets/textures/spacedustheavy.BMP", 1, 0, 0);
	}
}

// FUNCTION: STARFLEETOP 0x00509ba2
void fn_00509ba2_Holder::fn_00509ba2()
{
	if (m_active != 0) {
		m_active = 0;
		for (int i = 0; i < 3; i++) {
			if (m_ptr[i] != 0) {
				g_008cc620->vfunction1(m_ptr[i]);
				m_ptr[i] = 0;
			}
		}
	}
}

extern fn_00509ba2_Holder g_00967c10;

// FUNCTION: STARFLEETOP 0x00509dff
void fn_00509dff()
{
	g_00967c10.fn_00509ba2();
}

// FUNCTION: STARFLEETOP 0x00509e09
void fn_00509e09(fn_00509aaf_View *view, char arg)
{
	if ((view->vfunction9() & 0x20) != 0) {
		fn_00509bd1(&g_00967c10, &arg);
	}
}
