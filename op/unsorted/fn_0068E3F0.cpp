// Unit:      unsorted/fn_0068E3F0.cpp
// Functions: 0x0068e3f0 to 0x0068edd0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: a vector of 0x54-byte elements whose destructor is 0x0068e4e0; not identified.
class fn_0068e4e0
{
public:
	~fn_0068e4e0();
	char pad[0x54];
};

class fn_0068ed40_Vec
{
public:
	void fn_0068ed40();
	int m0;
	fn_0068e4e0* m4;
	fn_0068e4e0* m8;
	fn_0068e4e0* mc;
};

// FUNCTION: STARFLEETOP 0x0068ed40
void fn_0068ed40_Vec::fn_0068ed40()
{
	fn_0068e4e0* end = m8;
	for (fn_0068e4e0* p = m4; p != end; ++p)
		p->~fn_0068e4e0();
	operator delete(m4);
	mc = m8 = m4 = 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0068edd0_owner
{
public:
	int * fn_0068edd0();

	char	pad00[0x28];
	int	m_28;
};

// FUNCTION: STARFLEETOP 0x0068edd0
int * fn_0068edd0_owner::fn_0068edd0()
{
	return &m_28;
}
