//	fn_0043051b_owner.h: the class 0x0043051b is claimed on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0043051b_owner_h
#define fn_0043051b_owner_h 1

#include <vector>
#include "unsorted/t3DVisual_Model.h"

// Defined in unsorted/fn_00430000.cpp (0x0043052c).
template<> void std::vector< tEntry_0042f918 >::insert( iterator _P, size_type _M, const tEntry_0042f918& _X );

// HYPOTHESIS: the owner is the vector of the model's entries itself, and 0x0043051b its push_back.
class fn_0043051b_owner
{
public:
	int fn_0043051b(int a1);
	// MATCH-ONLY: forwards to the library's insert, which returns nothing; 0x0043051b is claimed as
	// returning an int, so the call goes through a member pointer that says so.
	int fn_0043052c(const int& a, int b, int c)
	{
		typedef void (std::vector< tEntry_0042f918 >::*tInsert)(tEntry_0042f918 *, unsigned int, const tEntry_0042f918&);
		typedef int (fn_0043051b_owner::*tForward)(int, int, int);
		return (this->*(tForward)(tInsert)&std::vector< tEntry_0042f918 >::insert)(a, b, c);
	}

	char	pad00[0x8];
	int	m_8;
};

#endif	// fn_0043051b_owner_h
