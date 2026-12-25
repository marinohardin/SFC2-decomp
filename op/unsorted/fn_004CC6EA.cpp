// Unit:      unsorted/fn_004CC6EA.cpp
// Functions: 0x004cc6ea to 0x004ccb97, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tSFCStatic.h"

#include "unsorted/tSFCPushBtn.h"
#include "unsorted/tHKButton.h"
#include "unsorted/tHKEntry.h"
#include "unsorted/t_004ce41b.h"
#include "unsorted/fn_004c229e_owner.h"
#include "Tiger/tgStrMgr.h"
#include "Tiger/tsay.h"

extern tStrMgrCore g_0092e458;
extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
void LogThreadEvent( char*, long );
typedef void (*fn_006c9980_Message)( const char *message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

// 0x004cc7fa (ret 4) is the vector deleting destructor of the array the member holds: elements of
// 0x1c bytes, each ended by 0x004ce434. The element class is not known; it is declared only to make
// the call.
class fn_004cc7fa_Element
{
public:
	void *fn_004cc7fa( unsigned int flags );
};

// FUNCTION: STARFLEETOP 0x004cc845
fn_004cc845_Member::~fn_004cc845_Member()
{
	if ( m_field0 )
	{
		((fn_004cc7fa_Element *)m_field0)->fn_004cc7fa( 3 );
		m_field0 = 0;
	}
	m_field4 = 0;
}

// Builds one entry for each string of the group named by the text, up to count of them.
// FUNCTION: STARFLEETOP 0x004cc85e
void fn_004cc845_Member::fn_004cc85e( int param_1, int param_2, char *text, int count )
{
	this->~fn_004cc845_Member();
	int number = 0;
	int index = g_0092e458.mGetStringIndex( text );
	if ( index )
		number = g_0092e458.mGetNumElements( index );
	m_field4 = number < count ? number : count;
	if ( m_field4 )
	{
		m_field0 = (int)new t_004ce41b[ m_field4 ];
		if ( m_field0 == 0 )
		{
			if ( !g_00c69414 )
			{
				const char *message = "Out of memory.\n";
				( (fn_006c9980_Message)LogThreadEvent )( message );
				g_00c693a0.mSay( message );
			}
			return;
		}
		int i;
		for ( i = 0; i < m_field4; i++ )
		{
			const tString *string = &g_0092e458.mGetGrpStr( index, i );
			if ( string == 0 )
				break;
			( (fn_004c229e_owner *)m_field0 )[ i ].fn_004ce447( *string, param_1, param_2 );
		}
		if ( i != m_field4 )
		{
			m_field4 = i;
			if ( i == 0 )
				this->~fn_004cc845_Member();
		}
	}
}

// HYPOTHESIS: a factory for tSFCPushBtn; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004ccb2d
tSFCPushBtn *fn_004ccb2d()
{
	return new tSFCPushBtn;
}

// HYPOTHESIS: a free function that makes a tSFCStatic; the type it returns is a guess (no
// caller's use of the result has been read).
// FUNCTION: STARFLEETOP 0x004ccb62
tSFCStatic *fn_004ccb62()
{
	return new tSFCStatic;
}

// Moves the mark from the last entry to the one whose centre lies inside this button.
// FUNCTION: STARFLEETOP 0x004ccb97
void tHKButton::vfunction43( tPoint pt )
{
	if ( g_00925540 )
	{
		tHKEntry *last = g_00925540;
		last->field_bc = false;
		last->fn_0045f4c2();
	}
	if ( field_178 == 0 && field_0C )
	{
		for ( tObjBase *child = field_0C->field_24; child && field_178 == 0; child = child->field_04 )
		{
			tHKEntry *entry = dynamic_cast<tHKEntry *>( child );
			if ( entry )
			{
				int y = ( entry->field_34.bottom + entry->field_34.top ) / 2;
				int x = ( entry->field_34.right + entry->field_34.left ) / 2;
				if ( field_34.top < y && field_34.bottom > y && field_34.left < x && field_34.right > x )
					field_178 = entry;
			}
		}
	}
	tHKEntry *marked = field_178;
	if ( marked )
	{
		marked->field_bc = true;
		marked->fn_0045f4c2();
	}
	g_00925540 = field_178;
	tPushBtnBase::vfunction43( pt );
}
