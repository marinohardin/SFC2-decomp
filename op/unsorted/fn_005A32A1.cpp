// Unit:      unsorted/fn_005A32A1.cpp
// Functions: 0x005a32a1 to 0x005a3804, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/Settings.h"
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005a32a1_Object.h"
#include "unsorted/fn_005c799e_Object.h"
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a3295 _$E21
fn_004bd431_Object g_005a3295_object;

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp). 0x005a359f sets no unwind state before the call, so the compiler
// knew it cannot throw; here that takes the throw().
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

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

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005a32a1
fn_005a32a1_Object::fn_005a32a1_Object()
	: field_00( fn_005d4c97()->DefaultThreadObjectUse() ),
	field_54( 0 ),
	field_58( 0 ),
	field_5c( 0 ),
	field_60( 1.0f ),
	field_64( 0.5f ),
	field_208( 0 ),
	field_20c( 1 ),
	field_210( 0.0f ),
	field_214( 0.0f ),
	field_238( 0 )
{
}

// FUNCTION: STARFLEETOP 0x005a359f
fn_005a32a1_Object::~fn_005a32a1_Object()
{
	field_00.Enter();
	field_00.Leave();
}

// FUNCTION: STARFLEETOP 0x005a37c3
void fn_005a32a1_Object::fn_005a37c3()
{
	tOptex::tGuard guard( &field_00 );
	((fn_005c799e_Object*)this)->fn_005c7baf();
	fn_005a3804();
	guard.Leave();
}

// MATCH-ONLY: the numeric lists are declared as fn_005717f7_vector for the name of their destructor;
// the casts give each call the list type it takes.
// FUNCTION: STARFLEETOP 0x005a3804
void fn_005a32a1_Object::fn_005a3804()
{
	tOptex::tGuard guard( &field_00 );
	fn_005d481f()->GetList( "Score/Rank", (std::vector< long >*)&field_24, &field_14 );
	fn_005d481f()->GetList( "Score/VictoryLevels", (std::vector< float >*)&field_44, &field_34 );
	fn_005d481f()->GetValue( "Score/Rating/FermiTemp", &field_60 );
	fn_005d481f()->GetValue( "Score/Rating/StartingHumanRating", (long*)&field_54 );
	fn_005d481f()->GetValue( "Score/Rating/StartingAIRating", (long*)&field_58 );
	fn_005d481f()->GetValue( "Score/Rating/MaximumGain", (long*)&field_5c );
	fn_005d481f()->GetValue( "Score/Hex/WinThreshold", &field_64 );
	fn_005d481f()->GetValue( "Score/RankNames/Ensign", &field_68 );
	fn_005d481f()->GetValue( "Score/RankNames/Lieutenant", &field_78 );
	fn_005d481f()->GetValue( "Score/RankNames/LieutenantCommander", &field_88 );
	fn_005d481f()->GetValue( "Score/RankNames/Captain", &field_98 );
	fn_005d481f()->GetValue( "Score/RankNames/Commodore", &field_a8 );
	fn_005d481f()->GetValue( "Score/RankNames/RearAdmiral", &field_b8 );
	fn_005d481f()->GetValue( "Score/RankNames/Admiral", &field_c8 );
	fn_005d481f()->GetValue( "Score/RankNames/FleetAdmiral", &field_d8 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Federation", &field_e8 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Klingon", &field_f8 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Romulan", &field_108 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Lyran", &field_118 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Hydran", &field_128 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Gorn", &field_138 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/ISC", &field_148 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Mirak", &field_158 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/Orion", &field_168 );
	fn_005d481f()->GetValue( "MetaMap/FullEmpireNames/NeutralRace", &field_1f8 );
	fn_005d481f()->GetValue( "Time/Clock/TimeStopWhenInTactical", (long*)&field_208 );
	fn_005d481f()->GetValue( "Score/General/TurnFrequency", (long*)&field_20c );
	fn_005d481f()->GetValue( "MetaMap/Politics/AllyRatio", &field_210 );
	fn_005d481f()->GetValue( "MetaMap/Politics/NeutralRatio", &field_214 );
	fn_005d481f()->GetList( "MetaMap/PoliticalTensionInc", (std::vector< long >*)&field_228, &field_218 );
	guard.Leave();
}
