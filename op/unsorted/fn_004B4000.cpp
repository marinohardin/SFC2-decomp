// Unit:      unsorted/fn_004B4000.cpp
// Functions: 0x004b4018 to 0x004b49d6, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004b550b_owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_0046aa46_view.h"
#include "unsorted/tApp3dBase.h"

// MATCH-ONLY: both constructors are inline in the original; unsorted/tValueBase.h declares them out
// of line for other units' sake. Only with both inline here does VC6 call tValueI<tString>'s
// constructor (0x0043d2ef) for the first value below and expand it for the other two.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

// HYPOTHESIS: the analysis named this for the value constructors it inlines; it constructs the
// object that owns them, whose offsets and page are those of 0x004b550b's class.
// FUNCTION: STARFLEETOP 0x004b4046
fn_004b550b_owner::fn_004b550b_owner( tState_Namespace_Tactical::tState_Tactical *state )
{
	SetDouble( &m_d0, 0.0 );
	m_04 = false;
	m_b1 = false;
	m_fc = false;
	m_10c = false;
	m_fd = false;
	m_1f0 = -1;
	m_18 = false;
	m_b4 = -1;
	m_1e8 = false;
	SetDouble( &m_b8, 0.0 );
	SetDouble( &m_c0, 0.0 );
	m_208 = false;
	m_1ec = state;
	m_108 = 2;
	m_68 = 0;
	m_08 = 0;
	m_0c = 0;
	m_10 = 0;
	m_14 = 0;
	m_e4 = 0;
	m_e8 = 0;
	m_ec = 0;
	m_f0 = 0;
	m_f4 = 0;
	m_f8 = 0;
	m_110 = 0;
	fn_004d35ac( &m_128, "PlayerGameTime" );
	fn_004d35ac( &m_168, "PlayerEventTime" );
	fn_004d35ac( &m_1a8, "TacticalChatText" );
	m_1f4 = true;
	m_1f6 = 0;
	m_1f7 = false;
	m_1f5 = true;
	// The accessor hands the current view back as an integer.
	tView3D *view = (tView3D *) fn_0046aa46();
	if ( view )
		view->mGetViewport( &m_1f8.right, &m_1f8.bottom, &m_1f8.left, &m_1f8.top );
	else
		m_1f8 = *(fn_004b7f9e_Rect *) m_1ec->field_1f0;
	m_d8 = -1;
	m_dc = -1;
	m_e0 = -1;
	m_124 = 0;
}
