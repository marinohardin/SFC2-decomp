// Unit:      unsorted/fn_005838FF.cpp
// Functions: 0x005838ff to 0x00583c9d, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "unsorted/fn_00585bde_owner.h"

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: the destructor restated with throw(), as unsorted/fn_00583000.cpp does: the original
// sets no unwind state before calling it. Its body is the one at 0x004296c8.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

tThreadState *fn_005d4c97();

// FUNCTION: STARFLEETOP 0x005838ff
fn_00585bde_owner::fn_00585bde_owner()
	: fAccess( fn_005d4c97()->DefaultThreadObjectUse() ),
	  fValue(),
	  field_24( 0.0f ),
	  field_28( 45 ),
	  field_2c( 25 ),
	  field_30( 100 ),
	  field_34( 0 ),
	  field_38( 0 ),
	  field_3c( 0 ),
	  field_40( 0 ),
	  field_44( 0 ),
	  field_48( 0 ),
	  field_4c( 0 ),
	  field_50( 0 ),
	  field_54( 0 ),
	  field_58( 0 ),
	  field_5c( 0 ),
	  field_60( 0 ),
	  field_64( 0 ),
	  field_68( 0 ),
	  field_6c( 0 ),
	  field_70( 0 ),
	  field_74( 0 ),
	  field_78( 0.0f ),
	  field_7c( 0.0f ),
	  field_80( 0 ),
	  field_84( 0 ),
	  field_88( 0 ),
	  field_8c( 100 ),
	  field_90( 100 ),
	  field_94( 300 ),
	  field_98( 200 ),
	  field_9c( 0 ),
	  field_a0( 0 ),
	  field_a4( 5000 ),
	  field_a8( 5000 ),
	  field_ac( 100 ),
	  field_b0( 1000 ),
	  field_b4( 1000 ),
	  field_b8( 500 ),
	  field_bc( 0 ),
	  field_c0( -10000 ),
	  field_c4( -10000 ),
	  field_c8( -300 ),
	  field_cc( 0 ),
	  field_d0( 1000 ),
	  field_d4( 100 ),
	  field_d8( 1000 ),
	  field_dc( 300 ),
	  field_e0( 0 ),
	  field_e4( 1000 ),
	  field_e8( 300 ),
	  field_ec( 0 ),
	  field_f0( 1000 ),
	  field_f4( 300 ),
	  field_f8( 0 ),
	  field_100( 10000 ),
	  field_104( 0.2f ),
	  field_108( 1.0f ),
	  field_10c( 1.0f ),
	  field_110( 0.2f ),
	  field_114( 0 ),
	  field_118( 300 ),
	  field_11c( 0 ),
	  field_120( 5 ),
	  field_124( "Metaverse" ),
	  field_134( 2 ),
	  field_138( 0.0f ),
	  field_13c( 0.0f ),
	  field_140( 0.0f ),
	  field_144( 0.0f ),
	  field_148( 0 ),
	  field_14c( 1 ),
	  field_150( 15000 ),
	  field_154( 15000 ),
	  field_158( 1.0f ),
	  field_15c( 1.0f ),
	  field_160( 1.0f ),
	  field_164( 20 ),
	  field_168( 10 ),
	  field_16c( 30 ),
	  field_170( 0 ),
	  field_174( -100 ),
	  field_178( 2.0f ),
	  field_17c( 1.6f ),
	  field_180( 0.4f ),
	  field_1a4( 0 ),
	  field_1a8( 1 ),
	  field_1ac( 0 ),
	  field_1b0( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00583be7
fn_00585bde_owner::~fn_00585bde_owner()
{
	fAccess.Enter();
	fAccess.Leave();
}

// FUNCTION: STARFLEETOP 0x00583c5c
void fn_00585bde_owner::fn_00583c5c()
{
	tOptex::tGuard guard( &fAccess );
	fn_00585bde();
	fn_00583c9d();
	guard.Leave();
}
