//	fn_00553f02_vector.h
//
//	Its copy constructor (0x00553f02) is in fn_00553E9C.cpp; tAddItem's copy constructor calls it.
//
#if !defined( fn_00553f02_vector_h )
#define fn_00553f02_vector_h

#pragma once

class tClientCharacter;

// HYPOTHESIS: the copy constructor of a std::vector<tClientCharacter>; the class is written out
// with the library vector's layout.
class fn_00553f02_vector
{
public:
	fn_00553f02_vector( const fn_00553f02_vector& other );

	// Defined in fn_00553E9C.cpp, which has the element class.
	unsigned int size() const;

	char				allocator;
	tClientCharacter*	first;
	tClientCharacter*	last;
	tClientCharacter*	limit;
};

#endif
