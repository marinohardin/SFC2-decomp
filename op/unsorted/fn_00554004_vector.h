//	fn_00554004_vector.h: the vector of characters whose unit is unsorted/fn_00554000.cpp.

#ifndef fn_00554004_vector_h
#define fn_00554004_vector_h 1

#include "unsorted/tClientCharacter.h"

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

#endif // fn_00554004_vector_h
