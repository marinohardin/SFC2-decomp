#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_0055D344.cpp
// Functions: 0x0055d344 to 0x0055d86e, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tChatChannel.h"
#include <vector>

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw() as in
// unsorted/fn_00461000.cpp: the original keeps no unwind state in tChatChannel's destructor.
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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055d806_owner
{
public:
	int fn_0055d806(int a1);
	int fn_0055d86e(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// The element of the vectors below; empty lines keep the line numbers.
#include "unsorted/fn_0055d86e_elem.h"
























// HYPOTHESIS: the STL vector's assignment for that element, written out as a specialization.
// FUNCTION: STARFLEETOP 0x0055d344
template<> std::vector< fn_0055d86e_elem >& std::vector< fn_0055d86e_elem >::operator=( const std::vector< fn_0055d86e_elem >& _X )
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

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0055d344_use( std::vector< fn_0055d86e_elem >& v, const std::vector< fn_0055d86e_elem >& other )
{
	v = other;
}

// The vector members the stream operator uses are only declared, so that they are called.
template<> std::vector< tChatChannel >::iterator std::vector< tChatChannel >::erase( iterator _F, iterator _L );
template<> void std::vector< tChatChannel >::reserve( size_type _N );

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0055d51c
template<> tOutput& operator<<( tOutput& output, const std::vector< tChatChannel >& value )
{
	int32u size = value.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< tChatChannel >::const_iterator i = value.begin();
		 i != value.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0055d575
template<> tInput& operator>>( tInput& input, std::vector< tChatChannel >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		tChatChannel type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_0055d806_owner*)&value)->fn_0055d806( (int)&type );
	}

	return input;
}

};

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x0055d609 as this element's _Construct.
template<> inline void _Construct( tChatChannel* _P, const tChatChannel& _V )
{
	fn_0055d609( (fn_0055d86e_elem*)_P, *(const fn_0055d86e_elem*)&_V );
}
};

// HYPOTHESIS: the element is a tChatChannel, by the copy constructor called.
// FUNCTION: STARFLEETOP 0x0055d609
void fn_0055d609( fn_0055d86e_elem* _P, const fn_0055d86e_elem& _V )
{
	new ( (void*)_P ) tChatChannel( *(const tChatChannel*)&_V );
}

// The compiler's implicit destructor of tChatChannel.
// FUNCTION: STARFLEETOP 0x0055d636 ??1tChatChannel@@UAE@XZ

// HYPOTHESIS: the compiler's implicit assignment of a tChatChannel, on the stand-in element.
// FUNCTION: STARFLEETOP 0x0055d656
fn_0055d86e_elem& fn_0055d86e_elem::fn_0055d656( const fn_0055d86e_elem& other )
{
	m_04 = other.m_04;
	m_08 = other.m_08;
	m_0c = other.m_0c;
	m_1c = other.m_1c;
	return *this;
}

// The destructor is the compiler's own; the deleting destructor is written out.
// FUNCTION: STARFLEETOP 0x0055d72a
tChatChannel* tChatChannel::scalar_deleting_destructor( unsigned char flags )
{
	this->tChatChannel::~tChatChannel();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// MATCH-ONLY: the library's reserve, written out as a specialization so the copy's body sits here.
// FUNCTION: STARFLEETOP 0x0055d746
template<> void std::vector< tChatChannel >::reserve( size_type _N )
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

// FUNCTION: STARFLEETOP 0x0055d806
int fn_0055d806_owner::fn_0055d806(int a1)
{
	return fn_0055d86e(m_8, 1, a1);
}

void fn_0055d609(fn_0055d86e_elem*, const fn_0055d86e_elem&);

// MATCH-ONLY: the library's copy, inlined into the erase below, with the element's assignment
// called as 0x0055d656 is declared here.
inline fn_0055d86e_elem* fn_0055d817_copy(fn_0055d86e_elem* _F, fn_0055d86e_elem* _L, fn_0055d86e_elem* _X)
{
	for (; _F != _L; ++_X, ++_F)
		_X->fn_0055d656(*_F);
	return (_X);
}

// MATCH-ONLY: the library's erase, written out as a specialization so the copy's body sits here.
// FUNCTION: STARFLEETOP 0x0055d817
template<> std::vector< tChatChannel >::iterator std::vector< tChatChannel >::erase( iterator _F, iterator _L )
{
	iterator _S = (iterator)fn_0055d817_copy((fn_0055d86e_elem*)_L, (fn_0055d86e_elem*)end(), (fn_0055d86e_elem*)_F);
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}

// HYPOTHESIS: an STL vector (an allocator byte, then first, last and end) with the library's
// helpers inline.
struct fn_0055d86e_vector
{
	char m00;
	fn_0055d86e_elem *_First;
	fn_0055d86e_elem *_Last;
	fn_0055d86e_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_0055d86e_elem *_F, fn_0055d86e_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_0055d86e_elem(); }
	fn_0055d86e_elem *_Ucopy(const fn_0055d86e_elem *_F, const fn_0055d86e_elem *_L,
		fn_0055d86e_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_0055d609(_P, *_F);
		return (_P); }
	void _Ufill(fn_0055d86e_elem *_F, unsigned int _N, const fn_0055d86e_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_0055d609(_F, _X); }
	fn_0055d86e_elem *_Allocate(int _N, fn_0055d86e_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_0055d86e_elem *)operator new((unsigned int)_N * sizeof (fn_0055d86e_elem))); }
	void _Fill(fn_0055d86e_elem *_F, fn_0055d86e_elem *_L, const fn_0055d86e_elem &_X)
		{for (; _F != _L; ++_F)
			_F->fn_0055d656(_X); }
	fn_0055d86e_elem *_Copy_backward(fn_0055d86e_elem *_F, fn_0055d86e_elem *_L,
		fn_0055d86e_elem *_X)
		{while (_F != _L)
			(--_X)->fn_0055d656(*--_L);
		return (_X); }
};

// MATCH-ONLY: the class above declares this member as returning int for the tail call in
// 0x0055d806; the original body sets no result.
#pragma warning(disable : 4716)
// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x0055d86e
int fn_0055d806_owner::fn_0055d86e(int a1, int a2, int a3)
{
	fn_0055d86e_vector *v = (fn_0055d86e_vector*)this;
	fn_0055d86e_elem *_P = (fn_0055d86e_elem*)a1;
	unsigned int _M = a2;
	const fn_0055d86e_elem &_X = *(const fn_0055d86e_elem*)a3;

	if ((unsigned int)(v->_End - v->_Last) < _M)
		{unsigned int _N = v->size() + (_M < v->size() ? v->size() : _M);
		fn_0055d86e_elem *_S = v->_Allocate(_N, (fn_0055d86e_elem *)0);
		fn_0055d86e_elem *_Q = v->_Ucopy(v->_First, _P, _S);
		v->_Ufill(_Q, _M, _X);
		v->_Ucopy(_P, v->_Last, _Q + _M);
		v->_Destroy(v->_First, v->_Last);
		operator delete(v->_First);
		v->_End = _S + _N;
		v->_Last = _S + v->size() + _M;
		v->_First = _S; }
	else if ((unsigned int)(v->_Last - _P) < _M)
		{v->_Ucopy(_P, v->_Last, _P + _M);
		v->_Ufill(v->_Last, _M - (v->_Last - _P), _X);
		v->_Fill(_P, v->_Last, _X);
		v->_Last += _M; }
	else if (0 < _M)
		{v->_Ucopy(v->_Last - _M, v->_Last, v->_Last);
		v->_Copy_backward(_P, v->_Last - _M, v->_Last);
		v->_Fill(_P, _P + _M, _X);
		v->_Last += _M; }
}
