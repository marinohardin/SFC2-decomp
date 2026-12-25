#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_0054C000.cpp
// Functions: 0x0054c645 to 0x0054ca35, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/StoredProcedures/MapProcedures/MetaMapDataRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// The library's _Construct(_P, _V) at 0x0054ca35 is claimed on the element's stand-in of
// unsorted/fn_0054CACB.cpp; here the same elements are tClientHex.
class fn_0054cacb_elem;
namespace std { void _Construct(fn_0054cacb_elem* _P, const fn_0054cacb_elem& _V); }

typedef nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex fn_0054c6bb_elem;

// HYPOTHESIS: an STL vector of 44-byte elements (an allocator byte, then first, last and end).
struct fn_0054c6bb_vector
{
	char m00;
	fn_0054c6bb_elem *_First;
	fn_0054c6bb_elem *_Last;
	fn_0054c6bb_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_0054c6bb_elem *_F, fn_0054c6bb_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_0054c6bb_elem(); }
	fn_0054c6bb_elem *_Ucopy(const fn_0054c6bb_elem *_F, const fn_0054c6bb_elem *_L,
		fn_0054c6bb_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			std::_Construct((fn_0054cacb_elem*)_P, *(const fn_0054cacb_elem*)_F);
		return (_P); }
	void _Ufill(fn_0054c6bb_elem *_F, unsigned int _N, const fn_0054c6bb_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			std::_Construct((fn_0054cacb_elem*)_F, *(const fn_0054cacb_elem*)&_X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_0054c6bb_elem *_Allocate(int _N, fn_0054c6bb_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_0054c6bb_elem *)operator new((unsigned int)_N * sizeof (fn_0054c6bb_elem))); }
	void _Fill(fn_0054c6bb_elem *_F, fn_0054c6bb_elem *_L, const fn_0054c6bb_elem &_X)
		{for (; _F != _L; ++_F)
			_F->operator=(_X); }
	fn_0054c6bb_elem *_Copy_backward(fn_0054c6bb_elem *_F, fn_0054c6bb_elem *_L,
		fn_0054c6bb_elem *_X)
		{while (_F != _L)
			(--_X)->operator=(*--_L);
		return (_X); }
	// HYPOTHESIS: insert(_P, _M, _X).
	void fn_0054c6bb(fn_0054c6bb_elem *_P, unsigned int _M, const fn_0054c6bb_elem &_X);
};

// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x0054c6bb
void fn_0054c6bb_vector::fn_0054c6bb(fn_0054c6bb_elem *_P, unsigned int _M, const fn_0054c6bb_elem &_X)
{
	if ((unsigned int)(_End - _Last) < _M)
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		fn_0054c6bb_elem *_S = _Allocate(_N, (fn_0054c6bb_elem *)0);
		fn_0054c6bb_elem *_Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, _Last, _Q + _M);
		_Destroy(_First, _Last);
		operator delete(_First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S; }
	else if ((unsigned int)(_Last - _P) < _M)
		{_Ucopy(_P, _Last, _P + _M);
		_Ufill(_Last, _M - (_Last - _P), _X);
		_Fill(_P, _Last, _X);
		_Last += _M; }
	else if (0 < _M)
		{_Ucopy(_Last - _M, _Last, _Last);
		_Copy_backward(_P, _Last - _M, _Last);
		_Fill(_P, _P + _M, _X);
		_Last += _M; }
}

// The vector's erase is only declared, so that resize calls it.
template<> std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::iterator std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::erase( iterator _F, iterator _L );

// HYPOTHESIS: the library's vector resize for this element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054c64f
template<> void std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::resize( size_type _N, const nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex& _X )
{
	if (size() < _N)
		// MATCH-ONLY: insert, called as the claim of its body declares it.
		((fn_0054c6bb_vector*)this)->fn_0054c6bb(end(), _N - size(), _X);
	else if (_N < size())
		erase(begin() + _N, end());
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0054c64f_use( std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >& v, const nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex& x )
{
	v.resize( 1, x );
}

// The callees that the unit of 0x0054cacb claims.
#include "unsorted/fn_0054cb8b_owner.h"




#include "unsorted/fn_0054cacb_elem.h"








template<> void std::vector< fn_0054cacb_elem >::reserve( size_type _N );

// MATCH-ONLY: the library's erase, written out as a specialization so the copy's body sits here.
// FUNCTION: STARFLEETOP 0x0054c8f1
template<> std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::iterator std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::erase( iterator _F, iterator _L )
{
	iterator _S = std::copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054c948
template<> tOutput& operator<<( tOutput& output, const std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054c9a1
template<> tInput& operator>>( tInput& input, std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	// MATCH-ONLY: reserve and push_back, called as the unit that claims their bodies declares them.
	((std::vector< fn_0054cacb_elem >*)&value)->reserve( size );

	for( int i = 0; i < size; i++ )
	{
		nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex type;
		input >> type;
		((fn_0054cb8b_owner*)&value)->fn_0054cb8b( (int)&type );
	}

	return input;
}

};

#include <new>

// HYPOTHESIS: the library's _Construct for this unit's element, a tClientHex.
namespace std
{
// FUNCTION: STARFLEETOP 0x0054ca35
void _Construct(fn_0054cacb_elem* _P, const fn_0054cacb_elem& _V)
{
	new ((void*)_P) fn_0054c6bb_elem(*(const fn_0054c6bb_elem*)&_V);
}
}

// 0x0054ca62 is tClientHex's implicit copy constructor: the original declares none, and the
// _Construct above calls it. It has no source line of its own.
// FUNCTION: STARFLEETOP 0x0054ca62 ??0tClientHex@tResponse@tMetaMapDataRequest@nStoredProcedureArguments@@QAE@ABV0123@@Z
