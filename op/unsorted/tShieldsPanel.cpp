// Unit:      unsorted/tShieldsPanel.cpp
// Functions: 0x00491c91 to 0x00491e66, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

class fn_004d3ef7_object;
void fn_004d3306( long arg1 );
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );

// HYPOTHESIS: only the name is known (RTTI); it derives from tVisObject as far as the cast here
// needs.
class tMultiSelGroup : public tVisObject
{
public:
	char fn_004bee26(int n);
	void fn_004bee67(int n);
	void fn_004beea7(int n);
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

// FUNCTION: STARFLEETOP 0x00491d37
// FUNCTION: STARFLEETOP 0x00491d53
tShieldsPanel::~tShieldsPanel()
{
	fn_004d3306( (long) "ShieldSelector" );
}

// FUNCTION: STARFLEETOP 0x00491d91
int tShieldsPanel::fn_00491d91()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		int facing;
		if ((int)field_04 == ship->field_0xad4->vfunction104())
			facing = 1;
		else if ((int)field_04 == ship->field_0xad4->vfunction105())
			facing = 6;
		else if ((int)field_04 == ship->field_0xad4->vfunction106())
			facing = 5;
		else if ((int)field_04 == ship->field_0xad4->vfunction101())
			facing = 4;
		else if ((int)field_04 == ship->field_0xad4->vfunction102())
			facing = 3;
		else
		{
			// HYPOTHESIS: the original set no result on the other paths; eax still holds this value.
			int last = ship->field_0xad4->vfunction103();
			if ((int)field_04 != last)
				return last;
			facing = 2;
		}
		if (field_0c->fn_004bee26(facing))
			field_0c->fn_004beea7(facing);
		else
			field_0c->fn_004bee67(facing);
	}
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

	char	pad00[0xc];
	fn_00491e52_objmc *	m_c;
};

// FUNCTION: STARFLEETOP 0x00491e52
int fn_00491e52_owner::fn_00491e52()
{
	m_c->fn_004bef1a();
	return ((tShieldsPanel *)this)->fn_00491d91();
}
