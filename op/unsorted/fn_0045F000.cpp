// Unit:      unsorted/fn_0045F000.cpp
// Functions: 0x0045f264 to 0x0045fecc, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
#include "unsorted/tVisObject.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"
#include "unsorted/tState_CampaignSelector.h"
#include "unsorted/tSecurityRelayCreator.h"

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

// HYPOTHESIS: what creator.vfunction2 makes; only the slot of its virtual destructor (10) is known.
class fn_0045fe71_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual ~fn_0045fe71_object();
};

// HYPOTHESIS: the class is not known; it replaces the object it holds at +0x100.
class fn_0045fe71_owner
{
public:
	void fn_0045fe71();

	char	pad00[0x100];
	fn_0045fe71_object*	m_100;
};

// FUNCTION: STARFLEETOP 0x0045fe71
void fn_0045fe71_owner::fn_0045fe71()
{
	if ( m_100 )
	{
		delete m_100;
		m_100 = 0;
	}
	tSecurityRelayCreator creator;
	m_100 = (fn_0045fe71_object *)creator.vfunction2();
}
