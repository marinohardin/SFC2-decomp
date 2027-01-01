// Unit:      unsorted/fn_00675000.cpp
// Functions: 0x00675000 to 0x00675050, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>

class tCoopThread;

// The library's _Ufill (<vector>).
// FUNCTION: STARFLEETOP 0x00675000
template<> void std::vector<tCoopThread*>::_Ufill( tCoopThread** _F, unsigned int _N, tCoopThread* const& _X )
{
	for ( ; 0 < _N; --_N, ++_F )
		allocator.construct( _F, _X );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
#pragma inline_depth( 0 )
struct fn_emit_00675000 : public std::vector<tCoopThread*>
{
	void	ufill( tCoopThread** first, unsigned int count, tCoopThread* const& value ) { _Ufill( first, count, value ); }
};
void fn_emit_00675000_call( fn_emit_00675000* vector, tCoopThread** first, tCoopThread* const& value )
{
	vector->ufill( first, 1, value );
}
#pragma inline_depth()

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00675050
void fn_00675050()
{
	atexit(fn_004bd431);
}
