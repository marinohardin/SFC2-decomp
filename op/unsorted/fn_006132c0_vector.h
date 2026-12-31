//	fn_006132c0_vector.h: the vector of short strings whose insert is 0x006132c0.

#ifndef fn_006132c0_vector_h
#define fn_006132c0_vector_h 1

#include <memory>

#include "unsorted/Integer.h"
#include "unsorted/fn_0060f640_str.h"

void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V );

// HYPOTHESIS: the library's vector of the string class at 0x0060f640, as far as its insert of n
// copies (0x006132c0) needs it.
// MATCH-ONLY: written out so that 0x006132c0 constructs the elements through 0x00613e50 and
// assigns them through 0x0060f790 under their claimed names.
class fn_006132c0_vector
{
public:
	typedef fn_0060f640_str*	iterator;
	typedef const fn_0060f640_str*	const_iterator;

	void	fn_006132c0( fn_0060f640_str* _P, unsigned int _M, const fn_0060f640_str& _X );
	unsigned int	size() const { return _First == 0 ? 0 : _Last - _First; }

private:
	void	_Destroy( iterator _F, iterator _L )
	{
		for ( ; _F != _L; ++_F )
			_F->~fn_0060f640_str();
	}
	iterator	_Ucopy( const_iterator _F, const_iterator _L, iterator _P )
	{
		for ( ; _F != _L; ++_P, ++_F )
			fn_00613e50( _P, *_F );
		return _P;
	}
	void	_Ufill( iterator _F, unsigned int _N, const fn_0060f640_str& _X )
	{
		for ( ; 0 < _N; --_N, ++_F )
			fn_00613e50( _F, _X );
	}
	static void	assign( iterator _P, const fn_0060f640_str& _X )
	{
		*(CryptoPP::Integer*)_P = *(const CryptoPP::Integer*)&_X;
	}
	static void	fill( iterator _F, iterator _L, const fn_0060f640_str& _X )
	{
		for ( ; _F != _L; ++_F )
			assign( _F, _X );
	}
	static iterator	copy_backward( iterator _F, iterator _L, iterator _P )
	{
		while ( _F != _L )
			assign( --_P, *--_L );
		return _P;
	}

	std::allocator<fn_0060f640_str>	allocator;
	iterator	_First, _Last, _End;
};

#endif // fn_006132c0_vector_h
