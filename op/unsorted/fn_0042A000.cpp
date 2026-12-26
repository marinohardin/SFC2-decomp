// Unit:      unsorted/fn_0042A000.cpp
// Functions: 0x0042a309 to 0x0042aff3, 50 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
#define DATASTORE_OUT_OF_LINE_READ_STRING
#define DATASTORE_OUT_OF_LINE_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#define DATASTORE_OUT_OF_LINE_READ
#include "Common/DataStore/DataStoreInput.h"

namespace nDataStore {
// MATCH-ONLY: Get is declared inline in Common/DataStore, so the compiler emits its out-of-line
// copy (0x0042a309) only for a use it cannot inline; this pointer is that use.
byte (tInput::*gEmitInputGet)() = &tInput::Get;

// FUNCTION: STARFLEETOP 0x0042a309
byte tInput::Get()
{
	return fBuffer->Get( fGetPos++ );
}

// FUNCTION: STARFLEETOP 0x0042a31c
byte tBuffer::Get( iPos getPos ) const
{
	if( getPos >= Size() )
	{
// MATCH-ONLY: the original compiled this inline body from DataStoreBuffer.cpp, which its header
// includes; the exe's exception carries that file and line. The path names the existing unit
// so the compiler's source listing can open it.
#line 117 "..\\Common\\DataStore\\DataStoreBuffer.cpp"
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos, __FILE__, __LINE__ );
#line 31 "fn_0042A000.cpp"
	}

	return fBuffer[getPos];
}

// MATCH-ONLY: as for Get above, this pointer is the use that makes the compiler emit Read's
// out-of-line copy (0x0042a377).
void (tInput::*gEmitInputRead)( byte*, int32 ) = &tInput::Read;

// FUNCTION: STARFLEETOP 0x0042a377
void tInput::Read( byte* data, int32 size )
{
	fBuffer->Read( data, size, fGetPos );

	fGetPos += size;
}

// MATCH-ONLY: as for Get above, this pointer is the use that makes the compiler emit the string
// reader's out-of-line copy (0x0042a397).
tInput& (tInput::*gEmitInputReadString)( std::string& ) = &tInput::operator>>;

// FUNCTION: STARFLEETOP 0x0042a397
tInput& tInput::operator>>( std::string& string )
{
	string.erase();

	int32u size = 0;
	Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		string += Get();
	}

	return *this;
}
}

#include "unsorted/fn_0042a3f3_object.h"
// The two classes are in unsorted/fn_0042a3f3_object.h; empty lines keep the line numbers.















// FUNCTION: STARFLEETOP 0x0042a3f3
void fn_0042a3f3_object::FUN_0042a3f3()
{
	field_84.FUN_005b6a5c( 0, 0 );
}

#include <map>
#include <windows.h>
#include "Common/Thread/Optex.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaMapHex.h"
#include "Common/Thread/SingleAccessWrapper.h"

// tServCharacter::tShipCache and the ship it is made from are declared in the shared header,
// which unsorted/fn_0042C000.cpp also includes.
#include "unsorted/tServCharacter.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8); with its body in view no unwind state is set before the call (0x0042a8b7).
// MATCH-ONLY: the SDK declares no throw(); without it the operator delete in the body keeps an
// unwind state store (0x0042a7bf). HYPOTHESIS: it belongs in Common/Thread/Optex.h.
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

// Inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is claimed in
// tClientCharacter.cpp. With the body in view the compiler knows Leave cannot throw, so 0x0042a8b7
// sets no unwind state before it.
inline void tOptex::Leave()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections) {
			::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
		} else if (--fpSharedInfo->fRecurseCount > 0) {
			::InterlockedDecrement(&fpSharedInfo->fLockCount);
		} else {
			fpSharedInfo->fThreadId = 0;
			if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
				::SetEvent(fEvent);
		}
	}
}




// Declared before their first uses; the bodies are at their addresses below or in fn_0042B000.cpp.
template<> void std::vector< unsigned char >::insert( iterator _P, size_type _M, const unsigned char& _X );
template<> void std::vector< nDatabase::tID >::insert( iterator _P, size_type _M, const nDatabase::tID& _X );
template<> inline void std::vector< unsigned char >::push_back( const unsigned char& _X );
template<> inline void std::vector< nDatabase::tID >::push_back( const nDatabase::tID& _X );




















// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// The 0x14-byte value made by the static 0x006cf310 and turned into a string by 0x006cf6a0. The
// static builds it with 0x006cf2d0 and 0x006cf290, so it is the class of those constructors.
#define FN_006CF2D0_TEXT_MEMBERS
#include "unsorted/fn_006cf2d0_object.h"
typedef fn_006cf2d0_object fn_006cf310_object;






// The class is declared in a header, which the logon information procedure also includes.
#include "unsorted/fn_0042a480_object.h"

// FUNCTION: STARFLEETOP 0x0042a403
bool fn_0042a480_object::FUN_0042a403( int bit )
{
	return ( field_98 & ( 1 << bit ) ) ? true : false;
}
#include "unsorted/fn_0042c4ac_map.h"
#include "unsorted/fn_0042b0fd_owner.h"
// FUNCTION: STARFLEETOP 0x0042a41a
bool fn_0042a480_object::FUN_0042a41a()
{
	return field_9c;
}

// FUNCTION: STARFLEETOP 0x0042a421
bool fn_0042a480_object::FUN_0042a421( int key0, int key1 )
{
	std::map< std::pair< int, int >, bool >::iterator it = field_a0.find( std::pair< int, int >( key0, key1 ) );
	return it != field_a0.end() ? (*it).second : false;
}

// Both calls go through this object to its int getter at 0x0042aa4b, so 0x0042a45f is a
// member of the same class.






// FUNCTION: STARFLEETOP 0x0042a45f
bool fn_0042a480_object::FUN_0042a45f()
{
	if( FUN_0042aa4b() >= 8 && FUN_0042aa4b() <= 15 )
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x0042a480
void fn_0042a480_object::FUN_0042a480()
{
	tOptex::tGuard guard( &field_e4 );

	fn_006cf310_object value = fn_006cf310_object::FUN_006cf310();
	field_0c = value.FUN_006cf6a0();

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a4f7
void fn_0042a480_object::FUN_0042a4f7( std::string value )
{
	field_0c = value;
}

// FUNCTION: STARFLEETOP 0x0042a535
void fn_0042a480_object::FUN_0042a535( const std::string& value )
{
	tOptex::tGuard guard( &field_e4 );

	field_1c = value;

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a587
bool fn_0042a480_object::FUN_0042a587( int value )
{
	field_e4.Enter();
	field_2c = value;
	field_e4.Leave();
	return true;
}

// FUNCTION: STARFLEETOP 0x0042a5ad
void fn_0042a480_object::FUN_0042a5ad( const std::string& value )
{
	tOptex::tGuard guard( &field_e4 );

	field_30 = value;

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a5ff
void fn_0042a480_object::FUN_0042a5ff( int value )
{
	field_e4.Enter();
	field_40 = value;
	field_e4.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a623
void fn_0042a480_object::FUN_0042a623( int value )
{
	field_e4.Enter();
	field_48 = value;
	field_e4.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a647
void fn_0042a480_object::FUN_0042a647( int value )
{
	field_e4.Enter();
	field_50 = value;
	field_e4.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a66b
void fn_0042a480_object::FUN_0042a66b( int value )
{
	field_e4.Enter();
	field_58 = value;
	field_e4.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a68f
void fn_0042a480_object::FUN_0042a68f( tHexPoint value )
{
	tOptex::tGuard guard( &field_e4 );

	field_5c = value;

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a6ea
void fn_0042a480_object::FUN_0042a6ea( const tHexPoint& value )
{
	field_84 = value;
}

// FUNCTION: STARFLEETOP 0x0042a6fc
void fn_0042a480_object::FUN_0042a6fc( bool value )
{
	field_9c = value;
}

// FUNCTION: STARFLEETOP 0x0042a709
void fn_0042a480_object::FUN_0042a709( int key0, int key1 )
{
	field_a0[std::pair< int, int >( key0, key1 )] = true;
}

// FUNCTION: STARFLEETOP 0x0042a73d
void fn_0042a480_object::FUN_0042a73d()
{
	// The original's frame is 4 bytes larger (an unused slot between the map and the iterator);
	// its cause is not recovered.
	std::map< std::pair< int, int >, tHexPoint > entries = FUN_0042ac56();

	for( std::map< std::pair< int, int >, tHexPoint >::iterator it = entries.begin(); it != entries.end(); ++it )
		FUN_0042a709( (*it).second.fn_0055f269(), (*it).second.fn_005e8f21() );
}

// FUNCTION: STARFLEETOP 0x0042a7b2
void fn_0042a480_object::FUN_0042a7b2( unsigned long flags )
{
	field_98 = flags;
}
template<> std::vector< tServCharacter::tShipCache >::iterator std::vector< tServCharacter::tShipCache >::erase( iterator _F, iterator _L );
// FUNCTION: STARFLEETOP 0x0042a7bf
void fn_0042a480_object::FUN_0042a7bf( const std::vector< fn_0054185f_ship >& ships )
{
	tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > >::iPtr caches = field_b4.Lock();

	(*caches).clear();
	for( std::vector< fn_0054185f_ship >::const_iterator it = ships.begin(); it != ships.end(); ++it )
		(*caches).push_back( tServCharacter::tShipCache( *it ) );

	caches.Done();
}

// tShipCache's implicit destructor (0x0042a863) and its deleting one (0x0042cb29) are claimed in
// fn_0042C000.cpp, which emits the class's vftable.



// FUNCTION: STARFLEETOP 0x0042a8b7
void fn_0042a480_object::FUN_0042a8b7( const tMetaMapHex& hex )
{
	tOptex::tGuard guard( &field_e4 );

	*field_cc.Lock() = hex;

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x0042a92f
std::string fn_0042a480_object::FUN_0042a92f()
{
	// The original keeps no unwind state for the returned copy (its flag slot is reused for the
	// guard); this form tracks it, which is the remaining difference.
	tOptex::tGuard guard( &field_e4 );

	return field_0c;
}

// FUNCTION: STARFLEETOP 0x0042a99a
const std::string& fn_0042a480_object::FUN_0042a99a()
{
	tOptex::tGuard guard( &field_e4 );

	return field_1c;
}

// FUNCTION: STARFLEETOP 0x0042a9ba
db::tID fn_0042a480_object::FUN_0042a9ba()
{
	// As in 0x0042a92f, the original keeps no unwind state for the returned tID and its frame is
	// 8 bytes smaller; this form tracks it, which is the remaining difference.
	tOptex::tGuard guard( &field_e4 );

	return field_2c;
}

// FUNCTION: STARFLEETOP 0x0042aa0b
const std::string& fn_0042a480_object::FUN_0042aa0b()
{
	tOptex::tGuard guard( &field_e4 );

	return field_30;
}

// FUNCTION: STARFLEETOP 0x0042aa2b
int fn_0042a480_object::FUN_0042aa2b()
{
	tOptex::tGuard guard( &field_e4 );

	return field_40;
}

// FUNCTION: STARFLEETOP 0x0042aa4b
int fn_0042a480_object::FUN_0042aa4b()
{
	tOptex::tGuard guard( &field_e4 );

	return field_44;
}

// FUNCTION: STARFLEETOP 0x0042aa6b
int fn_0042a480_object::FUN_0042aa6b()
{
	tOptex::tGuard guard( &field_e4 );

	return field_48;
}

// FUNCTION: STARFLEETOP 0x0042aa8b
int fn_0042a480_object::FUN_0042aa8b()
{
	tOptex::tGuard guard( &field_e4 );

	return field_4c;
}

// FUNCTION: STARFLEETOP 0x0042aaab
int fn_0042a480_object::FUN_0042aaab()
{
	tOptex::tGuard guard( &field_e4 );

	return field_50;
}

// FUNCTION: STARFLEETOP 0x0042aacb
int fn_0042a480_object::FUN_0042aacb()
{
	tOptex::tGuard guard( &field_e4 );

	return field_54;
}

// FUNCTION: STARFLEETOP 0x0042aaeb
tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > >::iPtr fn_0042a480_object::FUN_0042aaeb()
{
	return field_b4.Lock();
}

// FUNCTION: STARFLEETOP 0x0042ab08
tSingleAccessWrapper< tMetaMapHex >::iPtr fn_0042a480_object::FUN_0042ab08()
{
	return field_cc.Lock();
}

// FUNCTION: STARFLEETOP 0x0042ab25
void fn_0042a480_object::FUN_0042ab25( std::vector< db::tID >& ids )
{
	tOptex::tGuard guard( &field_e4 );

	( (fn_0042b0fd_owner&)ids ).clear();	// MATCH-ONLY: the erase by the name of its claim

	tSingleAccessWrapper< std::vector< tServCharacter::tShipCache > >::iPtr caches = FUN_0042aaeb();
	for( std::vector< tServCharacter::tShipCache >::iterator it = (*caches).begin(); it != (*caches).end(); ++it )
		ids.push_back( (*it).FUN_005419ed() );

	// The original sets no unwind state after the access pointer's destructor (as in 0x0042a7bf);
	// its cause is not recovered.
	caches.Done();
}

// FUNCTION: STARFLEETOP 0x0042abe4
tHexPoint fn_0042a480_object::FUN_0042abe4()
{
	// As in 0x0042a92f, the original keeps no unwind state for the returned copy (its flag slot is
	// reused for the guard); this form tracks it, which is the remaining difference.
	tOptex::tGuard guard( &field_e4 );

	return field_5c;
}

// FUNCTION: STARFLEETOP 0x0042ac36
const tHexPoint& fn_0042a480_object::FUN_0042ac36()
{
	tOptex::tGuard guard( &field_e4 );

	return field_70;
}

// FUNCTION: STARFLEETOP 0x0042ac56
std::map< std::pair< int, int >, tHexPoint > fn_0042a480_object::FUN_0042ac56()
{
	tMetaMapHex hex( 0 );
	hex.fn_0053a49c( FUN_0042abe4() );

	std::vector< tHexPoint > points = hex.fn_00539ff1( -1, -1 );
	points.push_back( hex.fn_00539f9c() );

	std::map< std::pair< int, int >, tHexPoint > result;
	for( std::vector< tHexPoint >::iterator it = points.begin(); it != points.end(); ++it )
		result[std::pair< int, int >( (*it).fn_0055f269(), (*it).fn_005e8f21() )] = *it;

	return result;
}

// FUNCTION: STARFLEETOP 0x0042ada1
int fn_0042a480_object::FUN_0042ada1()
{
	tOptex::tGuard guard( &field_e4 );

	return field_58;
}

// The library's push_back for bytes and for database IDs.
// MATCH-ONLY: written as inline specializations, as their inserts are in fn_0042B000.cpp.
// FUNCTION: STARFLEETOP 0x0042adc1
template<> inline void std::vector< unsigned char >::push_back( const unsigned char& _X )
{
	insert( end(), _X );
}

// FUNCTION: STARFLEETOP 0x0042add2
template<> inline void std::vector< nDatabase::tID >::push_back( const nDatabase::tID& _X )
{
	insert( end(), _X );
}

// MATCH-ONLY: the callers of the byte copy are in other units; this pointer makes it emit.
void (std::vector< unsigned char >::*gEmit0042adc1)( const unsigned char& ) = &std::vector< unsigned char >::push_back;

// The class is shared with unsorted/tClientCharacter.cpp, which includes the same header.

#include "unsorted/tObject_0042ade3.h"












// The class is shared with unsorted/tClientCharacter.cpp, which includes the same header.

#include "unsorted/tObject_0042ade3.h"

// FUNCTION: STARFLEETOP 0x0042ade3
tObject_0042ade3::~tObject_0042ade3()
{
	fn_0042b15f( iterator( *m_04 ), iterator( m_04 ) );
	operator delete( m_04 );
	m_04 = 0;
	m_10 = 0;
	operator delete( m_08 );
	m_08 = 0;
}

// MATCH-ONLY: real line numbers again, so the harness finds the claim below by its line.
#line 583 "fn_0042A000.cpp"
// MATCH-ONLY: the original calls _Construct for this element (0x0042c91b) out of line.
namespace std { template<> void _Construct( tServCharacter::tShipCache* _P, const tServCharacter::tShipCache& _V ); }

// The library's vector::operator= for the ship caches.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042ae1b
template<> std::vector< tServCharacter::tShipCache >& std::vector< tServCharacter::tShipCache >::operator=( const std::vector< tServCharacter::tShipCache >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0042ae1b_use( std::vector< tServCharacter::tShipCache >& v, const std::vector< tServCharacter::tShipCache >& other )
{
	v = other;
}

// Unclaimed: 0x0042aff3 is the library's vector<tShipCache>::push_back. Its insert (0x0042baff) is claimed
// on fn_0042baff_vector, and a specialization that calls it by that name is inlined into FUN_0042a7bf.
