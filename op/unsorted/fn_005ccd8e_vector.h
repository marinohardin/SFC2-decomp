//	fn_005ccd8e_vector.h: the vector of 16-byte elements that 0x005ccd8e resizes.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ccd8e_vector_h
#define fn_005ccd8e_vector_h 1

#include "unsorted/fn_005ccd8e_elem.h"

// HYPOTHESIS: a vector of 16-byte elements and its resize(), laid out as VC6's std::vector; the
// element and the owner are not recovered. 0x005ccf59 is its insert and 0x005cd17c its erase.
struct fn_005cde02_elem;
void fn_005cdcdc( fn_005cde02_elem* _P, const fn_005cde02_elem& _V );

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
	iterator _Copy( iterator _F, iterator _L, iterator _X )
		{for( ; _F != _L; ++_X, ++_F )
			_X->fn_005cde70( *_F );
		return _X; }
	iterator _Copy_backward( iterator _F, iterator _L, iterator _X )
		{while( _F != _L )
			(--_X)->fn_005cde70( *--_L );
		return _X; }

	char		m_00[4];
	iterator	m_first;
	iterator	m_last;
	iterator	m_end;
};

#endif // fn_005ccd8e_vector_h
