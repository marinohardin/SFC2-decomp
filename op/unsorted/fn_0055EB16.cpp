// Unit:      unsorted/fn_0055EB16.cpp
// Functions: 0x0055eb16 to 0x0055eec6, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp
#include <new>
#include <xmemory>
#include "unsorted/tNotify.h"
#include "unsorted/fn_0055f15e_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include <vector>

void dc_ConstructNotify(tNotify* _P, const tNotify& _V);

// HYPOTHESIS: the container is a std::vector<tNotify>; this is its layout.
struct fn_0055eb16_layout
{
	char		allocator;
	tNotify*	first;
	tNotify*	last;
	tNotify*	limit;

	unsigned int size() const { return first == 0 ? 0 : last - first; }
};

// MATCH-ONLY: the library's _Ucopy, calling the construct helper by the name the tree gives it.
inline tNotify* fn_0055eb16_ucopy( const tNotify* _F, const tNotify* _L, tNotify* _P )
{
	for( ; _F != _L; ++_P, ++_F )
		dc_ConstructNotify( _P, *_F );
	return _P;
}

// FUNCTION: STARFLEETOP 0x0055eb16
fn_0055eb81_Member::fn_0055eb81_Member( const fn_0055eb81_Member& other )
{
	const fn_0055eb16_layout& from = *(const fn_0055eb16_layout*)&other;
	fn_0055eb16_layout* to = (fn_0055eb16_layout*)this;
	to->allocator = from.allocator;
	to->first = std::allocator<tNotify>().allocate( from.size(), (void*)0 );
	to->last = fn_0055eb16_ucopy( from.first, from.last, to->first );
	to->limit = to->last;
}

// HYPOTHESIS: the library vector's destructor for tNotify, under the name the tree calls it by.
// FUNCTION: STARFLEETOP 0x0055eb81
void __fastcall dc_DestroyNotifies( void* object )
{
	fn_0055eb16_layout* vec = (fn_0055eb16_layout*)object;
	tNotify* last = vec->last;
	for( tNotify* it = vec->first; it != last; ++it )
		it->~tNotify();
	operator delete( vec->first );
	vec->first = 0;
	vec->last = 0;
	vec->limit = 0;
}

// HYPOTHESIS: the stream output of the member at +0x10 of tGetNotifiesResponse, the library
// vector's operator<< for tNotify under the name the tree calls it by.
// FUNCTION: STARFLEETOP 0x0055ebb9
nDataStore::tOutput& dc_WriteNotifies( nDataStore::tOutput& output, const fn_0055eb81_Member& member )
{
	const std::vector< tNotify >& value = *(const std::vector< tNotify >*)&member;

	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tNotify >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// HYPOTHESIS: the library's vector::insert(iterator, size_type, const T&) for tNotify; the
// vector's class is not recovered.
class fn_0055eec6_vector
{
public:
	void dc_InsertNotifies( tNotify* pos, unsigned int m, const tNotify& x );
	void dc_ReserveNotifies( unsigned int n );
	tNotify* dc_EraseNotifies( tNotify* first, tNotify* last );

	char		pad00[0x4];
	tNotify*	first;
	tNotify*	last;
	tNotify*	limit;

	// MATCH-ONLY: the library vector's clear, inlined by 0x0055ec2e.
	tNotify* begin() { return first; }
	tNotify* end() { return last; }
	void clear() { dc_EraseNotifies( begin(), end() ); }

	// MATCH-ONLY: the library vector's members that reserve inlines.
	unsigned int capacity() const { return first == 0 ? 0 : limit - first; }
	unsigned int size() const { return first == 0 ? 0 : last - first; }
	tNotify* _Ucopy( const tNotify* _F, const tNotify* _L, tNotify* _P )
		{for( ; _F != _L; ++_P, ++_F )
			dc_ConstructNotify( _P, *_F );
		return _P; }
	void _Destroy( tNotify* _F, tNotify* _L )
		{for( ; _F != _L; ++_F )
			_F->~tNotify(); }
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055ee52_owner
{
public:
	int dc_AppendNotify(int a1);
	int dc_InsertNotifies(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// HYPOTHESIS: the stream input of the same member, the library vector's operator>> for tNotify.
// FUNCTION: STARFLEETOP 0x0055ec2e
nDataStore::tInput& dc_ReadNotifies( nDataStore::tInput& input, fn_0055eb81_Member& member )
{
	((fn_0055eec6_vector*)&member)->clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	((fn_0055eec6_vector*)&member)->dc_ReserveNotifies( size );

	for( int i = 0; i < size; i++ )
	{
		tNotify type;
		input >> type;
		((fn_0055ee52_owner*)&member)->dc_AppendNotify( (int)&type );
	}

	return input;
}

// HYPOTHESIS: the library's _Construct for a tNotify element.
// FUNCTION: STARFLEETOP 0x0055ece2
void dc_ConstructNotify(tNotify* _P, const tNotify& _V)
{
	new ((void*)_P) tNotify(_V);
}

// The compiler's own copy constructor of tNotify, emitted for the construct helper above.
// FUNCTION: STARFLEETOP 0x0055ed0f ??0tNotify@@QAE@ABV0@@Z

// HYPOTHESIS: the library's vector::reserve for tNotify.
// FUNCTION: STARFLEETOP 0x0055ed77
void fn_0055eec6_vector::dc_ReserveNotifies( unsigned int _N )
{
	if( capacity() < _N )
	{
		tNotify* _S = std::_Allocate( (int)_N, (tNotify*)0 );
		_Ucopy( first, last, _S );
		_Destroy( first, last );
		operator delete( first );
		limit = _S + _N;
		last = _S + size();
		first = _S;
	}
}

// FUNCTION: STARFLEETOP 0x0055ee52
int fn_0055ee52_owner::dc_AppendNotify(int a1)
{
	return dc_InsertNotifies(m_8, 1, a1);
}

inline void fn_00571e33_construct( tNotify* p, const tNotify& v )
{
	dc_ConstructNotify( p, v );
}

// HYPOTHESIS: 0x0055f15e is tNotify's copy assignment (unsorted/fn_0055F000.cpp).
inline void fn_00571e33_assign( tNotify* p, const tNotify& v )
{
	( (fn_0055f15e_owner*)p )->fn_0055f15e( *(const fn_0055f15e_owner*)&v );
}

#include "unsorted/fn_00571e33_insert.h"

// MATCH-ONLY: the library's std::copy, assigning through 0x0055f15e.
inline tNotify* fn_0055ee63_copy( const tNotify* _F, const tNotify* _L, tNotify* _X )
{
	for( ; _F != _L; ++_X, ++_F )
		fn_00571e33_assign( _X, *_F );
	return _X;
}

// HYPOTHESIS: the library's vector::erase( first, last ) for tNotify.
// FUNCTION: STARFLEETOP 0x0055ee63
tNotify* fn_0055eec6_vector::dc_EraseNotifies( tNotify* _F, tNotify* _L )
{
	tNotify* _S = fn_0055ee63_copy( _L, last, _F );
	_Destroy( _S, last );
	last = _S;
	return _F;
}

// FUNCTION: STARFLEETOP 0x0055eec6
void fn_0055eec6_vector::dc_InsertNotifies( tNotify* pos, unsigned int m, const tNotify& x )
{
	FN_00571E33_INSERT_BODY( tNotify, first, last, limit, size(), pos, m, x )
}
