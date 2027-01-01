// Unit:      unsorted/fn_005FF000.cpp
// Functions: 0x005ff141 to 0x005ff8c7, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAccessPointer_0060422e.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nAsyncClientPlayerProcedures__tTurnBreak.h"
#include "unsorted/tPlayerInfoPanel.h"
#include "unsorted/nAsyncClientPlayerProcedures__tInitialize.h"

#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tGauge.h"

#include "unsorted/fn_00402fe2_sstream.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005bc138_vector.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tServerWatchdog.h"

class tObject_005391b0;

// HYPOTHESIS: what Delete destroys, through a virtual destructor in the first slot; the exe folds
// this Delete for wrappers of several classes, so the one named here is a stand-in.
class fn_005ff84a_pointee
{
public:
	virtual ~fn_005ff84a_pointee();
};

template<> void tSingleAccessWrapper<tObject_005391b0>::Delete();

void fn_004d3331( const char *name );
void fn_004d3340( const char *name );

extern "C" int atexit(void (*func)(void));

// The SDK's inline bodies of the scoped lock and tOptex::Leave, as in unsorted/fn_005A3000.cpp.
// MATCH-ONLY: the throw() on Leave, without which the build sets an unwind state before it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: two more copies of the access pointer's destructor (0x0060422e); their classes are
// not recovered. Done is folded, so it is named through tAccessPointer_0060422e.
class tAccessPointer_005ff7f4
{
public:
	tOptex	field_00;
	~tAccessPointer_005ff7f4();
};

class tAccessPointer_005ff81f
{
public:
	tOptex	field_00;
	~tAccessPointer_005ff81f();
};

// The SDK's inline tOptex destructor, as in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store.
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

// HYPOTHESIS: another copy of the destructor of the SDK's tSingleAccessWrapper<tObject_005391b0>
// (the pointer, then the tOptex); it calls that instance's Delete (0x005ff84a).
class tSingleAccessWrapper_005ff7c5
{
public:
	~tSingleAccessWrapper_005ff7c5();

	void*	fpPointer;
	tOptex	fPointerOptex;
};

void fn_004d33d4( long arg1, tString arg2 );
long __fastcall fn_005c7f5d( tCurrentTime* param_1 );
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// Claimed in unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;
// MATCH-ONLY: the original calls c_str (0x005ed7ac) out of line here.
template<> const char* std::string::c_str() const;

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the casts name the folded Done (0x005f4352) by its one symbol, as in
// unsorted/tPlayerInfoPanel_005FECA4.cpp.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

template<> inline tAccessPointer< std::vector< tServCharacter::tShipCache >, tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// MATCH-ONLY: the SDK's tAccessPointer::operator*, which 0x005ff141 expands once. VC6 expands a
// function that holds a guard only for __forceinline, as in unsorted/tServCharacter.cpp. The guard
// is built and destroyed by hand: the original calls both its constructor (0x0042a0e4) and its
// destructor (0x00429a18), and as an object one of the two is expanded.
class fn_005ff141_pointer : public tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >
{
public:
	__forceinline fn_0042a480_object& operator*()
	{
		int32u guard[ sizeof( tOptex::tGuard ) / sizeof( int32u ) ];
		( (fn_0042a0e4_guard*)guard )->fn_0042a0e4_guard::fn_0042a0e4_guard( &fAccess );
		fn_0042a480_object* pointer = fPointer;
		( (tOptex::tGuard*)guard )->~tGuard();
		return *pointer;
	}
};

// MATCH-ONLY: the library's push_back; the cast names the folded insert (0x005bc138) by its one
// symbol.
inline void fn_005ff141_push_back( fn_005717f7_vector& ids, const long& id )
{
	( (fn_005bc138_vector&)ids ).FUN_005bc138( (fn_005bc138_elem*)ids.m_last, (const fn_005bc138_elem&)id );
}

// MATCH-ONLY: the library's size(), for the same vector.
inline unsigned int fn_005ff141_size( const fn_005717f7_vector& ids )
{
	return ids.m_first == 0 ? 0 : ids.m_last - ids.m_first;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_00541a1a_owner.h"






// MATCH-ONLY: the depth of 1 expands the pointers' and guards' members and leaves the tOptex and
// tGuard members they reach as calls. The casts name the folded operator* (0x00604259) by its one
// symbol.
#pragma inline_depth( 1 )
// HYPOTHESIS: shows the text at +0x34 of each of the character's ships in three controls and
// empties the controls left over.
// FUNCTION: STARFLEETOP 0x005ff141
void tPlayerInfoPanel::fn_005ff141()
{
	tOptex::tGuard guard( &field_b8 );

	fn_0042a480_object* character = &*(fn_005ff141_pointer&)gObject_0092deb4->fn_004d16b2();
	fn_005717f7_vector ids;
	fn_005ff141_push_back( ids, 0x10405 );
	fn_005ff141_push_back( ids, 0x10406 );
	fn_005ff141_push_back( ids, 0x10407 );

	tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > >::iPtr ships = character->FUN_0042aaeb();
	unsigned int i = 0;
	for( std::vector< tServCharacter::tShipCache >::iterator ship = ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).begin();
		ship != ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).end() && i < fn_005ff141_size( ids ); ++ship, ++i )
	{
		std::stringstream stream;
		// MATCH-ONLY: the cast names the folded getter of the string at +0x34 (0x0058b23f).
		fn_00404e8a( stream, *(const std::string*)( (tServerWatchdog*)ship )->tServerWatchdog::vfunction6() );
		fn_004d33d4( (long&)( (fn_005bc138_vector&)ids ).fn_005ff7b8( i ), stream.str().c_str() );
	}
	for( ; i < fn_005ff141_size( ids ); ++i )
		fn_004d33d4( (long&)( (fn_005bc138_vector&)ids ).fn_005ff7b8( i ), "" );
}

// HYPOTHESIS: hides the three gauges, then sets and shows one for each of the character's ships.
// FUNCTION: STARFLEETOP 0x005ff35b
void tPlayerInfoPanel::fn_005ff35b()
{
	tOptex::tGuard guard( &field_b8 );

	fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
	for( int j = 0; j < 3; ++j )
		fn_005ff61b( j );

	tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > >::iPtr ships = character->FUN_0042aaeb();
	int i = 0;
	for( std::vector< tServCharacter::tShipCache >::iterator ship = ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).begin();
		ship != ( (std::vector< tServCharacter::tShipCache >&)*(tAccessPointer< int, int >&)ships ).end() && i < 3; ++ship, ++i )
	{
		fn_005ff505( i, ( (fn_00541a1a_owner*)ship )->fn_00541a1a(), 100.0f, 0.0f );
		fn_005ff5bb( i );
	}
}

// HYPOTHESIS: shows the date in the control 0x1040c and hands the year on.
// FUNCTION: STARFLEETOP 0x005ff451
void tPlayerInfoPanel::fn_005ff451()
{
	tCurrentTime time = (tCurrentTime&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_108 ).Lock();
	std::string date = time.fn_005c7eb6();
	fn_004d33d4( 0x1040c, date.c_str() );
	gObject_0090b730.fn_0060ca94( fn_005c7f5d( &time ) );
}
#pragma inline_depth()

// HYPOTHESIS: gives the gauge at this index of field_f8 its two limits and its value, then
// refreshes it.
// FUNCTION: STARFLEETOP 0x005ff505
void tPlayerInfoPanel::fn_005ff505( long index, float value, float param_3, float param_4 )
{
	tOptex::tGuard guard( &field_b8 );
	if( fn_005ff141_size( field_f8 ) != 0 )
	{
		( (tGauge*)field_f8.m_first[index] )->fn_004c4162( param_4 );
		( (tGauge*)field_f8.m_first[index] )->fn_004c40f4( param_3 );
		( (tGauge*)field_f8.m_first[index] )->vfunction41( value );
		( (tGauge*)field_f8.m_first[index] )->vfunction42();
	}
}

// FUNCTION: STARFLEETOP 0x005ff5bb
void tPlayerInfoPanel::fn_005ff5bb( long index )
{
	tOptex::tGuard guard( &field_b8 );
	fn_004d3331( field_e8[index].c_str() );
}

// FUNCTION: STARFLEETOP 0x005ff61b
void tPlayerInfoPanel::fn_005ff61b( long index )
{
	tOptex::tGuard guard( &field_b8 );
	fn_004d3340( field_e8[index].c_str() );
}

// FUNCTION: STARFLEETOP 0x005ff67b
void* tPlayerInfoPanel::fn_005ff67b( void* param_1 )
{
	field_b8.Enter();
	tGauge* gauge = dynamic_cast<tGauge *>( (tVisObject *)param_1 );
	if( !gauge )
	{
		for( tObjBase* child = ( (tVisObject *)param_1 )->field_24; child && !gauge; child = child->field_04 )
			gauge = dynamic_cast<tGauge *>( child );
	}
	field_b8.Leave();
	return gauge;
}

// MATCH-ONLY: defined here so the three functions above call Leave out of line.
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

// FUNCTION: STARFLEETOP 0x005ff6e1
void tPlayerInfoPanel::fn_005ff6e1( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncClientPlayerProcedures::tInitialize( (fn_005fe093_class*)this );
}

// FUNCTION: STARFLEETOP 0x005ff745
void tPlayerInfoPanel::fn_005ff745( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncClientPlayerProcedures::tTurnBreak( this );
}

class tObject;
// Claimed in unsorted/fn_00425000.cpp (0x00425ed6).
template<> std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );

// FUNCTION: STARFLEETOP 0x005ff7ac
void fn_005717f7_vector::fn_005ff7ac()
{
	// MATCH-ONLY: the range erase (0x00425ed6), kept as a vector of tObject pointers'.
	((std::vector< tObject* >*)this)->erase( (tObject**)m_first, (tObject**)m_last );
}

// HYPOTHESIS: operator[] of the vector.
// FUNCTION: STARFLEETOP 0x005ff7b8
fn_005bc138_elem &fn_005bc138_vector::fn_005ff7b8(unsigned int _P0)
{
	return _First[_P0];
}

// FUNCTION: STARFLEETOP 0x005ff7c5
tSingleAccessWrapper_005ff7c5::~tSingleAccessWrapper_005ff7c5()
{
	((tSingleAccessWrapper<tObject_005391b0>*)this)->Delete();
}

// FUNCTION: STARFLEETOP 0x005ff7f4
tAccessPointer_005ff7f4::~tAccessPointer_005ff7f4()
{
	((tAccessPointer_0060422e*)this)->Done();
}

// FUNCTION: STARFLEETOP 0x005ff81f
tAccessPointer_005ff81f::~tAccessPointer_005ff81f()
{
	((tAccessPointer_0060422e*)this)->Done();
}

// FUNCTION: STARFLEETOP 0x005ff84a
template<> void tSingleAccessWrapper<tObject_005391b0>::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete (fn_005ff84a_pointee*)fpPointer;
		fpPointer = 0;
	}
	fPointerOptex.Leave();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8af
void fn_005ff8af()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8bb
void fn_005ff8bb()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8c7
void fn_005ff8c7()
{
	atexit(fn_004bd431);
}
