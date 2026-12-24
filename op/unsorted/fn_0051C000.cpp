// Unit:      unsorted/fn_0051C000.cpp
// Functions: 0x0051c5d1 to 0x0051cfa8, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// HYPOTHESIS: the two callees of the vector's range assign, named for their addresses: a stdcall
// helper taking the old range, and a member that inserts a range before a position.
void __stdcall fn_0051cf20(void** first, void** last);

class fn_0051cb7d_owner
{
public:
	void fn_0051cc8b(void** where, void* const* first, void* const* last);
};

// HYPOTHESIS: the library vector's range assign, written as a specialization so that it calls
// the functions of the original.
// FUNCTION: STARFLEETOP 0x0051cb7d
template<> void std::vector<void*, std::allocator<void*> >::assign(const_iterator _F, const_iterator _L)
{
	fn_0051cf20(_First, _Last);
	((fn_0051cb7d_owner*)this)->fn_0051cc8b(_First, _F, _L);
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above, which nothing else in
// this unit calls.
void (std::vector<void*>::*g_fn_0051cb7d)(void* const*, void* const*) = &std::vector<void*>::assign;
