// Unit:      unsorted/fn_005E9000.cpp
// Functions: 0x005e9002 to 0x005e9f16, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005e907e_owner
{
public:
	int body_005e907e(int a1);
	int fn_005e9f16(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

inline int fn_005e907e_owner::body_005e907e(int a1)
{
	return fn_005e9f16(m_8, 1, a1);
}

#include "unsorted/tMetaClientMapPanel.h"

// FUNCTION: STARFLEETOP 0x005e907e
void fn_005e907e_object::fn_005e907e( long arg )
{
	((fn_005e907e_owner *)this)->body_005e907e(arg);
}

// HYPOTHESIS: a queue like those of unsorted/fn_005F745F.cpp: the destructor pops while the
// count at +0x10 is not zero (0x005e9b49), then frees the block map (0x005d97c1, a body the
// queues share).
class fn_005e95b8_object
{
public:
	~fn_005e95b8_object();
	void fn_005e9b49();
	void fn_005d97c1();

	char	m_00[0x10];
	unsigned int	m_10;
};

// FUNCTION: STARFLEETOP 0x005e95b8
fn_005e95b8_object::~fn_005e95b8_object()
{
	while (m_10 != 0)
		fn_005e9b49();
	fn_005d97c1();
}
