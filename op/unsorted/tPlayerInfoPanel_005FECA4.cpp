// Unit:      unsorted/tPlayerInfoPanel_005FECA4.cpp
// Functions: 0x005feca4 to 0x005fef88, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the appends, written as the units that claim them write them (0x00406003, 0x0040ed42).
#include "unsorted/fn_00406003_append.h"
#include "Common/Thread/Optex.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/tPlayerInfoPanel.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tCurrentTime.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0058F000.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
#include "unsorted/g_00c39d68_Owner.h"
extern fn_0060810e_entry g_0087a270;

// FUNCTION: STARFLEETOP 0x005feca4
fn_0060810e_entry* fn_005feca4()
{
	tOptex::tGuard guard( &g_00c39d68_Owner::g_00c39d68 );

	return &g_0087a270;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_0087a2c0;

// FUNCTION: STARFLEETOP 0x005fecbf
int fn_005fecbf()
{
	tOptex::tGuard guard( &g_00c39d68_Owner::g_00c39d68 );

	return g_0087a2c0;
}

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

// MATCH-ONLY: the exe folds the wrapper's Lock (0x0042c709) and the pointer's operator*
// (0x00604259); the casts name each by its one symbol. The depth of 1 expands the access
// pointer's destructor and leaves the tOptex destructor it reaches as a call.
#pragma inline_depth( 1 )
// FUNCTION: STARFLEETOP 0x005fecdf
tCurrentTime tPlayerInfoPanel::fn_005fecdf()
{
	return (tCurrentTime&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_108 ).Lock();
}

// FUNCTION: STARFLEETOP 0x005fed42
void tPlayerInfoPanel::fn_005fed42( c_004280f1* param_1 )
{
	(tCurrentTime&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_108 ).Lock() = *(const tCurrentTime*)param_1;
}
#pragma inline_depth()

#include "unsorted/fn_00402fe2_sstream.h"
#define FN_0060A54D_CLASS_NAMES
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005bc138_vector.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: inline in the SDK, as in Source/MetaClient/MetaClientPlayer/PlayerRelayC.cpp. The
// original sets no unwind state before the guard's release below, so the compiler knew Leave
// cannot throw; here that takes the throw(). The functions above are compiled without it.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

void fn_004d33d4( long arg1, tString arg2 );

// Claimed in unsorted/fn_0053F000.cpp (0x0053f34e) and unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;
// MATCH-ONLY: the original calls c_str (0x005ed7ac) out of line here.
template<> const char* std::string::c_str() const;

// MATCH-ONLY: the casts name the folded Done (0x005f4352) by its one symbol, as above.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

template<> inline tAccessPointer< std::vector< tServCharacter::tShipCache >, tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// HYPOTHESIS: shows a number of the player's character in the control 0x10400.
// FUNCTION: STARFLEETOP 0x005fed98
void tPlayerInfoPanel::fn_005fed98()
{
	tOptex::tGuard guard( &field_b8 );

	std::stringstream stream;
	stream << (unsigned long)( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aaab();
	fn_004d33d4( 0x10400, stream.str().c_str() );
}

// HYPOTHESIS: shows the name for a number of the character, then the character's own, in the
// control 0x10401.
// FUNCTION: STARFLEETOP 0x005fee7f
void tPlayerInfoPanel::fn_005fee7f()
{
	tOptex::tGuard guard( &field_b8 );

	fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
	std::string text = fn_00607d61()->dc_GetRankName( character->FUN_0042aa6b() ) + " " + character->FUN_0042aa0b();
	fn_004d33d4( 0x10401, text.c_str() );
}

// MATCH-ONLY: the library's push_back; the cast names the folded insert (0x005bc138) by its one
// symbol.
inline void fn_005fef88_push_back( fn_005717f7_vector& ids, const long& id )
{
	( (fn_005bc138_vector&)ids ).FUN_005bc138( (fn_005bc138_elem*)ids.m_last, (const fn_005bc138_elem&)id );
}

// MATCH-ONLY: the library's size(), for the same vector.
inline unsigned int fn_005fef88_size( const fn_005717f7_vector& ids )
{
	return ids.m_first == 0 ? 0 : ids.m_last - ids.m_first;
}

// HYPOTHESIS: shows a name for each of the character's ships in three controls and empties the
// controls left over.
// FUNCTION: STARFLEETOP 0x005fef88
void tPlayerInfoPanel::fn_005fef88()
{
	tOptex::tGuard guard( &field_b8 );

	fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
	fn_005717f7_vector ids;
	fn_005fef88_push_back( ids, 0x10402 );
	fn_005fef88_push_back( ids, 0x10403 );
	fn_005fef88_push_back( ids, 0x10404 );

	tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > >::iPtr ships = character->FUN_0042aaeb();
	unsigned int i = 0;
	for( std::vector< tServCharacter::tShipCache >::iterator ship = ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).begin();
		ship != ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).end() && i < fn_005fef88_size( ids ); ++ship, ++i )
	{
		fn_004d33d4( (long&)( (fn_005bc138_vector&)ids ).fn_005ff7b8( i ),
			fn_00607d61()->dc_GetShipClassName( ( (fn_005e89fd_layout*)ship )->fn_005e8f29() ).c_str() );
	}
	for( ; i < fn_005fef88_size( ids ); ++i )
		fn_004d33d4( (long&)( (fn_005bc138_vector&)ids ).fn_005ff7b8( i ), "" );
}
