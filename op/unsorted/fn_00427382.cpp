// Unit:      unsorted/fn_00427382.cpp
// Functions: 0x00427382 to 0x00427fb2, 37 in op/UNITS.tsv
#define TSHIP_IMPLICIT_DESTRUCTOR	// MATCH-ONLY: see unsorted/tShip.h
#include "unsorted/tCurrentTime.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tEntity.h"
#include "unsorted/tObject_0090be60.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Database/DatabaseObject.h"
#include <new>

// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x0042739e
tCurrentTime::tCurrentTime( const tCurrentTime& source )
	: nDataStore::tStreamable( source ),
	  fField0c( source.fField0c ),
	  fField10( source.fField10 ),
	  fField14( source.fField14 ),
	  fField18( source.fField18 ),
	  fField1c( source.fField1c ),
	  fField20( source.fField20 )
{
}

// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x004273eb
tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTensionVector( const tPoliticalTensionVector& source )
	: nDataStore::tStreamable( source ),
	  field_0xc( source.field_0xc ),
	  field_0x10( source.field_0x10 )
{
}

// 0x0042743e is tPoliticalTensionVector's implicit destructor: the original declares none, and
// the compiler-generated one stores no vtable. It has no source line of its own.
// FUNCTION: STARFLEETOP 0x0042743e ??1tPoliticalTensionVector@tPoliticalTensionMatrix@@UAE@XZ
//
//
//
//

// FUNCTION: STARFLEETOP 0x00427473 ??_GtPoliticalTensionVector@tPoliticalTensionMatrix@@UAEPAXI@Z

// HYPOTHESIS: the team of the entity with the ID, or -1 when there is no such entity. It
// never reads ecx: a member of the object at 0x0090be60 (as its callers name it) that does
// not use this.
// FUNCTION: STARFLEETOP 0x0042748f
int tObject_0090be60::fn_0042748f( int aID )
{
	tEntity *entity = gObject_008e1060.fn_lookup( aID );
	return entity ? entity->fTeam : -1;
}

// HYPOTHESIS: the list 0x00426f1a returns for a team, likely the class tEntity.cpp declares
// locally as tObject_00426b63; 0x00426bac tests a value against it.
class tObject_00426bac
{
public:
	bool fn_00426bac(int aValue);
	tObject_004274f4 *fn_00426bcc();
};

// HYPOTHESIS: 0x00426f1a never reads ecx here (tObject_0090be60.h declares it a member), so
// it is declared as a free __stdcall function, as fn_0042748f above is written.
tObject_00426bac * __stdcall fn_00426f1a( tID aTeam );

// HYPOTHESIS: whether the team list of the entity with the ID passes 0x00426bac for the
// value; false when there is no such entity or list.
// FUNCTION: STARFLEETOP 0x004274b8
bool __stdcall fn_004274b8( tID aID, int aValue )
{
	tEntity *entity = gObject_008e1060.fn_lookup( aID );
	tObject_00426bac *list;
	if (entity && (list = fn_00426f1a( entity->fTeam )) != 0)
		return list->fn_00426bac( aValue );
	return false;
}

// HYPOTHESIS: 0x00426bcc of the team's list, or zero when the team has no list; its callers
// take the result as the object the fleet's orders go to.
// FUNCTION: STARFLEETOP 0x004274f4
tObject_004274f4 *tObject_0090be60::fn_004274f4( int aTeam )
{
	tObject_00426bac *list = ::fn_00426f1a( aTeam );
	return list ? list->fn_00426bcc() : 0;
}

// The table entries are the team objects of Source/entity/team.cpp; their owner is the object
// the pointer at 0x0090be60 holds.
#include "unsorted/tObject_00426ca8.h"


































// HYPOTHESIS: the value at +0xc4 of the table entry, after 0x00426da7 on it; zero for an
// index out of range or an empty entry.
// FUNCTION: STARFLEETOP 0x0042750f
int tObject_0090be60::fn_0042750f( int aIndex )
{
	tObject_00426ca8 *entry;
	if (aIndex < 0 || aIndex >= 20 || (entry = field_0x54[aIndex]) == 0)
		return 0;
	entry->fn_00426da7();
	return (int)entry->field_0xc4;
}

// HYPOTHESIS: the value at +0xc8 of the table entry; zero for an index out of range or an
// empty entry.
// FUNCTION: STARFLEETOP 0x0042753a
int tObject_0090be60::fn_0042753a( int aIndex )
{
	tObject_00426ca8 *entry;
	if (aIndex < 0 || aIndex >= 20 || (entry = field_0x54[aIndex]) == 0)
		return 0;
	return entry->field_0xc8;
}

// HYPOTHESIS: passes both arguments to 0x00426ca8 of the table entry; nothing for an index
// out of range or an empty entry.
// FUNCTION: STARFLEETOP 0x0042755c
void tObject_0090be60::fn_0042755c( int aIndex, int aArg1, int aArg2 )
{
	tObject_00426ca8 *entry;
	if (aIndex >= 0 && aIndex < 20 && (entry = field_0x54[aIndex]) != 0)
		entry->fn_00426ca8( aArg1, aArg2 );
}

// HYPOTHESIS: entry aIndex's value at +0x10 for entry aOther, true for an entry with itself;
// zero for an index out of range or an empty entry.
// FUNCTION: STARFLEETOP 0x00427581
int tObject_0090be60::fn_00427581( int aIndex, int aOther )
{
	tObject_00426ca8 *entry;
	if (aIndex < 0 || aIndex >= 20 || (entry = field_0x54[aIndex]) == 0)
		return 0;
	if (aIndex == aOther)
		return 1;
	return entry->field_0x10[aOther];
}

// HYPOTHESIS: 0x00427581 for the teams of the two entities with the IDs; zero when either
// entity does not exist.
// FUNCTION: STARFLEETOP 0x004275ae
int tObject_0090be60::fn_004275ae( long aID, long aOther )
{
	tEntity *entity = gObject_008e1060.fn_lookup( aID );
	tEntity *other = gObject_008e1060.fn_lookup( aOther );
	// MATCH-ONLY: the local makes the first team load into a register before its push, as the
	// original does; the original likely passed the two teams through an inline helper.
	tID team;
	return entity && other ? (team = entity->fTeam, fn_00427581( team, other->fTeam )) : 0;
}

// HYPOTHESIS: passes both arguments to 0x00426e40 of the table entry; nothing for an index
// out of range or an empty entry.
// FUNCTION: STARFLEETOP 0x004275fe
void tObject_0090be60::fn_004275fe( int aIndex, int aArg1, int aArg2 )
{
	tObject_00426ca8 *entry;
	if (aIndex >= 0 && aIndex < 20 && (entry = field_0x54[aIndex]) != 0)
		entry->fn_00426e40( aArg1, aArg2 );
}

// HYPOTHESIS: 0x00426c23 of the table entry for the argument; false for an index out of range
// or an empty entry.
// FUNCTION: STARFLEETOP 0x00427623
bool tObject_0090be60::fn_00427623( int aArg, int aIndex )
{
	tObject_00426ca8 *entry;
	if (aIndex < 0 || aIndex >= 20 || (entry = field_0x54[aIndex]) == 0)
		return false;
	return entry->fn_00426c23( aArg );
}

// HYPOTHESIS: 0x00426c5e of the table entry for the argument; nothing for an index out of
// range or an empty entry.
// FUNCTION: STARFLEETOP 0x00427648
void tObject_0090be60::fn_00427648( int aArg, int aIndex )
{
	tObject_00426ca8 *entry;
	if (aIndex >= 0 && aIndex < 20 && (entry = field_0x54[aIndex]) != 0)
		entry->fn_00426c5e( aArg );
}

// HYPOTHESIS: 0x00427581 for the table entry and the entity's team; zero for no entity, an
// index out of range or an empty entry.
// FUNCTION: STARFLEETOP 0x00427669
int tObject_0090be60::fn_00427669( tEntity *aEntity, int aIndex )
{
	if (aEntity == 0 || aIndex < 0 || aIndex >= 20 || field_0x54[aIndex] == 0)
		return 0;
	return fn_00427581( aIndex, aEntity->fTeam );
}

// HYPOTHESIS: the first entry for which 0x00427581 of entry aIndex gives aValue; -1 if none.
// FUNCTION: STARFLEETOP 0x00427695
int tObject_0090be60::fn_00427695( int aIndex, int aValue )
{
	for (int i = 0; i < 20; i++)
		if (fn_00427581( aIndex, i ) == aValue)
			return i;
	return -1;
}

// HYPOTHESIS: passes both arguments to 0x00426e61 of the table entry; nothing for an index
// out of range or an empty entry.
// FUNCTION: STARFLEETOP 0x004276bf
void tObject_0090be60::fn_004276bf( int aIndex, int aArg1, int aArg2 )
{
	tObject_00426ca8 *entry;
	if (aIndex >= 0 && aIndex < 20 && (entry = field_0x54[aIndex]) != 0)
		entry->fn_00426e61( aArg1, aArg2 );
}

// HYPOTHESIS: the sum of 0x00426e7a for the argument over the entries for which 0x00427581 of
// entry aIndex gives aValue.
// FUNCTION: STARFLEETOP 0x004276e4
int tObject_0090be60::fn_004276e4( int aIndex, int aValue, int aArg )
{
	int sum = 0;
	int i = 19;
	do
	{
		if (fn_00427581( aIndex, i ) == aValue && field_0x54[i] != 0)
			sum += field_0x54[i]->fn_00426e7a( aArg );
	} while (i--);
	return sum;
}

// tObject_0042772f, the library's vector of four-byte values, is declared in its own header.
#include "unsorted/tObject_0042772f.h"
struct fn_00427883_entry;












// FUNCTION: STARFLEETOP 0x0042772f
void tObject_0042772f::fn_0042772f( const int& aArg )
{
	fn_00427883( field_0x8, 1, aArg );
}

// MATCH-ONLY: the library's _Construct for one element, written out (below, at 0x00427a53) so that it has source lines here.
namespace std
{
inline void _Construct( tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension *_P, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& _V );
}

// MATCH-ONLY: the library's copy constructor of the vector at 0x10 of tPoliticalTensionVector,
// emitted in this unit because the copy constructor above uses it. The original is the
// template in the library header; it is written out here so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00427740
template<>
std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::vector( const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: the library's destructor of the vector at 0x10 of tPoliticalTensionVector, written
// out here, as the copy constructor above is, so that it has source lines here.
// FUNCTION: STARFLEETOP 0x004277ae
template<>
std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// tPlayingTeamInfo is declared in unsorted/tPlayingTeamInfo.h.
#include "unsorted/tPlayingTeamInfo.h"

// MATCH-ONLY: declared here so that the library's _Construct stays a call (0x00427a8a, below).
namespace std
{
void _Construct( tPlayingTeamInfo *_P, const tPlayingTeamInfo& _V );
}

// MATCH-ONLY: the library's copy constructor of the vector of tPlayingTeamInfo, written out as the
// one at 0x00427740 is, so that it has source lines here. tPlayingTeamInfo.h declares it.
// FUNCTION: STARFLEETOP 0x004277e3
template<>
std::vector< tPlayingTeamInfo >::vector( const std::vector< tPlayingTeamInfo >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}
// MATCH-ONLY: never called; makes VC6 emit the specialization above.
std::vector< tPlayingTeamInfo >* fn_004277e3_use( const std::vector< tPlayingTeamInfo >& v )
{
	return new std::vector< tPlayingTeamInfo >( v );
}

// The library's vector::insert( iterator, size_type, const T& ), which the push_back above calls
// under the name of a member of tObject_0042772f.
// HYPOTHESIS: the element's type is not known; it is four bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00427883
template<> void std::vector< fn_00427883_entry* >::insert( iterator _P, size_type _M, fn_00427883_entry* const& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: VC6 emits the specialization above only in a unit that uses it.
void fn_emit_00427883( std::vector< fn_00427883_entry* > *aVector, fn_00427883_entry *aEntry )
{
	aVector->insert( aVector->end(), 1, aEntry );
}

// tShip and the member types its copy constructor copies are declared in unsorted/tShip.h.
#include "unsorted/tShip.h"













































































































































// tPlayingTeamInfo is declared in unsorted/tPlayingTeamInfo.h.
#include "unsorted/tPlayingTeamInfo.h"

// MATCH-ONLY: the library's destructor of the vector of tPlayingTeamInfo, written out as the one
// at 0x004277ae is, so that it has source lines here. tPlayingTeamInfo.h declares it.
// FUNCTION: STARFLEETOP 0x0042784e
template<>
std::vector< tPlayingTeamInfo >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}
// MATCH-ONLY: never called; makes VC6 emit the specialization above.
#pragma inline_depth(0)
void fn_0042784e_use( std::vector< tPlayingTeamInfo >* v ) { delete v; }
#pragma inline_depth()







namespace std
{
// FUNCTION: STARFLEETOP 0x00427a53
inline void _Construct( tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension *_P, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& _V )
{
	new ((void *)_P) tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension( _V );
}

// MATCH-ONLY: the library's _Construct for one element, written out so that it has source lines
// here; not inline, since nothing in this unit instantiates it.
// FUNCTION: STARFLEETOP 0x00427a8a
void _Construct( tPlayingTeamInfo *_P, const tPlayingTeamInfo& _V )
{
	new ((void *)_P) tPlayingTeamInfo( _V );
}
}



// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00427ab7
tPlayingTeamInfo::tPlayingTeamInfo( const tPlayingTeamInfo& source )
	: nDataStore::tStreamable( source ),
	  field_0xc( source.field_0xc ),
	  field_0x1c( source.field_0x1c ),
	  field_0x20( source.field_0x20 ),
	  field_0x24( source.field_0x24 ),
	  field_0x28( source.field_0x28 ),
	  field_0x2c( source.field_0x2c ),
	  field_0x3c( source.field_0x3c ),
	  field_0x4c( source.field_0x4c ),
	  field_0x50( source.field_0x50 ),
	  field_0x54( source.field_0x54 )
{
}

namespace nDatabase
{

// MATCH-ONLY: tID's destructor (0x006fa430) is written here, not with its constructor in
// fn_006FA000.cpp, whose profile makes a different deleting destructor.
// FUNCTION: STARFLEETOP 0x00427b7a
// FUNCTION: STARFLEETOP 0x006fa430
tID::~tID()
{
}

}

// MATCH-ONLY: the implicit destructor, written out; not inlined into the deleting destructor,
// whose call the linker bound to the copy at 0x0053e638.
// FUNCTION: STARFLEETOP 0x00427b96
inline tPlayingTeamInfo::~tPlayingTeamInfo()
{
}

// MATCH-ONLY: the library's copy constructor of the vector at 0x3c of tPlayingTeamInfo, written
// out here, as the one at 0x00427740 is, so that it has source lines here.
// FUNCTION: STARFLEETOP 0x00427bb2
template<>
std::vector< tShip >::vector( const std::vector< tShip >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: the library's _Construct for one element of the vector at 0x3c of
// tPlayingTeamInfo, written out so that it has source lines here.
namespace std
{
// FUNCTION: STARFLEETOP 0x00427c1d
inline void _Construct( tShip *_P, const tShip& _V )
{
	new ((void *)_P) tShip( _V );
}
}



// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00427c6b
tShip::tShip( const tShip& source )
	: nDatabase::tDatabaseObject( source ),
	  field_0x48( source.field_0x48 ),
	  field_0x58( source.field_0x58 ),
	  field_0x5c( source.field_0x5c ),
	  field_0x60( source.field_0x60 ),
	  field_0x64( source.field_0x64 ),
	  field_0x68( source.field_0x68 ),
	  field_0x6c( source.field_0x6c ),
	  field_0x7c( source.field_0x7c ),
	  field_0x80( source.field_0x80 ),
	  field_0x90( source.field_0x90 ),
	  field_0x100( source.field_0x100 ),
	  field_0x30c( source.field_0x30c ),
	  field_0x430( source.field_0x430 )
{
}

// The class declares no destructor: the original's stores no vftable, so it is the compiler's own
// and both forms are claimed by symbol.
// FUNCTION: STARFLEETOP 0x00427d96 ??_GtShip@@UAEPAXI@Z




// 0x00427db2 is tStoresState's implicit copy constructor: the original declares none, and
// tShip's copy constructor above calls it. It has no source line of its own.
// FUNCTION: STARFLEETOP 0x00427db2 ??0tStoresState@@QAE@ABV0@@Z
//
//

// MATCH-ONLY: the library's _Tidy (0x005da20a) with throw(): tShip's implicit destructor keeps no
// unwind state before its two string members are destroyed.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}


















// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out. Left implicit,
// VC6 builds the original's bytes (the array copied in a loop inside this function), but that
// copy has no source line to claim; the wrapper's copy here is called out of line instead.
// FUNCTION: STARFLEETOP 0x00427fb2
tOfficerList::tOfficerList( const tOfficerList& source )
	: nDataStore::tStreamable( source )
{
	for ( int i = 0; i < 7; i++ )
		new ( &field_0xc[i * 0x28] ) tOfficer( ( (const tOfficer *)source.field_0xc )[i] );
}

// FUNCTION: STARFLEETOP 0x0042801a ??1tShip@@UAE@XZ

// HYPOTHESIS: the original's member is seven tOfficer, destroyed by the compiler's vector
// destructor iterator under an EH frame; with the raw storage in tShip.h they are destroyed in
// a loop here instead.
// FUNCTION: STARFLEETOP 0x00428190
// FUNCTION: STARFLEETOP 0x00428096
tOfficerList::~tOfficerList()
{
	for ( int i = 7; i-- > 0; )
		( (tOfficer *)&field_0xc[i * 0x28] )->tOfficer::~tOfficer();
}

// 0x004280f1 is tMissileInfo's implicit copy constructor: the original declares none, and
// tStoresState's implicit copy constructor (0x00427db2) calls it.
// FUNCTION: STARFLEETOP 0x004280f1 ??0tMissileInfo@tStoresState@@QAE@ABV01@@Z

// The compiler's adjustor thunk of tShip's deleting destructor, for the base at +8.
// FUNCTION: STARFLEETOP 0x004285be ??_EtShip@@W7AEPAXI@Z
