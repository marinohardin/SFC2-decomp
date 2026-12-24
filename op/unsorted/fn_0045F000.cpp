// Unit:      unsorted/fn_0045F000.cpp
// Functions: 0x0045f264 to 0x0045fecc, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
#include "unsorted/tVisObject.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"
#include "unsorted/tState_CampaignSelector.h"

// HYPOTHESIS: three pairs of a control name and its group, then two value names, as in
// tState_GameBrowser's tables.
extern const char *g_008440d0[];
extern const char *g_008440e8[];

namespace tState_Namespace_CampaignSelector
{

// A member although it never reads ecx: 0x0045e70f loads the state into ecx for the call. It
// registers a screen's controls and values, as 0x00465f9e does for the game browser.
// FUNCTION: STARFLEETOP 0x0045f264
void tState_CampaignSelector::fn_0045f264()
{
	for (const char **p = g_008440d0; (int)p < (int)(g_008440d0 + 6); p += 2)
		fn_004d35e3( p[0], p[1], 0 );

	fn_004d35ac( new tValueI<tString>, "VersionString" );
	fn_004d35ac( new tValueI<tString>, g_008440e8[0] );
	fn_004d35ac( new tValueI<tString>, g_008440e8[1] );
}

}

// Hands the object's rectangle to its parent when it has one and the rectangle is not empty.
// HYPOTHESIS: a member of tVisObject. The address sits in tVarButtonGroup's vftable, but
// tListBox_Base, tScrollBar and tMetaMapControl call it directly on themselves, so it belongs
// to a base they share.
// FUNCTION: STARFLEETOP 0x0045f4c2
void tVisObject::fn_0045f4c2()
{
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
}
