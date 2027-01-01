// Unit:      unsorted/fn_0051863F.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

void __stdcall fn_005248bf(float, float);

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e460; its name is not known.
// FUNCTION: STARFLEETOP 0x0051861c
// FUNCTION: STARFLEETOP 0x0051862d
g_0096d858_Owner g_0096e460;

#include "unsorted/g_0096e418_Entry.h"








// FUNCTION: STARFLEETOP 0x0051863f
fn_0051863f_Holder::fn_0051863f_Holder(long a, float b, float c)
{
    fn_005248bf(b, c);
    m4 = a;
    m8 = 0.0f;
}

// HYPOTHESIS: the six shields' arcs, in degrees; the name is not known. The macro is there because
// the manifest tool reads a definition only when its line holds no parenthesis.
#define g_0096e418_VALUE { fn_0051863f_Holder(0, 330.0f, 30.0f), \
    fn_0051863f_Holder(1, 30.0f, 90.0f), fn_0051863f_Holder(2, 90.0f, 150.0f), \
    fn_0051863f_Holder(3, 150.0f, 210.0f), fn_0051863f_Holder(4, 210.0f, 270.0f), \
    fn_0051863f_Holder(5, 270.0f, 330.0f) }
// FUNCTION: STARFLEETOP 0x0051866e
fn_0051863f_Holder g_0096e418[6] = g_0096e418_VALUE;

#include "unsorted/fn_0051872f_Holder.h"

// FUNCTION: STARFLEETOP 0x0051872f
fn_0051872f_Holder::fn_0051872f_Holder()
{
    m0 = -1;
    m4 = 0xff;
    m10 = 0.0f;
    m8 = 7;
}

#include "unsorted/tAIOffensiveOfficer.h"
#include "unsorted/tAIPhaserOfficer.h"
#include "unsorted/tAIPhotonOfficer.h"
#include "unsorted/tAIDisruptorOfficer.h"
#include "unsorted/tAIFusionOfficer.h"
#include "unsorted/tAIHellboreOfficer.h"
#include "unsorted/tAIESGOfficer.h"
#include "unsorted/tAIPPDOfficer.h"
#include "unsorted/tAIPlasmaOfficer.h"
#include "unsorted/tAIDroneOfficer.h"
#include "unsorted/tAIMaulerOfficer.h"
#include "unsorted/tAIHeavyPhaserOfficer.h"
#include "unsorted/tAIESGLanceOfficer.h"
#include "unsorted/taiTRBeamOfficer.h"
#include "unsorted/fn_00524933.h"


// Makes an officer for each kind of weapon and keeps those the ship can use; the heavy weapons'
// officers also go on the list at 0x138.
// FUNCTION: STARFLEETOP 0x00518745
tAIOffensiveOfficer::tAIOffensiveOfficer(int aShipID, tObject_005237dc *aPower)
	: tAIOfficer(aShipID), field_0x9c(-1), field_0xa8(1), field_0xe0(0.0), field_0xe8(0),
	  field_0xf8(0), field_0x174(0), field_0x178(0), field_0x17c(0)
{
	int count = 0;
	field_0x19c = 0;
	for (int i = 0; i < 15; i++)
	{
		field_0xfc[i] = 0;
		field_0x138[i] = 0;
	}

	field_0x174 = new tAIPhaserOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(field_0x174))
	{
		delete field_0x174;
		field_0x174 = 0;
	}
	else
		field_0x138[count++] = field_0x174;

	tAIOfficer *officer = new tAIPhotonOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;
	else
		field_0x138[count++] = officer;

	officer = new tAIDisruptorOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;
	else
		field_0x138[count++] = officer;

	officer = new tAIFusionOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;
	else
		field_0x138[count++] = officer;

	officer = new tAIHellboreOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;
	else
		field_0x138[count++] = officer;

	officer = new tAIESGOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;

	officer = new tAIPPDOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;
	else
		field_0x138[count++] = officer;

	officer = new tAIPlasmaOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;

	officer = new tAIDroneOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;

	officer = new tAIMaulerOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;
	else
		field_0x19c = 1;

	officer = new tAIHeavyPhaserOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;

	officer = new tAIESGLanceOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;

	officer = new taiTRBeamOfficer((int)aPower, fShipID);
	if (!fn_00518cbc(officer))
		delete officer;

	fn_00524933_Entry *entries[6];
	for (int j = 0; j < 6; j++)
		entries[j] = (fn_00524933_Entry *)&g_0096e418[j];
	field_0xf4 = (fn_004afa40_Array *)new fn_00524933(entries, 6);
	field_0x198 = fField0c;
}
