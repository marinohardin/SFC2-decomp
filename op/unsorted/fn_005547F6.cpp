#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_005547F6.cpp
// Functions: 0x005547f6 to 0x00554c96, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tGetFleetDataRequest__tGetFleetDataResponse.h"
#include <vector>

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005549d4_owner
{
public:
	int fn_005549d4(int a1);
	int fn_00554a3c(const int&, int, int);

	char	pad00[0x8];
	int	m_8;
};

// The vector members the stream operator uses are only declared, so that they are called.
template<> std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::iterator std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::erase( iterator _F, iterator _L );
template<> void std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::reserve( size_type _N );
template<> void std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::insert( iterator _P, size_type _M, const nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo& _X );

// MATCH-ONLY: gives the caller (0x005549d4) the library's name for 0x00554a3c. The caller's claim
// returns an int and the insert returns nothing, so the insert is called as returning one. a1
// is a reference so that the caller pushes its member straight from memory.
inline int fn_005549d4_owner::fn_00554a3c( const int& a1, int a2, int a3 )
{
	typedef nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo tElement;
	typedef void (std::vector< tElement >::*tInsert)( tElement*, unsigned int, const tElement& );
	typedef int (fn_005549d4_owner::*tIntInsert)( int, int, int );
	return (this->*(tIntInsert)(tInsert)&std::vector< tElement >::insert)( a1, a2, a3 );
}

// MATCH-ONLY: the library's _Construct for that element, calling the name 0x00554c96 is claimed with.
void fn_00554c96( nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo* _P, const nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo& _V );
namespace std
{
template<> inline void _Construct( nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo* _P, const nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo& _V )
{
	fn_00554c96( _P, _V );
}
}

// MATCH-ONLY: the library's vector destructor for that element, written out so that the claim has
// a line of its own.
// FUNCTION: STARFLEETOP 0x005547f6
template<>
inline std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the destructor.
#pragma inline_depth( 0 )
void fn_emit_005547f6( std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo > *v )
{
	v->~vector();
}
#pragma inline_depth()

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0055482b
template<> tOutput& operator<<( tOutput& output, const std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00554884
template<> tInput& operator>>( tInput& input, std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_005549d4_owner*)&value)->fn_005549d4( (int)&type );
	}

	return input;
}

};

// The library's vector::reserve for that element.
// FUNCTION: STARFLEETOP 0x00554918
template<> void std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::reserve( size_type _N )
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

// FUNCTION: STARFLEETOP 0x005549d4
int fn_005549d4_owner::fn_005549d4(int a1)
{
	return fn_00554a3c(m_8, 1, a1);
}

// The library's vector::erase( first, last ) for that element.
// FUNCTION: STARFLEETOP 0x005549e5
template<> std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::iterator std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::erase( iterator _F, iterator _L )
{
	iterator _S = std::copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return _F;
}

// The library's vector::insert( iterator, size_type, const T& ) for that element.
// FUNCTION: STARFLEETOP 0x00554a3c
template<> void std::vector< nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo >::insert( iterator _P, size_type _M, const nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo& _X )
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

// HYPOTHESIS: the library's _Construct for that vector's element.
// FUNCTION: STARFLEETOP 0x00554c96
void fn_00554c96( nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo* _P, const nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo& _V )
{
	new( (void*)_P ) nStoredProcedureArguments::tGetFleetDataRequest::tGetFleetDataResponse::tFleetIconInfo( _V );
}
