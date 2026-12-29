//	fn_0058195b_vector.h
//
//	The assign copy claimed in unsorted/tTaskDetermineMissionList_005816BC.cpp (0x0058195b), for the units that call it.
//	That unit defines it from the library's template and does not include this.
//
#if !defined( fn_0058195b_vector_h )
#define fn_0058195b_vector_h

#include <vector>

// MATCH-ONLY: the instance is declared here with that one member and no body. With the library's
// template VC6 emits this unit's own copies of assign, insert and erase, even where a member
// specialization or an extern template is declared.
class fn_0058195b_elem;
template<> class std::vector< fn_0058195b_elem*, std::allocator< fn_0058195b_elem* > >
{
public:
	void assign( size_t _N, fn_0058195b_elem* const& _X );
};
typedef std::vector< fn_0058195b_elem* > fn_0058195b_vector;

#endif
