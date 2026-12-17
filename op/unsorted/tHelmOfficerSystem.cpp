// Unit:      unsorted/tHelmOfficerSystem.cpp
// Functions: 0x0043b959 to 0x0043c076, 18 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tOfficerSystem.h"

// HYPOTHESIS: only the members the functions here touch; names and types are unknown. The three
// functions with no vftable reference are taken to be members because they lie among this
// class's functions and use its offsets.
class tHelmOfficerSystem : public tOfficerSystem
{
public:
	virtual void vfunction100(long param_1);
	void fn_0043bb91(int param_1);
	int fn_0043bfc1();
	void fn_0043bff8();
	void fn_0043c020();
	virtual float vfunction72();

	char field_b0;
	char field_b1;
	char field_b2;
	char pad_b3;
	float field_b4;
	char field_b8;
	char pad_b9[3];
	float field_bc;
	char pad_c0[0x2c];
	char field_ec;
	char field_ed;
};

// FUNCTION: STARFLEETOP 0x0043bad6
void tHelmOfficerSystem::vfunction100(long param_1)
{
	field_80 = param_1;
	if (param_1 == 5)
		field_b8++;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043bb7d_owner
{
public:
	void fn_0043bb7d(int a1);

	char	pad00[0x140];
	int	m_140;
};

// FUNCTION: STARFLEETOP 0x0043bb7d
void fn_0043bb7d_owner::fn_0043bb7d(int a1)
{
	m_140 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043bb8a_owner
{
public:
	int fn_0043bb8a();

	char	pad00[0x140];
	int	m_140;
};

// FUNCTION: STARFLEETOP 0x0043bb8a
int fn_0043bb8a_owner::fn_0043bb8a()
{
	return m_140;
}

// FUNCTION: STARFLEETOP 0x0043bb91
void tHelmOfficerSystem::fn_0043bb91(int param_1)
{
	field_bc = param_1 >= 1 ? (param_1 - 1) * 0.16666667f : 0.0f;
}

// FUNCTION: STARFLEETOP 0x0043bfc1
int tHelmOfficerSystem::fn_0043bfc1()
{
	return field_ec || field_ed;
}

// FUNCTION: STARFLEETOP 0x0043bff8
void tHelmOfficerSystem::fn_0043bff8()
{
	field_b1 = 0;
	field_b2 = 1;
	field_3c = 0.0f;
	field_40 = 0.0f;
	field_b4 = 1.0f;
}

// FUNCTION: STARFLEETOP 0x0043c057
float tHelmOfficerSystem::vfunction72()
{
	if (field_40 <= 0.0f)
		fn_0043c020();
	return tIndividualShipSystem::vfunction72();
}
