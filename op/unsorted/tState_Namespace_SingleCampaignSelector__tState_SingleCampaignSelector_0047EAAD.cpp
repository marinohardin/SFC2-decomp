// Unit:      unsorted/tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector_0047EAAD.cpp
// Functions: 0x0047eaad to 0x0047eb5d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tValueI.h"
#include "unsorted/fn_004D3143.h"
#include "Source/states/tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector.h"

// HYPOTHESIS: eight pairs of a control name and its group.
extern const char *g_0084a418[8][2];

// FUNCTION: STARFLEETOP 0x0047eaad
void tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::fn_0047eaad()
{
	for (int i = 0; i < 8; i++)
		fn_004d35e3( g_0084a418[i][0], g_0084a418[i][1], 0 );
	fn_004d35ac( new tValueI<tString>, "VersionString" );
}

// HYPOTHESIS: unbinds what 0x0047eaad binds; it reads no `this`, so it is written as a free
// function.
void fn_0047eb28();

// FUNCTION: STARFLEETOP 0x0047eb28
void fn_0047eb28()
{
	for (int i = 0; i < 8; i++)
		fn_004d35fa( g_0084a418[i][1] );
	delete fn_004d35bf( "VersionString", false );
}

// FUNCTION: STARFLEETOP 0x0047eb5d
void tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::fn_0047eb5d( tListBox_Select *listBox )
{
	tListBox_Select *match;
	if ( listBox == (match = m_0x30) || listBox == (match = m_0x34) || listBox == (match = m_0x38) )
		m_0x3c = match->vfunction71();
	m_0x30->vfunction70( m_0x3c );
	m_0x34->vfunction70( m_0x3c );
	m_0x38->vfunction70( m_0x3c );
	m_0x30->fn_0045f4c2();
	m_0x34->fn_0045f4c2();
	m_0x38->fn_0045f4c2();
}
