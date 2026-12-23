// Unit:      unsorted/tShieldsPanel.cpp
// Functions: 0x00491c91 to 0x00491e66, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tVisObject.h"

class fn_004d3ef7_object;
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );

// HYPOTHESIS: only the name is known (RTTI); it derives from tVisObject as far as the cast here
// needs.
class tMultiSelGroup : public tVisObject
{
};

// The panel's name: a pointer to a string.
extern const char *g_0084d18c;
// HYPOTHESIS: a global handed to fn_004d3232 as its third argument.
extern long g_00917098;

// HYPOTHESIS: the parameter's type, taken from the base's field_04.
class tShieldsPanel : public tArea6Panel
{
public:
	tShieldsPanel( tBaseWeapon *weapon );
	virtual ~tShieldsPanel();

	int fn_00491d91();

	tMultiSelGroup *field_0c;
};

// FUNCTION: STARFLEETOP 0x00491c91
tShieldsPanel::tShieldsPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d18c;
	field_04 = weapon;
	static fn_0040ce21_type marker( "A6 shields" );
	field_0c = dynamic_cast<tMultiSelGroup *>(
		(tVisObject *)fn_004d3232( (long)"ShieldSelector", (long)"A6_TEMPLATE", g_00917098, 0, 0 ) );
	fn_00491d91();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00491e52_objmc
{
public:
	int fn_004bef1a();
};

class fn_00491e52_owner
{
public:
	int fn_00491e52();
	int fn_00491d91();

	char	pad00[0xc];
	fn_00491e52_objmc *	m_c;
};

// FUNCTION: STARFLEETOP 0x00491e52
int fn_00491e52_owner::fn_00491e52()
{
	m_c->fn_004bef1a();
	return fn_00491d91();
}
