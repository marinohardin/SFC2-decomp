// Unit:      unsorted/fn_0058C000.cpp
// Functions: 0x0058c202 to 0x0058ce20, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/c_00546027.h"
#include "unsorted/c_0054628e.h"
#include "unsorted/fn_0053434b_object.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/fn_0058b243_owner.h"
#include "unsorted/tServerWatchdog.h"
#include "unsorted/tStringMessage.h"
#include "Common/Log/LogStream.h"

long __fastcall fn_005c7f5d( tCurrentTime* param_1 );

class fn_0058cb98_elem;
template<> void std::vector< fn_0058cb98_elem * >::push_back( fn_0058cb98_elem * const& _X );

// Collects the fighters of the ship's race whose year has come: first the ship entries of type 1,
// turned into fighter entries, then the fighter entries.
// HYPOTHESIS: the owner (its two lists and its clock) and what the byte at +0x17a of the stores means.
// MATCH-ONLY: the casts name the folded getters and the vector's push_back as they are claimed.
// FUNCTION: STARFLEETOP 0x0058c202
void fn_0058b434_owner::fn_0058c202( const tShip& param_1, std::vector< tFighterSpecEntry >& param_2 )
{
	if( ( (c_00546027*)&param_1 )->fn_005462e5().field_17a[0] )
	{
		for( std::vector< tSpecEntry >::iterator ship = field_00.begin(); ship != field_00.end(); ++ship )
		{
			if( reinterpret_cast<tCurrentTime*>( ship )->fn_0055f269() == ( (c_0054628e*)&param_1 )->fn_0054628e()
				&& ship->fn_00559cb4() == 1
				&& reinterpret_cast<fn_0053434b_object*>( ship )->fn_0053434b() <= fn_005c7f5d( &field_20 ) )
			{
				( (std::vector< fn_0058cb98_elem * >&)param_2 ).push_back( (fn_0058cb98_elem * const&)tFighterSpecEntry( ship ) );
			}
		}

		for( std::vector< tFighterSpecEntry >::iterator fighter = field_10.begin(); fighter != field_10.end(); ++fighter )
		{
			if( fighter->field_0c == ( (c_0054628e*)&param_1 )->fn_0054628e()
				&& fighter->field_40 <= fn_005c7f5d( &field_20 ) )
			{
				( (std::vector< fn_0058cb98_elem * >&)param_2 ).push_back( (fn_0058cb98_elem * const&)*fighter );
			}
		}
	}
}

namespace nStoredProcedureArguments
{

// HYPOTHESIS: returns the address of the member at +0x10; the declared return type is an int32.
// FUNCTION: STARFLEETOP 0x0058c2e1
int32 tGetClientCharacterRequest::tGetClientCharacterResponse::fn_0058c2e1()
{
	return (int32)&field_10;
}

}

void* __fastcall fn_00547a24( void* pObject );

// Returns a random entry of a list of names, if it has any.
#define RETURN_RANDOM_NAME( list ) \
	if( !( (const std::vector< std::string >&)*( list ) ).empty() ) \
		return ( (const std::vector< std::string >&)*( list ) )[ rand() % ( (const std::vector< std::string >&)*( list ) ).size() ]

// Picks a random ship name from the list the settings hold for the race.
// HYPOTHESIS: the casts name the folded getters as they are claimed; each returns the address of
// one of the settings' lists of names.
// FUNCTION: STARFLEETOP 0x0058c2e5
const std::string& fn_0058b434_owner::fn_0058c2e5( long param_1 )
{
	static const std::string monsterName( "Monster" );
	static const std::string defaultName( "Default" );

	switch( param_1 )
	{
	case 0:
		RETURN_RANDOM_NAME( &( (tStringMessage*)&field_50 )->tStringMessage::vfunction1() );
		break;
	case 1:
		RETURN_RANDOM_NAME( ( (tServerWatchdog*)&field_50 )->tServerWatchdog::vfunction6() );
		break;
	case 2:
		RETURN_RANDOM_NAME( (char*)fn_00547a24( &field_50 ) );
		break;
	case 3:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b243() );
		break;
	case 4:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b247() );
		break;
	case 5:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b24e() );
		break;
	case 7:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b25c() );
		break;
	case 6:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b255() );
		break;
	case 16:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b263() );
		break;
	case 8:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b26a() );
		break;
	case 9:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b271() );
		break;
	case 10:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b278() );
		break;
	case 11:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b27f() );
		break;
	case 12:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b286() );
		break;
	case 13:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b28d() );
		break;
	case 14:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b294() );
		break;
	case 15:
		RETURN_RANDOM_NAME( ( (fn_0058b243_owner*)&field_50 )->fn_0058b29b() );
		break;
	case 17:
		return monsterName;
	}

	nLog::error << "Unable to acquire correct ship name for race " << (int)param_1 << nLog::report;
	return defaultName;
}

#undef RETURN_RANDOM_NAME

// HYPOTHESIS: an element of 0x304 bytes with a virtual destructor and an out-of-line copy
// constructor (under the _Construct at 0x0058d097); its class and its owner are not recovered.
class fn_0058c9d1_elem
{
public:
	fn_0058c9d1_elem( const fn_0058c9d1_elem& other );
	virtual ~fn_0058c9d1_elem();

	char	pad04[0x300];
};

// The library's vector::reserve for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058c9d1
template<> void std::vector< fn_0058c9d1_elem >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		_Ucopy(_First, _Last, _S);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0058c9d1_use( std::vector< fn_0058c9d1_elem >& v, unsigned int n )
{
	v.reserve( n );
}

// The game's out-of-line copy of the library's vector::push_back (<vector>); 0x0058cba9 is the insert of
// one value it calls. HYPOTHESIS: the element's class is not recovered, and the body does not depend
// on it; it is written as a pointer so that 0x0058edf6's unit can name the same instance.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
class fn_0058caac_elem;
template<> void std::vector< fn_0058caac_elem * >::insert( iterator _P, size_type _M, fn_0058caac_elem * const& _X );

// FUNCTION: STARFLEETOP 0x0058caac
template<> void std::vector< fn_0058caac_elem * >::push_back( fn_0058caac_elem * const& _X )
{
	insert( end(), _X );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0058caac_use( std::vector< fn_0058caac_elem * >& v, fn_0058caac_elem * value )
{
	v.push_back( value );
}

// HYPOTHESIS: an element of 0x138 bytes with a virtual destructor and an out-of-line copy
// constructor (the _Construct at 0x0058d0c4); its class and its owner are not recovered.
class fn_0058cabd_elem
{
public:
	fn_0058cabd_elem( const fn_0058cabd_elem& other );
	virtual ~fn_0058cabd_elem();

	char	pad04[0x134];
};

// The game's out-of-line copy of the library's vector::reserve (<vector>) for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058cabd
template<> void std::vector< fn_0058cabd_elem >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		_Ucopy(_First, _Last, _S);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

// MATCH-ONLY: makes the unit emit the specialization above; the caller of the original is not recovered.
void fn_0058cabd_user( std::vector< fn_0058cabd_elem >& v, unsigned int n )
{
	v.reserve( n );
}

// The game's out-of-line copy of the library's vector::push_back (<vector>); 0x0058ce20 is the insert of
// one value it calls. HYPOTHESIS: the element's class is not recovered, and the body does not depend
// on it; it is written as a pointer so that 0x0058ee60's unit can name the same instance.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
class fn_0058cb98_elem;
template<> void std::vector< fn_0058cb98_elem * >::insert( iterator _P, size_type _M, fn_0058cb98_elem * const& _X );

// FUNCTION: STARFLEETOP 0x0058cb98
template<> void std::vector< fn_0058cb98_elem * >::push_back( fn_0058cb98_elem * const& _X )
{
	insert( end(), _X );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0058cb98_use( std::vector< fn_0058cb98_elem * >& v, fn_0058cb98_elem * value )
{
	v.push_back( value );
}

// The two inserts are the library's vector::insert(iterator, size_type, const T&) over entries of
// 0x304 bytes (tSpecEntry) and of 0x138 bytes (tFighterSpecEntry), under the names that the
// push_backs above give them.
#include "unsorted/fn_0058cba9_insert.h"

// FUNCTION: STARFLEETOP 0x0058cba9
template<> void std::vector< fn_0058caac_elem * >::insert( iterator _P, size_type _M, fn_0058caac_elem * const& _X )
{
	fn_0058cba9_vector<tSpecEntry>* v = (fn_0058cba9_vector<tSpecEntry>*)this;
	tSpecEntry* pos = (tSpecEntry*)_P;
	const tSpecEntry& x = *(const tSpecEntry*)&_X;
	FN_00571E33_INSERT_BODY( tSpecEntry, v->first, v->last, v->limit, fn_0058cba9_size( v ), pos, _M, x )
}

// FUNCTION: STARFLEETOP 0x0058ce20
template<> void std::vector< fn_0058cb98_elem * >::insert( iterator _P, size_type _M, fn_0058cb98_elem * const& _X )
{
	fn_0058cba9_vector<tFighterSpecEntry>* v = (fn_0058cba9_vector<tFighterSpecEntry>*)this;
	tFighterSpecEntry* pos = (tFighterSpecEntry*)_P;
	const tFighterSpecEntry& x = *(const tFighterSpecEntry*)&_X;
	FN_00571E33_INSERT_BODY( tFighterSpecEntry, v->first, v->last, v->limit, fn_0058cba9_size( v ), pos, _M, x )
}
