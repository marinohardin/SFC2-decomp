#include <ctype.h>
#include "unsorted/tFleetEntry.h"
#include "tEntity.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "Tiger/tgStrMgr.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: a global string manager, as in tSFCStatic.cpp.
extern tStrMgrCore g_0092e458;

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration of a static with an empty destructor (0x004bd431), at the
// start of the object; written as a function.
// FUNCTION: STARFLEETOP 0x004c2461
void fn_004c2461()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x00925110; its name is not known.
// FUNCTION: STARFLEETOP 0x004c2488
tMatrix g_00925110;

// FUNCTION: STARFLEETOP 0x004c249a
tFleetEntry *fn_004c249a()
{
	return new tFleetEntry;
}

// HYPOTHESIS: the text of a ship in the fleet panel: the local player's race adjective, the
// ship's hull type without its race prefix, and its name without the "HMS " kind of prefix or
// the registry number.
// FUNCTION: STARFLEETOP 0x004c24cf
tString fn_004c24cf(tObject_0042496f *pFleet)
{
	tString sText;
	int nGroup = g_0092e458.mGetStringIndex("FleetAdjustments");
	int nRace = gObject_0092deb4->vfunction39();
	if (nGroup && nRace < g_0092e458.mGetNumElements(nGroup))
		sText = g_0092e458.mGetGrpStr(nGroup, nRace);
	else
		sText = "";
	sText += pFleet->field_0x87d + 2;
	sText += " ";

	int nStart = 0;
	// HYPOTHESIS: tObject_0042496f and fn_004e2b02_ship_type are one class (0x0042496f returns
	// both); only the second declares slot 42 with its result, the ship's name.
	tString sName(((fn_004e2b02_ship_type *)pFleet)->vfunction42());
	if (sName.find("GCS ") == -1 && sName.find("IKV ") == -1 &&
	    sName.find("RIS ") == -1 && sName.find("HMS ") == -1) {
		if (isdigit(sName.mCharStr()[0]))
			nStart = sName.find(" ") + 1;
	} else {
		nStart = 4;
	}
	sText += sName.substr(nStart);
	return sText;
}
