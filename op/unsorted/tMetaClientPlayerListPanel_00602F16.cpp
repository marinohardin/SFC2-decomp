// Unit:      unsorted/tMetaClientPlayerListPanel_00602F16.cpp
// Functions: 0x00602f16 to 0x00602f16, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include "Common/Thread/Optex.h"
#define TMETACLIENTPLAYERLISTPANEL_WITH_BASES
#include "unsorted/tMetaClientPlayerListPanel.h"
#include "unsorted/tAccessPointer_0060422e.h"
#define FN_0060A54D_CLASS_NAMES
#define FN_0060A54D_CLASS_EMPIRE_NAME
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/tServerWatchdog.h"

// The SDK's inline tOptex destructor, as in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
// MATCH-ONLY: the SDK declares no throw(); the original sets no unwind state before the call.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// Copies the first string without the characters of the second (unsorted/fn_005C8CAF.cpp).
std::string __cdecl fn_005c8caf( const std::string & a1, const std::string & a2 );

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Claimed in unsorted/fn_0053F000.cpp (0x0053f34e) and unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as in
// unsorted/tPlayerInfoPanel_005FECA4.cpp.
template<> inline tAccessPointer< std::vector< tServCharacter::tShipCache >, tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// second, third and fourth streams' `vbase destructor' (0x00401fd2) stays a call, as in the
// original; what used that budget is not recovered.
inline int fn_00602f16_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// HYPOTHESIS: writes what is known of a character as messages: a name for a number of it, its own
// name and another number, then the empire, the prestige and a line for each ship.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) and the folded getter of the
// string at +0x34 (0x0058b23f) by the symbols they are claimed with.
// FUNCTION: STARFLEETOP 0x00602f16
void tMetaClientPlayerListPanel::fn_00602f16( tClientCharacter* param_1 )
{
	fn_0042a480_object* character = (fn_0042a480_object*)param_1;
	{
		std::string name = fn_005c8caf( character->FUN_0042aa0b(), std::string( " " ) );
		std::stringstream stream;
		fn_00404e8a( fn_00404e8a( stream, fn_00607d61()->dc_GetRankName( character->FUN_0042aa6b() ) ) << " ", name )
			<< " ( " << (unsigned long)character->FUN_0042aa8b() << " )";
		fn_00607d61()->dc_QueueMessage( stream.str(), 0x145514 );
	}
	{
		std::stringstream stream;
		fn_00404e8a( stream << "Empire : ", fn_00607d61()->dc_GetEmpireName( character->FUN_0042aa4b() ) );
		fn_00607d61()->dc_QueueMessage( stream.str(), 0x806000 );
	}
	{
		std::stringstream stream;
		stream << "Prestige : " << (unsigned long)character->FUN_0042aaab() << " / " <<(unsigned long)character->FUN_0042aacb();
		fn_00607d61()->dc_QueueMessage( stream.str(), 0x806000 );
	}

	tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > >::iPtr ships = character->FUN_0042aaeb();
	for( std::vector< tServCharacter::tShipCache >::iterator ship = ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).begin();
		ship != ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).end(); ++ship )
	{
		std::stringstream stream;
		fn_00404e8a( fn_00404e8a( stream << "( ", fn_00607d61()->dc_GetShipClassName( ( (fn_005e89fd_layout*)ship )->fn_005e8f29() ) ) << " ) ",
			*(const std::string*)( (tServerWatchdog*)ship )->tServerWatchdog::vfunction6() ) << "  ";
		fn_00607d61()->dc_QueueMessage( stream.str(), 0x806000 );
	}
	fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this );
	fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this );
	fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this );
	fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this );
	fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this );
	fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this ); fn_00602f16_budget( (const int*)this );
}
