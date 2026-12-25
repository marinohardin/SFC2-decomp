//	fn_006791a0_vector.h: the vector whose _Destroy is STARFLEETOP 0x006791a0.

#ifndef fn_006791a0_vector_h
#define fn_006791a0_vector_h 1

#include "Tiger/tstring.h"
#include <utility>

// HYPOTHESIS: the library vector's _Destroy(first, last) for the 0x30-byte entries (a tString
// first); a member function, since the original returns with ret 8 and the owner is not known.
struct fn_006791a0_vector
{
	struct entry
	{
		std::pair< const tString, int >	m_pair;
		char	m_pad[4];
	};

	void fn_006791a0( entry* first, entry* last );
};

#endif	// fn_006791a0_vector_h
