// Unit:      unsorted/tEvtMgr.cpp
// Functions: 0x006930d0 to 0x006933d0, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisObject.h"
#include "unsorted/tEvtMgr.h"

extern int g_00c69418;
extern int g_00c69820;
extern int g_00c69824;

// HYPOTHESIS: the class of the objects an event of type 0x15 owns is not recovered; only its
// virtual destructor in slot 0 is used.
class fn_006933d0_object
{
public:
	virtual ~fn_006933d0_object();
};

// FUNCTION: STARFLEETOP 0x00693120
bool tEvtMgr::vfunction1()
{
	field_04 = true;
	field_08 = 0;
	g_00c69824 = 0;
	g_00c69418 = 0;
	g_00c69820 = 0;
	return true;
}

// FUNCTION: STARFLEETOP 0x006933d0
void tEvtMgr::vfunction4(fn_006932f0_Event *event)
{
	// HYPOTHESIS: the event is the record the visual objects take.
	c_tListBox_Base_Event *record = (c_tListBox_Base_Event *)event;
	if ( record->field_00 == 0x15 )
	{
		delete (fn_006933d0_object *)record->field_04;
		if ( record->field_08 == 7 )
			delete (fn_006933d0_object *)record->field_0C;
	}
}
