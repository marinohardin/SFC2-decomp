// Unit:      unsorted/fn_005EADC8.cpp
// Functions: 0x005eadc8 to 0x005eaf85, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/tMetaMapControl.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tGauge.h"
#include "unsorted/tVisObject.h"

// HYPOTHESIS: a std::string at 0x00c391e8 holding the name of the arrow's control; 0x005eae34
// and 0x005eae4a pass it on.
extern std::string g_00c391e8;

// FUNCTION: STARFLEETOP 0x005eae34
void tMovementArrow::fn_005eae34()
{
	fn_004d3331( g_00c391e8.c_str() );
}

// FUNCTION: STARFLEETOP 0x005eae4a
void tMovementArrow::fn_005eae4a()
{
	fn_004d3340( g_00c391e8.c_str() );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005eae60_owner
{
public:
	void fn_005eae60(int a1);

	char	pad00[0x14];
	int	m_14;
};

// FUNCTION: STARFLEETOP 0x005eae60
void fn_005eae60_owner::fn_005eae60(int a1)
{
	m_14 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005eae6a_owner
{
public:
	int * fn_005eae6a();

	char	pad00[0x2c];
	int	m_2c;
};

// FUNCTION: STARFLEETOP 0x005eae6a
int * fn_005eae6a_owner::fn_005eae6a()
{
	return &m_2c;
}

// HYPOTHESIS: the point at +0x40, inside the bytes the header does not yet name.
// FUNCTION: STARFLEETOP 0x005eae6e
const tPoint &tMovementArrow::fn_005eae6e()
{
	return *(const tPoint *)( field_4 + 0x40 - 0x4 );
}

// HYPOTHESIS: the owner is unnamed; the object at +0x58 has a child list whose first tGauge is
// returned.
class fn_005eaf58_owner
{
public:
	tGauge *fn_005eaf58();

	char		pad00[0x58];
	tObjBase	*field_58;
};

// FUNCTION: STARFLEETOP 0x005eaf58
tGauge *fn_005eaf58_owner::fn_005eaf58()
{
	tObjBase *pParent = field_58;
	tGauge *pGauge = 0;
	tObjBase *pChild = pParent->field_24;
	while (pChild && !pGauge) {
		pGauge = dynamic_cast<tGauge *>(pChild);
		pChild = pChild->field_04;
	}
	return pGauge;
}
