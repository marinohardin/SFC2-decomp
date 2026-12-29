//	tShuttleConversionPanel_0048EDB8.cpp: the shuttle conversion panel's show and hide members.
// Evidence:  page (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tShuttleConversionPanel.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleConversionBase.h"
#include "unsorted/tObject_0092deb4.h"

extern tEntityMgr g_008e1060;
extern bool g_b0090e004;

// HYPOTHESIS: a member of the panel; it lies before its slot 1 and hands the same name to
// fn_004d3340.
// FUNCTION: STARFLEETOP 0x0048edb8
void tShuttleConversionPanel::fn_0048edb8()
{
	fn_004d3340( m_psz04 );
}

// FUNCTION: STARFLEETOP 0x0048edc2
void tShuttleConversionPanel::vfunction2()
{
	if (!g_b0090e004)
	{
		if (!m_60)
			m_psz04 = "A3_ShuttleConversion";
		else
			m_psz04 = "A3_FIGHTERS";
		fn_004d3331( m_psz04 );
		fn_0048edf6();
	}
}

// Passes 0 for the button of each conversion the player's ship can make now, and 1 for the others.
// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
// FUNCTION: STARFLEETOP 0x0048edf6
void tShuttleConversionPanel::fn_0048edf6()
{
	tEntity *ship = (tEntity *)g_008e1060.fn_0042496f( ((tObject_00525081 *)&g_008e1060)->fn_00525081() );
	if (ship)
	{
		tShuttleConversionBase *conversion = fn_004aa2ac( ship, 0, 1 );
		if (conversion && conversion->vfunction3())
			fn_004d34e8( (long)"A3_SUICIDE", (long)"A3_ShuttleConversion", 0 );
		else
			fn_004d34e8( (long)"A3_SUICIDE", (long)"A3_ShuttleConversion", 1 );
		delete conversion;

		conversion = fn_004aa2ac( ship, 0, 3 );
		if (conversion && conversion->vfunction3())
			fn_004d34e8( (long)"A3_SENSORDECOY", (long)"A3_ShuttleConversion", 0 );
		else
			fn_004d34e8( (long)"A3_SENSORDECOY", (long)"A3_ShuttleConversion", 1 );
		delete conversion;

		conversion = fn_004aa2ac( ship, 0, 2 );
		if (conversion && conversion->vfunction3())
			fn_004d34e8( (long)"A3_SCATTERPACK", (long)"A3_ShuttleConversion", 0 );
		else
			fn_004d34e8( (long)"A3_SCATTERPACK", (long)"A3_ShuttleConversion", 1 );
		delete conversion;

		conversion = fn_004aa2ac( ship, 0, 4 );
		if (conversion && conversion->vfunction3() && !gObject_0092deb4->vfunction57())
			fn_004d34e8( (long)"A3_ASSAULT", (long)"A3_ShuttleConversion", 0 );
		else
			fn_004d34e8( (long)"A3_ASSAULT", (long)"A3_ShuttleConversion", 1 );
		delete conversion;
	}
}
