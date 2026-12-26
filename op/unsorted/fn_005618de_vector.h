//	fn_005618de_vector.h: the vector 0x005618de inserts one element into, shared by the units
//	that call it.

#if !defined( fn_005618de_vector_h )
#define fn_005618de_vector_h

#include <vector>
#include "Common/Database/DatabaseID.h"

template<> void std::vector< nDatabase::tID >::insert( iterator _P, size_type _M, const nDatabase::tID& _X );	// 0x0042b50c

// HYPOTHESIS: the library's single-element vector insert for a 16-byte element, a database ID by
// the counted insert it calls (0x0042b50c).
struct fn_005618de_elem
{
	char	f_00[0x10];
};

class fn_005618de_vector
{
public:
	fn_005618de_elem *fn_005618de( fn_005618de_elem *aWhere, const fn_005618de_elem &aValue );
	// MATCH-ONLY: calls the counted insert under the name it is claimed with.
	void fn_0042b50c( fn_005618de_elem *aWhere, unsigned int aCount, const fn_005618de_elem &aValue )
	{
		( (std::vector< nDatabase::tID >*)this )->insert( (nDatabase::tID*)aWhere, aCount, (const nDatabase::tID&)aValue );
	}
	fn_005618de_elem *begin() { return f_04; }
	// The library vector's end and push_back, which 0x00589d9c expands in place.
	fn_005618de_elem *end() { return f_08; }
	void push_back( const fn_005618de_elem &aValue ) { fn_005618de( end(), aValue ); }

	char				f_00[4];
	fn_005618de_elem	*f_04;
	fn_005618de_elem	*f_08;
};

#endif
