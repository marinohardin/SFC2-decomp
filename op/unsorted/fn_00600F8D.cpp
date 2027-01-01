#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/tNotifiee.h"
#include "unsorted/tValueBtn.h"

#include "unsorted/tMedalsPanel.h"
// The class is in unsorted/tMedalsPanel.h; empty lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x00600f8d
void tMetaClientPanel::fn_slot14( long, long, long, long, long, long, long, long )
{
}

// FUNCTION: STARFLEETOP 0x00600f90
void tMedalsPanel::FUN_00600f90( fn_0042a480_object* character )
{
	for ( int i = 0; i < 13; i++ )
	{
		if ( character->FUN_0042a403( i ) )
		{
			FUN_00600fba( i + 1 );
		}
	}
}

// HYPOTHESIS: the string 0x00601054 builds for medal number index (a lookup name); a free
// function that pops its own arguments.
std::string __stdcall fn_00601054( int index );
#include "unsorted/g_00c39f28_Owner.h" // HYPOTHESIS: the control group name, defined in fn_00600BE5.cpp
void fn_004d353e( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00600fba
void tMedalsPanel::FUN_00600fba( int index )
{
	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	tValueBtn* button = dynamic_cast<tValueBtn*>( ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c39f28_Owner::g_00c39f28.c_str(), (long) fn_00601054( index ).c_str() ) );
	button->vfunction21( 1 );
	// HYPOTHESIS: the tVisNotifiee (a tNotifiee) tValueBtn holds at +0x110 (unsorted/tValueBtn.h).
	( (tNotifiee*) ( (char*) button + 0x110 ) )->fn_004a0384();
	button->vfunction13();
	button->vfunction15( true );
}
