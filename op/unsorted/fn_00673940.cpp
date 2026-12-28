#define TGLPIXFMT_OUT_OF_LINE_DESTRUCTOR
#include "unsorted/tSysMemSurf.h"
#include "Tiger/tpart.h"
#include "Tiger/tsay.h"
#include "unsorted/tUIStage.h"
#include "unsorted/c_tMouseOverBtn_00673ae0_Owner.h"
#include "unsorted/tConnectManager.h"
#include "unsorted/tControl.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980).
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message, ... );

// HYPOTHESIS: the second way of making the connection 0x006739b0 asks for.
bool fn_00674c20( tNotifiee *aNotifiee, const char *aName );
inline void fn_00673a60( tObjBase *object );	// HYPOTHESIS: 0x00673a20 expands it once

// FUNCTION: STARFLEETOP 0x00673940
unsigned char tSysMemSurf::mRestore()
{
	return 1;
}

// MATCH-ONLY: the SDK header defines this inside the class; it is defined here so that the
// unit at this address emits the out-of-line copy.
// FUNCTION: STARFLEETOP 0x00673950
iTruth	tPart::mIsCommon( tPart* otherPart )
{
	return (otherPart==this);
}

// FUNCTION: STARFLEETOP 0x006739b0
bool fn_006739b0( tNotifiee *aNotifiee, const char *aName )
{
	if ( !( g_00c68b94 && g_00c68b94->fn_00671ad0( aNotifiee, aName ) ) && !fn_00674c20( aNotifiee, aName ) )
	{
		if ( !g_00c69414 )
		{
			const char *message = "App could not find '%s' to do connection\n";
			( (fn_006c9980_Message)LogThreadEvent )( message, aName );
			g_00c693a0.mSay( message, aName );
		}
		return false;
	}
	return true;
}

// HYPOTHESIS: the original takes the address of m4c4 after testing for a first child; here it is
// taken before the test, which swaps two registers.
// FUNCTION: STARFLEETOP 0x00673a20
void tMainStage::fn_00673a20()
{
	fn_00673a60( &m4c4 );
}

// FUNCTION: STARFLEETOP 0x00673a60
void fn_00673a60( tObjBase *object )
{
	tVisObject *child = object->field_24;
	while ( child )
	{
		tVisObject *next = child->field_04;
		object->vfunction6( child, 1 );
		fn_00673a60( child );
		delete child;
		child = next;
	}
}

// FUNCTION: STARFLEETOP 0x00673aa0
bool tMainStage::fn_00673aa0( c_tListBox_Base_Event *event )
{
	if ( m534 && field_480 && field_484 && event->field_00 >= 1 && event->field_00 <= 7 )
		return true;
	return tStageBase::vfunction31( event );
}

// FUNCTION: STARFLEETOP 0x00673ae0
void c_tMouseOverBtn_00673ae0_Owner::fn_00673ae0( tObjBase *object )
{
	if ( field_538 )
		( (tControl *)field_538 )->vfunction39();
	field_538 = object;
}
