// Unit:      unsorted/fn_00604000.cpp
// Functions: 0x00604329 to 0x00604423, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006043ff
void fn_006043ff()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0060440b
void fn_0060440b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00604417
void fn_00604417()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the element type is not known; a stand-in of 0xfc bytes with a virtual destructor.
class fn_00604423_elem
{
public:
	virtual ~fn_00604423_elem();
	bool operator<( const fn_00604423_elem & other ) const;
	bool operator==( const fn_00604423_elem & other ) const;

	char	pad04[0xfc - 0x4];
};

// The library's vector destructor for those elements.
// FUNCTION: STARFLEETOP 0x00604423
template<> std::vector<fn_00604423_elem>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

template class std::vector<fn_00604423_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line
