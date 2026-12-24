// Unit:      unsorted/fn_005CCC03.cpp
// Functions: 0x005ccc03 to 0x005ccf59, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>

#include "unsorted/fn_005cd4b1_tree.h"
#include "unsorted/fn_005ccd56_class.h"

#include "unsorted/fn_005ccd8e_elem.h"
#include "unsorted/fn_005ccea0_vector.h"




// The vector of 0x005ccd8e is in unsorted/fn_005ccd8e_vector.h; empty lines keep the line numbers.
#include "unsorted/fn_005ccd8e_vector.h"





















































// MATCH-ONLY: nothing here destroys such a vector; this makes the unit emit the destructor below.
// Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tDataHandler_vector( std::vector<nSwitch::tDataHandler*>* v )
{
	typedef std::vector<nSwitch::tDataHandler*> tVector;
	v->~tVector();
}
#pragma inline_depth()

// The destructor of 0x005ccd5b is in unsorted/fn_005ccd8e_elem.h; empty lines keep the line numbers.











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
