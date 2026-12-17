// Unit:      unsorted/fn_004C2000.cpp
// Functions: 0x004c2264 to 0x004c2410, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004c2264_owner
{
public:
	void fn_004c2264(int a1, int a2);

	char	pad00[0x20];
	int	m_20;
	int	m_24;
};

// FUNCTION: STARFLEETOP 0x004c2264
void fn_004c2264_owner::fn_004c2264(int a1, int a2)
{
	m_20 = a1;
	m_24 = a2;
}

// HYPOTHESIS: the owner derives from tNotifier (0x006712c0 is called on it); the value at +0x28 is
// set and then notified, the rest is unknown.
class fn_004c2275_owner : public tNotifier
{
public:
	void fn_004c2275(int a1);
	void body_004c2288();

	char	pad18[0x10];
	int	m_28;
};

// FUNCTION: STARFLEETOP 0x004c2275
void fn_004c2275_owner::fn_004c2275(int a1)
{
	m_28 = a1;
	fn_006712c0(6, 0);
}

inline void fn_004c2275_owner::body_004c2288()
{
	fn_006712c0(6, 0);
}

#include "unsorted/fn_004cf594_class.h"

// FUNCTION: STARFLEETOP 0x004c2288
void fn_004cf594_class::fn_004c2288()
{
	((fn_004c2275_owner *)this)->body_004c2288();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004c229e_owner
{
public:
	fn_004c229e_owner * fn_004c229e(int a1);
	int fn_004ce4ea(int);
};

// FUNCTION: STARFLEETOP 0x004c229e
fn_004c229e_owner * fn_004c229e_owner::fn_004c229e(int a1)
{
	fn_004ce4ea(a1);
	return this;
}
