// Unit:      unsorted/fn_0053CD72.cpp
// Functions: 0x0053cd72 to 0x0053cf87, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp
#include <vector>
#include "unsorted/tMissionCompleteResults.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tTeamMissionCompleteResults.h"
#include "Common/DataStore/DataStoreOutput.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0053cf1f_owner
{
public:
	int fn_0053cf1f(int a1);
	int fn_0053cf87(int, int, int);
	int fn_0053cf30(int, int);
	void fn_0053ce5f(int);

	char	pad00[0x8];
	int	m_8;
};

// HYPOTHESIS: the output operator of the same vector; the element is passed to the tStreamable
// operator unadjusted.
// FUNCTION: STARFLEETOP 0x0053cd72
nDataStore::tOutput& fn_0053cd72( nDataStore::tOutput& output, const std::vector< tObject_0053d20b >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tObject_0053d20b >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *(const nDataStore::tStreamable*)i;
	}

	return output;
}

// HYPOTHESIS: the elements are tTeamMissionCompleteResults, which the constructor and destructor
// show; the vector's symbol keeps the placeholder element tObject_0053d20b.
// FUNCTION: STARFLEETOP 0x0053cdcb
nDataStore::tInput& fn_0053cdcb( nDataStore::tInput& input, std::vector< tObject_0053d20b >& value )
{
	((fn_0053cf1f_owner*)&value)->fn_0053cf30( (int)value.begin(), (int)value.end() );

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_0053cf1f_owner*)&value)->fn_0053ce5f( size );

	for( int i = 0; i < size; i++ )
	{
		tTeamMissionCompleteResults type;
		input >> type;
		((fn_0053cf1f_owner*)&value)->fn_0053cf1f( (int)&type );
	}

	return input;
}

// The library's vector::reserve for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053ce5f
template<> void std::vector< tObject_0053d20b >::reserve( size_type _N )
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
void fn_0053ce5f_use( std::vector< tObject_0053d20b >& v, unsigned int n )
{
	v.reserve( n );
}

// FUNCTION: STARFLEETOP 0x0053cf1f
int fn_0053cf1f_owner::fn_0053cf1f(int a1)
{
	return fn_0053cf87(m_8, 1, a1);
}

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fa94.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053cf30
template<>
std::vector< tObject_0053d20b >::iterator std::vector< tObject_0053d20b >::erase( iterator first, iterator last )
{
	tObject_0053d20b *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0053cf30_use( std::vector< tObject_0053d20b >& v )
{
	tObject_0053d20b* (std::vector< tObject_0053d20b >::*range_erase)( tObject_0053d20b*, tObject_0053d20b* ) = &std::vector< tObject_0053d20b >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// MATCH-ONLY: declared only, so that the library's _Construct stays a call.
namespace std { template<> void _Construct( tObject_0053d20b* _P, const tObject_0053d20b& _V ); }

// The library's vector::insert( iterator, size_type, const T& ) for the element of
// tMissionCompleteResults's vector.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0053cf87
template<> void std::vector< tObject_0053d20b >::insert( iterator _P, size_type _M, const tObject_0053d20b& _X )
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

// MATCH-ONLY: never called; the specialization of 0x0053cf87 is inline, and this makes VC6 emit it.
void fn_0053cf87_use( std::vector< tObject_0053d20b >* v, const tObject_0053d20b& value )
{
	void (std::vector< tObject_0053d20b >::*insert)( tObject_0053d20b*, unsigned int, const tObject_0053d20b& ) = &std::vector< tObject_0053d20b >::insert;
	(v->*insert)( v->end(), 1, value );
}
