// Unit:      unsorted/fn_005CCC03.cpp
// Functions: 0x005ccc03 to 0x005ccf59, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>

#include "unsorted/fn_005cd4b1_tree.h"
#include "unsorted/fn_005ccd56_class.h"

namespace nSwitch { class tDataHandler; }
class fn_005ccea0_object;

// MATCH-ONLY: defined in unsorted/fn_005CD000.cpp.
template<> std::vector<fn_005ccea0_object*>::~vector();

// HYPOTHESIS: a vector of 16-byte elements and its resize(), laid out as VC6's std::vector; the
// element and the owner are not recovered. 0x005ccf59 is its insert and 0x005cd17c its erase.
struct fn_005cde02_elem;
void fn_005cdcdc( fn_005cde02_elem* _P, const fn_005cde02_elem& _V );

struct fn_005ccd8e_elem
{
	// HYPOTHESIS: the element's destructor and assignment operator.
	void fn_005cce00();
	fn_005ccd8e_elem& fn_005cde70( const fn_005ccd8e_elem& _X );

	char	m_00[16];
};

class fn_005ccd8e_vector
{
public:
	typedef fn_005ccd8e_elem* iterator;
	void fn_005ccd8e(unsigned int count, const fn_005ccd8e_elem& value);
	void fn_005ccf59(iterator where, unsigned int count, const fn_005ccd8e_elem& value);
	iterator fn_005cd17c(iterator first, iterator last);
	unsigned int size() const { return m_first == 0 ? 0 : m_last - m_first; }
	iterator begin() { return m_first; }
	iterator end() { return m_last; }
	// MATCH-ONLY: the library's helpers, inlined by the original.
	static void _Construct( iterator _P, const fn_005ccd8e_elem& _V )
		{ fn_005cdcdc( (fn_005cde02_elem*)_P, *(const fn_005cde02_elem*)&_V ); }
	iterator _Allocate( int _N, iterator )
		{if( _N < 0 )
			_N = 0;
		return (iterator)operator new( (unsigned int)_N * sizeof( fn_005ccd8e_elem ) ); }
	void _Destroy( iterator _F, iterator _L )
		{for( ; _F != _L; ++_F )
			_F->fn_005cce00(); }
	iterator _Ucopy( const fn_005ccd8e_elem* _F, const fn_005ccd8e_elem* _L, iterator _P )
		{for( ; _F != _L; ++_P, ++_F )
			_Construct( _P, *_F );
		return _P; }
	void _Ufill( iterator _F, unsigned int _N, const fn_005ccd8e_elem& _X )
		{for( ; 0 < _N; --_N, ++_F )
			_Construct( _F, _X ); }
	void _Fill( iterator _F, iterator _L, const fn_005ccd8e_elem& _X )
		{for( ; _F != _L; ++_F )
			_F->fn_005cde70( _X ); }
	iterator _Copy_backward( iterator _F, iterator _L, iterator _X )
		{while( _F != _L )
			(--_X)->fn_005cde70( *--_L );
		return _X; }

	char		m_00[4];
	iterator	m_first;
	iterator	m_last;
	iterator	m_end;
};

// MATCH-ONLY: nothing here destroys such a vector; this makes the unit emit the destructor below.
// Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tDataHandler_vector( std::vector<nSwitch::tDataHandler*>* v )
{
	typedef std::vector<nSwitch::tDataHandler*> tVector;
	v->~tVector();
}
#pragma inline_depth()

// HYPOTHESIS: the table names this destructor for a vector of nSwitch::tDataHandler*, but it walks
// 16-byte elements and destroys each with 0x005cce00.
// FUNCTION: STARFLEETOP 0x005ccd5b
template<> std::vector<nSwitch::tDataHandler*>::~vector()
{
	fn_005ccd8e_elem* l = (fn_005ccd8e_elem*)_Last;
	for( fn_005ccd8e_elem* p = (fn_005ccd8e_elem*)_First; p != l; p++ )
		p->fn_005cce00();
	operator delete( _First );
	_First = 0, _Last = 0, _End = 0;
}

// FUNCTION: STARFLEETOP 0x005ccd8e
void fn_005ccd8e_vector::fn_005ccd8e(unsigned int count, const fn_005ccd8e_elem& value)
{
	if( size() < count )
		fn_005ccf59( end(), count - size(), value );
	else if( count < size() )
		fn_005cd17c( begin() + count, end() );
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005ccdef_owner
{
public:
	int fn_005ccdef(int a1);
	int fn_005cd590(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005ccdef
int fn_005ccdef_owner::fn_005ccdef(int a1)
{
	return fn_005cd590(m_8, 1, a1);
}

// HYPOTHESIS: the element is itself a vector, of 0x14-byte objects that 0x005ccd56 destroys.
// MATCH-ONLY: auto_inline off keeps the call in 0x005ccf59, as the original has it.
#pragma auto_inline( off )
// FUNCTION: STARFLEETOP 0x005cce00
void fn_005ccd8e_elem::fn_005cce00()
{
	char*& first = *(char**)( m_00 + 4 );
	char*& last = *(char**)( m_00 + 8 );
	char* l = last;
	for( char* p = first; p != l; p += 0x14 )
		((fn_005ccd56_class*)p)->~fn_005ccd56_class();
	operator delete( first );
	first = 0, last = 0, *(char**)( m_00 + 12 ) = 0;
}
#pragma auto_inline()

// HYPOTHESIS: a std::map from an id to a vector of pointers, and this is its operator[],
// as 0x005719df is for the database's index.
class fn_005ccea0_object;
struct fn_005ccea0_map : public std::map<long, std::vector<fn_005ccea0_object*> > {
	std::vector<fn_005ccea0_object*>& fn_005ccea0(const long& key);
};

// FUNCTION: STARFLEETOP 0x005ccea0
std::vector<fn_005ccea0_object*>& fn_005ccea0_map::fn_005ccea0(const long& key)
{
	iterator it = insert(value_type(key, std::vector<fn_005ccea0_object*>())).first;
	return (*it).second;
}

// FUNCTION: STARFLEETOP 0x005ccf19
void fn_005cd4b1_tree::fn_005ccf19()
{
	fn_005cd4b1(begin(), end());
	operator delete(m_head);
	m_head = 0, m_size = 0;
	operator delete(m_nil);
	m_nil = 0;
}

// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x005ccf59
void fn_005ccd8e_vector::fn_005ccf59( iterator _P, unsigned int _M, const fn_005ccd8e_elem& _X )
{
	if( (unsigned int)(m_end - m_last) < _M )
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		iterator _S = _Allocate( _N, (iterator)0 );
		iterator _Q = _Ucopy( m_first, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, m_last, _Q + _M );
		_Destroy( m_first, m_last );
		operator delete( m_first );
		m_end = _S + _N;
		m_last = _S + size() + _M;
		m_first = _S; }
	else if( (unsigned int)(m_last - _P) < _M )
		{_Ucopy( _P, m_last, _P + _M );
		_Ufill( m_last, _M - (m_last - _P), _X );
		_Fill( _P, m_last, _X );
		m_last += _M; }
	else if( 0 < _M )
		{_Ucopy( m_last - _M, m_last, m_last );
		_Copy_backward( _P, m_last - _M, m_last );
		_Fill( _P, _P + _M, _X );
		m_last += _M; }
}
