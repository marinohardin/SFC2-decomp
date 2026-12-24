#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_00554000.cpp
// Functions: 0x00554004 to 0x00554223, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tClientCharacter.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005541af_owner
{
public:
	int body_005541af(int a1);
	int fn_00554223(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

inline int fn_005541af_owner::body_005541af(int a1)
{
	return fn_00554223(m_8, 1, a1);
}

#include "unsorted/fn_005541af_vector.h"

// HYPOTHESIS: the erase and reserve of the vector of characters that tAddItem lays out. A
// std::vector<tClientCharacter> here would emit an assignment operator that other units bind to.
void fn_005540a7( tClientCharacter* _P, const tClientCharacter& _V );

class fn_00554004_vector
{
public:
	tClientCharacter* fn_005541c0( tClientCharacter* first, tClientCharacter* last );
	void fn_005540d4( unsigned int n );
	tClientCharacter* begin() { return first; }
	tClientCharacter* end() { return last; }
	void clear() { fn_005541c0( begin(), end() ); }

	char			m_00;
	tClientCharacter*	first;
	tClientCharacter*	last;
	tClientCharacter*	limit;

	// MATCH-ONLY: the library vector's members that reserve inlines.
	unsigned int capacity() const { return first == 0 ? 0 : limit - first; }
	unsigned int size() const { return first == 0 ? 0 : last - first; }
	tClientCharacter* _Ucopy( const tClientCharacter* _F, const tClientCharacter* _L, tClientCharacter* _P )
		{for( ; _F != _L; ++_P, ++_F )
			fn_005540a7( _P, *_F );
		return _P; }
	void _Destroy( tClientCharacter* _F, tClientCharacter* _L )
		{for( ; _F != _L; ++_F )
			_F->~tClientCharacter(); }
};

// HYPOTHESIS: the stream operator for that vector. The shared header declares it void, so the
// original's returned stream (mov eax, esi) is missing.
// FUNCTION: STARFLEETOP 0x00554004
void fn_00554004( nDataStore::tInput& input, tAddItem& item )
{
	fn_00554004_vector& value = *(fn_00554004_vector*)&item;

	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.fn_005540d4( size );

	for( int i = 0; i < size; i++ )
	{
		tClientCharacter type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_005541af_vector*)&value)->fn_005541af( (int)&type );
	}
}

// HYPOTHESIS: the library's _Construct for tClientCharacter.
// FUNCTION: STARFLEETOP 0x005540a7
void fn_005540a7( tClientCharacter* _P, const tClientCharacter& _V )
{
	new( (void*)_P ) tClientCharacter( _V );
}

// HYPOTHESIS: the library's vector::reserve for tClientCharacter.
// FUNCTION: STARFLEETOP 0x005540d4
void fn_00554004_vector::fn_005540d4( unsigned int _N )
{
	if( capacity() < _N )
	{
		tClientCharacter* _S = std::_Allocate( (int)_N, (tClientCharacter*)0 );
		_Ucopy( first, last, _S );
		_Destroy( first, last );
		operator delete( first );
		limit = _S + _N;
		last = _S + size();
		first = _S;
	}
}

// FUNCTION: STARFLEETOP 0x005541af
void fn_005541af_vector::fn_005541af( int arg )
{
	((fn_005541af_owner *)this)->body_005541af(arg);
}

inline void fn_00571e33_construct( tClientCharacter* p, const tClientCharacter& v )
{
	fn_005540a7( p, v );
}

inline void fn_00571e33_assign( tClientCharacter* p, const tClientCharacter& v )
{
	p->fn_0042984d( v );
}

// MATCH-ONLY: the library's std::copy, assigning through 0x0042984d.
inline tClientCharacter* fn_005541c0_copy( const tClientCharacter* _F, const tClientCharacter* _L, tClientCharacter* _X )
{
	for( ; _F != _L; ++_X, ++_F )
		fn_00571e33_assign( _X, *_F );
	return _X;
}

// HYPOTHESIS: the library's vector::erase( first, last ) for tClientCharacter.
// FUNCTION: STARFLEETOP 0x005541c0
tClientCharacter* fn_00554004_vector::fn_005541c0( tClientCharacter* _F, tClientCharacter* _L )
{
	tClientCharacter* _S = fn_005541c0_copy( _L, last, _F );
	_Destroy( _S, last );
	last = _S;
	return _F;
}

// HYPOTHESIS: the library's vector::insert(iterator, size_type, const T&) for tClientCharacter;
// the vector's class is not recovered.
class fn_00554223_vector
{
public:
	void fn_00554223( tClientCharacter* pos, unsigned int m, const tClientCharacter& x );
	unsigned int size() const { return first == 0 ? 0 : last - first; }

	char			pad00[0x4];
	tClientCharacter*	first;
	tClientCharacter*	last;
	tClientCharacter*	limit;
};

#include "unsorted/fn_00571e33_insert.h"

// FUNCTION: STARFLEETOP 0x00554223
void fn_00554223_vector::fn_00554223( tClientCharacter* pos, unsigned int m, const tClientCharacter& x )
{
	FN_00571E33_INSERT_BODY( tClientCharacter, first, last, limit, size(), pos, m, x )
}
