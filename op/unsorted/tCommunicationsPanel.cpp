//	tCommunicationsPanel.cpp: tCommunicationsPanel, a tArea3Panel.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tArea3Panel.h"
#include "unsorted/fn_004D3143.h"

#include "unsorted/tCommunicationsPanel.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tCommunicationsOfficerSystem.h"

extern tEntityMgr g_008e1060;
// HYPOTHESIS: the current time.
extern double g_00c7c148;
// HYPOTHESIS: the states of the panel's four check buttons (controls 0x10081 to 0x10084).
extern char g_0084c5b8[4];
// HYPOTHESIS: the names of the panel's pages, by the officer's field_184.
extern const char *g_0084c5bc[];

long fn_004d338b( long arg1 );

// FUNCTION: STARFLEETOP 0x0048ac48
void tCommunicationsPanel::vfunction2()
{
	fn_004d3331(m_psz04);
	fn_004d3331("CommButtons");
}

// FUNCTION: STARFLEETOP 0x0048ac5e
// FUNCTION: STARFLEETOP 0x0048ac7a
tCommunicationsPanel::~tCommunicationsPanel()
{
	fn_004d3340("CommButtons");
}

// HYPOTHESIS: slot 80 of the ship's systems returns its communications officer: the members
// called on it lie between that class's functions.
// FUNCTION: STARFLEETOP 0x0048acc0
void tCommunicationsPanel::vfunction3(int *param_1)
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	tCommunicationsOfficerSystem *officer = ship ? (tCommunicationsOfficerSystem *)ship->field_0xad4->vfunction81() : 0;

	switch (*param_1)
	{
	// Each of the first three cases falls through to the next, as in the original.
	case 0x1007d:
		g_0084c5b8[0] = (char)fn_004d338b(0x10081);
		if (officer)
			officer->dc_SetMessageFilter(g_0084c5b8[0], g_0084c5b8[1], g_0084c5b8[2], g_0084c5b8[3]);
	case 0x1007e:
		g_0084c5b8[1] = (char)fn_004d338b(0x10082);
		if (officer)
			officer->dc_SetMessageFilter(g_0084c5b8[0], g_0084c5b8[1], g_0084c5b8[2], g_0084c5b8[3]);
	case 0x1007f:
		g_0084c5b8[2] = (char)fn_004d338b(0x10083);
		if (officer)
			officer->dc_SetMessageFilter(g_0084c5b8[0], g_0084c5b8[1], g_0084c5b8[2], g_0084c5b8[3]);
	case 0x10080:
		g_0084c5b8[3] = (char)fn_004d338b(0x10084);
		if (officer)
			officer->dc_SetMessageFilter(g_0084c5b8[0], g_0084c5b8[1], g_0084c5b8[2], g_0084c5b8[3]);
		break;
	case 0x10085:
		if (officer)
			officer->fn_0043b326(0);
		break;
	case 0x10086:
		if (officer)
			officer->fn_0043b326(1);
		break;
	default:
		tArea3Panel::vfunction3(param_1);
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0048adfe
void tCommunicationsPanel::vfunction4()
{
	double now = g_00c7c148;
	if (now - field_10 < 201234.0)
		return;

	fn_0090be9c_type *rate = g_0090be9c;
	field_10 = (double)rate->vfunction7() / (double)rate->field_20 * 109991.0 + now;

	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		tCommunicationsOfficerSystem *officer = (tCommunicationsOfficerSystem *)ship->field_0xad4->vfunction81();
		if (officer)
		{
			const char **name = &g_0084c5bc[officer->field_184];
			if (m_psz04 != *name)
			{
				fn_004d3340(m_psz04);
				fn_004d3340("CommButtons");
				m_psz04 = *name;
				vfunction2();
			}
		}
	}
}
