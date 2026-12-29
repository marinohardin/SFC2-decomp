#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in nDataStore__tBuffer_00428313.cpp (0x00428313)
#include <vector>
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_0053e0e7_assign.h"

// The game's out-of-line copy of the library's inline _Construct (<xmemory>) for a mission
// profile, which vector< tMissionProfile > uses to copy an element into place.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042c91b.
namespace std
{
// FUNCTION: STARFLEETOP 0x0054008d
template<> inline void _Construct( tMissionProfile* _P, const tMissionProfile& _V )
{
	new ((void*)_P) tMissionProfile(_V);
}
};

// The game's out-of-line copy of the library's inline _Construct (<xmemory>) for a character,
// through tServCharacter's implicit copy constructor (0x00541e73).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042c91b.
namespace std
{
// FUNCTION: STARFLEETOP 0x005400ba
template<> inline void _Construct( tServCharacter* _P, const tServCharacter& _V )
{
	new ((void*)_P) tServCharacter(_V);
}
};

#include "unsorted/fn_0053f491_elem.h"

// The member-by-member assignment of the mission profile, a 0x74-byte element.
// HYPOTHESIS: the compiler's implicit one in the original.
// MATCH-ONLY: written out so that it has a definition to carry its address.
// FUNCTION: STARFLEETOP 0x005400e7
tMissionProfile& tMissionProfile::operator=( const tMissionProfile& source )
{
	(nDataStore::tStreamable&)*this = source;
	field_0c = source.field_0c;
	field_40 = source.field_40;
	field_50 = source.field_50;
	field_54 = source.field_54;
	field_64 = source.field_64;
	field_68 = source.field_68;
	field_6c = source.field_6c;
	field_70 = source.field_70;
	return *this;
}

// Defined at its address below; the assignment that follows calls it.
template<> std::vector< tTeamInfo >&std::vector< tTeamInfo >::operator=( const std::vector< tTeamInfo >& _X );

// The member-by-member assignment of a mission entry: the base, then each member in order.
// MATCH-ONLY: written out so that it has a definition to carry its address; the original's was
// presumably the compiler's implicit one.
// FUNCTION: STARFLEETOP 0x005401e6
tMissionProfile::tMissionInfo& tMissionProfile::tMissionInfo::operator=( const tMissionInfo& source )
{
	(nDataStore::tStreamable&)*this = source;
	field_0c = source.field_0c;
	field_10 = source.field_10;
	field_20 = source.field_20;
	field_30 = source.field_30;
	return *this;
}

// The element's copy into place is called out of line.
namespace std { template<> void _Construct( tTeamInfo* _P, const tTeamInfo& _V ); }

// MATCH-ONLY: the library's copy constructor of this vector, written out so that it has a
// definition to carry its address.
// FUNCTION: STARFLEETOP 0x005402b2
template<>
std::vector< tTeamInfo >::vector( const std::vector< tTeamInfo >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
#pragma inline_depth(0)
void fn_005402b2_use( const std::vector< tTeamInfo >& v )
{
	std::vector< tTeamInfo > copy( v );
}
#pragma inline_depth()

#include "unsorted/fn_0053db91_insert.h"

// MATCH-ONLY: the library's std::copy for teams, assigning through the name the tree gives
// 0x0053de56.
namespace std
{
template<> inline tTeamInfo* copy( const tTeamInfo* _F, const tTeamInfo* _L, tTeamInfo* _X )
{
	for( ; _F != _L; ++_X, ++_F )
		fn_00571e33_assign( _X, *_F );
	return _X;
}
};

// MATCH-ONLY: the library's vector assignment for teams, written out as the instance's explicit
// specialization, as for 0x00551f45.
// FUNCTION: STARFLEETOP 0x0054031d
template<>
std::vector< tTeamInfo >& std::vector< tTeamInfo >::operator=( const std::vector< tTeamInfo >& _X )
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

#include "unsorted/fn_0053f491_elem.h"








// The library's vector::reserve for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054052b
template<> void std::vector< fn_0053f491_elem >::reserve( size_type _N )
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
void fn_0054052b_use( std::vector< fn_0053f491_elem >& v, unsigned int n )
{
	v.reserve( n );
}

// Defined at their addresses below; the push_backs call them.
template<> void std::vector< tMissionProfile >::insert( iterator _P, size_type _M, const tMissionProfile& _X );
template<> void std::vector< tServCharacter >::insert( iterator _P, size_type _M, const tServCharacter& _X );

// The game's out-of-line copy of the library's vector::push_back (<vector>) for mission profiles;
// insert( end(), _X ) is inlined down to the call of insert( _P, 1, _X ) (0x005406e8).
// HYPOTHESIS: the element type, from the _Construct at 0x0054008d beside it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042cb45.
// FUNCTION: STARFLEETOP 0x005405eb
template<> void std::vector< tMissionProfile >::push_back( const tMissionProfile& _X )
{
	insert(end(), _X);
}

#include "unsorted/fn_0054340c_owner.h"








// The library's vector::reserve for the 0x160-byte element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005405fc
template<> void std::vector< fn_0054340c_owner >::reserve( size_type _N )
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
void fn_005405fc_use( std::vector< fn_0054340c_owner >& v, unsigned int n )
{
	v.reserve( n );
}

// The game's out-of-line copy of the library's vector::push_back (<vector>) for characters;
// insert( end(), _X ) is inlined down to the call of insert( _P, 1, _X ) (0x0054091e).
// HYPOTHESIS: the element type, from the _Construct at 0x005400ba.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042cb45.
// FUNCTION: STARFLEETOP 0x005406d7
template<> void std::vector< tServCharacter >::push_back( const tServCharacter& _X )
{
	insert(end(), _X);
}

// The library's vector::insert( iterator, size_type, const T& ) for mission profiles.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005406e8
template<> void std::vector< tMissionProfile >::insert( iterator _P, size_type _M, const tMissionProfile& _X )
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

// The library's vector::insert( iterator, size_type, const T& ) for characters.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054091e
template<> void std::vector< tServCharacter >::insert( iterator _P, size_type _M, const tServCharacter& _X )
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

// HYPOTHESIS: each registers at exit the cleanup at 0x004bd431 for a global, as 0x0041b33f.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00540bd3
void fn_00540bd3()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00540bdf
void fn_00540bdf()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00540beb
void fn_00540beb()
{
	atexit(fn_004bd431);
}

// The game's instantiation of the SDK's vector write for character scores (tTeamInfo::StreamOut,
// 0x00540cc1).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as
// tTeamInfo.cpp instantiates the same template, and the pointer below emits it out of line.
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x00540da2
template<> inline tOutput& operator<<( tOutput& output, const std::vector< tCharacterScore >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tCharacterScore >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// MATCH-ONLY: never called; it makes VC6 emit 0x00540da2 out of line.
tOutput& (*g_fn_00540da2)( tOutput&, const std::vector< tCharacterScore >& ) = &operator<<;

};

#include "Common/DataStore/DataStoreInput.h"

// Defined at their addresses below; the reader that follows calls them.
template<> void std::vector< tCharacterScore >::reserve( size_type _N );
template<> void std::vector< tCharacterScore >::push_back( const tCharacterScore& _X );
template<> std::vector< tCharacterScore >::iterator std::vector< tCharacterScore >::erase( iterator first, iterator last );

// The SDK's template stream operator for a vector (DataStoreInput.h), for character scores
// (tTeamInfo::StreamIn, 0x00540d38).
namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x00540df8
tInput& operator>>( tInput& input, std::vector< tCharacterScore >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tCharacterScore type;
		input >> type;
		value.push_back( type );
	}

	return input;
}

};

// Defined at its address below; the push_back calls it.
template<> void std::vector< tCharacterScore >::insert( iterator _P, size_type _M, const tCharacterScore& _X );

// The library's vector::reserve for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00540eb3
template<> void std::vector< tCharacterScore >::reserve( size_type _N )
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
void fn_00540eb3_use( std::vector< tCharacterScore >& v, unsigned int n )
{
	v.reserve( n );
}

// The game's out-of-line copy of the library's vector::push_back (<vector>) for character scores;
// insert( end(), _X ) is inlined down to the call of insert( _P, 1, _X ) (0x00540fd5).
// HYPOTHESIS: the element type, from the reader of vector< tCharacterScore > (0x00540df8) before
// it, whose template pushes back each element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x0042cb45.
// FUNCTION: STARFLEETOP 0x00540f6d
template<> void std::vector< tCharacterScore >::push_back( const tCharacterScore& _X )
{
	insert(end(), _X);
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00540f7e
template<>
std::vector< tCharacterScore >::iterator std::vector< tCharacterScore >::erase( iterator first, iterator last )
{
	tCharacterScore *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00540f7e_use( std::vector< tCharacterScore >& v )
{
	tCharacterScore* (std::vector< tCharacterScore >::*range_erase)( tCharacterScore*, tCharacterScore* ) = &std::vector< tCharacterScore >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// The library's vector::insert( iterator, size_type, const T& ) for the same element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00540fd5
template<> void std::vector< tCharacterScore >::insert( iterator _P, size_type _M, const tCharacterScore& _X )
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

// MATCH-ONLY: the callers of the three push_back copies are in other units; taking their
// addresses keeps the specializations above out of line in this unit.
void fn_005406d7_user( std::vector< tMissionProfile >* profiles, const tMissionProfile& profile,
	std::vector< tServCharacter >* characters, const tServCharacter& character,
	std::vector< tCharacterScore >* scores, const tCharacterScore& score )
{
	void (std::vector< tCharacterScore >::*addScore)( const tCharacterScore& ) = &std::vector< tCharacterScore >::push_back;
	(scores->*addScore)( score );
	void (std::vector< tMissionProfile >::*addProfile)( const tMissionProfile& ) = &std::vector< tMissionProfile >::push_back;
	(profiles->*addProfile)( profile );
	void (std::vector< tServCharacter >::*addCharacter)( const tServCharacter& ) = &std::vector< tServCharacter >::push_back;
	(characters->*addCharacter)( character );
}
