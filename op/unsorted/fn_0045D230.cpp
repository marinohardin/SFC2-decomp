// Unit:      unsorted/fn_0045D230.cpp
// Functions: 0x0045d230 to 0x0045d50a, 12 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern float g_008438ac[];

// HYPOTHESIS: the symbol table gives these member functions no class; only the members used here
// are declared, and their types are read from the accesses.
class fn_0045d3ad_Object {
public:
	void fn_0045d34b(float value);
	void fn_0045d3ad();
	void fn_0045d3d9();
	void fn_0045d3fd(float value);
	void fn_0045d432(long index);

	char m00[0x30];
	long m30;
	float m34;
	float m38;
	long m3c;
};

// FUNCTION: STARFLEETOP 0x0045d3ad
void fn_0045d3ad_Object::fn_0045d3ad()
{
	if (m3c == 0) {
		m3c = 1;
		m38 = m34;
		m34 = 0.0f;
		fn_0045d34b(g_008438ac[m30]);
	}
}

// FUNCTION: STARFLEETOP 0x0045d3d9
void fn_0045d3ad_Object::fn_0045d3d9()
{
	if (m3c != 0) {
		m3c = 0;
		m34 = m38;
		fn_0045d34b(g_008438ac[m30]);
	}
}

// FUNCTION: STARFLEETOP 0x0045d3fd
void fn_0045d3ad_Object::fn_0045d3fd(float value)
{
	if (value > 0.25f) {
		m34 = value;
	} else {
		m34 = 0.25f;
	}
	fn_0045d34b(g_008438ac[m30]);
}

// FUNCTION: STARFLEETOP 0x0045d432
void fn_0045d3ad_Object::fn_0045d432(long index)
{
	if (index < 0) {
		index = 0;
	} else if (index > 11) {
		index = 11;
	}
	fn_0045d34b(g_008438ac[index]);
}

extern double g_00c7c150;

// HYPOTHESIS: the symbol table gives this member function no class; only the members used here
// are declared, and their types are read from the accesses.
class fn_0045d459_Object {
public:
	void fn_0045d459();
	void fn_0045d500();

	long m00;
	float m04;
	float m08;
	char m0c[0xc];
	double m18;
	double m20;
	double m28;
};

// FUNCTION: STARFLEETOP 0x0045d459
void fn_0045d459_Object::fn_0045d459()
{
	double last = m20;
	double now = g_00c7c150;
	m20 = now;
	double delta = (now - last) * m04;
	m08 = delta;
	m18 += delta;
}

// HYPOTHESIS: a member of the same object as 0x0045d459, which uses the same clock global; only
// the neighbouring address and that global tie them together.
// FUNCTION: STARFLEETOP 0x0045d500
void fn_0045d459_Object::fn_0045d500()
{
	m28 = g_00c7c150;
}
