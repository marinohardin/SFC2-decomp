#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_00557C15.cpp
// Functions: 0x00557c15 to 0x00557e2a, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0055809f_Record.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"
#include "unsorted/tMetaSpecLoader.h"
#include <vector>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00557dc2_owner
{
public:
	int fn_00557dc2(int a1);
	int fn_00557e2a(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// The vector members the stream operator uses are only declared, so that they are called.
template<> std::vector< tMetaSpecLoader::tCreateShipParams >::iterator std::vector< tMetaSpecLoader::tCreateShipParams >::erase( iterator _F, iterator _L );
template<> void std::vector< tMetaSpecLoader::tCreateShipParams >::reserve( size_type _N );

// Defined in unsorted/fn_005577BA.cpp (0x005578e5).
void fn_005578e5(tMetaSpecLoader::tCreateShipParams* _P, int _V);

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x005578e5 as this element's _Construct.
template<> inline void _Construct( tMetaSpecLoader::tCreateShipParams* _P, const tMetaSpecLoader::tCreateShipParams& _V )
{
	fn_005578e5( _P, (int)&_V );
}
};

// FUNCTION: STARFLEETOP 0x00557c15
nDataStore::tOutput& fn_00557c15( nDataStore::tOutput& output, const fn_005578b0_Vector& value )
{
	// MATCH-ONLY: the request's vector, read as the standard vector it probably is.
	const std::vector< tMetaSpecLoader::tCreateShipParams >& params = *(const std::vector< tMetaSpecLoader::tCreateShipParams >*)&value;

	int32u size = params.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tMetaSpecLoader::tCreateShipParams >::const_iterator i = params.begin();
		 i != params.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00557c6e
template<> tInput& operator>>( tInput& input, std::vector< tMetaSpecLoader::tCreateShipParams >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tMetaSpecLoader::tCreateShipParams type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_00557dc2_owner*)&value)->fn_00557dc2( (int)&type );
	}

	return input;
}

};

// The library's vector::reserve for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00557d02
template<> void std::vector< tMetaSpecLoader::tCreateShipParams >::reserve( size_type _N )
{
	if( capacity() < _N )
	{
		iterator _S = allocator.allocate( _N, (void *)0 );
		_Ucopy( _First, _Last, _S );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size();
		_First = _S;
	}
}

// FUNCTION: STARFLEETOP 0x00557dc2
int fn_00557dc2_owner::fn_00557dc2(int a1)
{
	return fn_00557e2a(m_8, 1, a1);
}

// HYPOTHESIS: the element's assignment is the function at 0x0055809f, claimed on a placeholder
// record.
// MATCH-ONLY: a stand-in element, so that the library's copy calls that function.
struct fn_00557dd3_Element
{
	fn_00557dd3_Element& operator=( const fn_00557dd3_Element& other )
	{
		((fn_0055809f_Record*)this)->fn_0055809f( (const fn_0055809f_Record*)&other );
		return *this;
	}

	char	pad00[0x24];
};

// The library's vector::erase of a range for this element.
// FUNCTION: STARFLEETOP 0x00557dd3
template<> std::vector< tMetaSpecLoader::tCreateShipParams >::iterator std::vector< tMetaSpecLoader::tCreateShipParams >::erase( iterator _F, iterator _L )
{
	iterator _S = (iterator)copy( (fn_00557dd3_Element*)_L, (fn_00557dd3_Element*)end(), (fn_00557dd3_Element*)_F );
	_Destroy( _S, end() );
	_Last = _S;
	return _F;
}

// The library's vector::insert( iterator, size_type, const T& ), which the push_back at 0x00557dc2
// calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; the casts make the
// library's fill and copy_backward call the element's assignment at 0x0055809f.
// FUNCTION: STARFLEETOP 0x00557e2a
template<> void std::vector< tMetaSpecLoader::tCreateShipParams >::insert( iterator _P, size_type _M, const tMetaSpecLoader::tCreateShipParams& _X )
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
		fill( (fn_00557dd3_Element*)_P, (fn_00557dd3_Element*)_Last, (const fn_00557dd3_Element&)_X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( (fn_00557dd3_Element*)_P, (fn_00557dd3_Element*)( _Last - _M ), (fn_00557dd3_Element*)_Last );
		fill( (fn_00557dd3_Element*)_P, (fn_00557dd3_Element*)( _P + _M ), (const fn_00557dd3_Element&)_X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; it makes the compiler emit the insert above out of line.
void fn_00557e2a_use( std::vector< tMetaSpecLoader::tCreateShipParams >* elements, const tMetaSpecLoader::tCreateShipParams& value )
{
	elements->insert( elements->end(), 1, value );
}
