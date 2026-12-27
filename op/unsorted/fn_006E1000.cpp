// Unit:      unsorted/fn_006E1000.cpp
// Functions: 0x006e1160 to 0x006e1f90, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006e1660_object.h"

// HYPOTHESIS: the object at +0x3c of the operation below; only this call is known.
class fn_006e1160_object
{
public:
	bool fn_006e1160(int a1);
};

// HYPOTHESIS: an asynchronous operation (state at +0x30, 0x186a0 while it runs) with a fourth
// virtual; its class is not known.
class fn_006e13c0_owner
{
public:
	virtual ~fn_006e13c0_owner();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	virtual void fn_vfunction3(int a1, int a2);
	void fn_006e13c0(int a1, int a2);

	char				pad04[0x2c];
	int					m30;
	char				pad34[0x8];
	fn_006e1160_object	m3c;
};

// FUNCTION: STARFLEETOP 0x006e13c0
void fn_006e13c0_owner::fn_006e13c0(int a1, int a2)
{
	if (m30 == 0x186a0 && m3c.fn_006e1160(a1))
		fn_vfunction3(a1, a2);
}

// HYPOTHESIS: the constructor writes three 16-bit values; the class's two dwords hold them.
// FUNCTION: STARFLEETOP 0x006e1660
fn_006e1660_object::fn_006e1660_object(unsigned short param_1, unsigned short param_2)
{
	unsigned short* words = reinterpret_cast<unsigned short*>(this);
	words[1] = param_1;
	words[2] = param_2;
	words[0] = param_1;
}
