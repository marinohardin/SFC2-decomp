// Unit:      unsorted/fn_0074E544.cpp
// Functions: 0x0074e544 to 0x0074eff0, 27 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

// HYPOTHESIS: the shared cleanup registered at exit, as at 0x005fbc4c.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0074e544
void fn_0074e544()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0074e550
void fn_0074e550()
{
	atexit(fn_004bd431);
}

#include <new>

// HYPOTHESIS: the guarded object at 0x00c80740 uses the bad_alloc constructor
// at 0x0074e5a7. The throw copies it through 0x0074e604.
// FUNCTION: STARFLEETOP 0x0074e55c
void fn_0074e55c()
{
	static const std::bad_alloc g_00c80740("bad allocation");
	throw g_00c80740;
}

#include <locale>
#include <wchar.h>

int fn_0074d2ae(unsigned short value);

// HYPOTHESIS: deletes the one pointer an object holds at offset zero; the class is not
// known and only unwind entries reach it.
class fn_0074eb78_Holder
{
public:
	void* m0;
	void fn_0074eb78();
};

// FUNCTION: STARFLEETOP 0x0074eb78
void fn_0074eb78_Holder::fn_0074eb78()
{
	operator delete(m0);
}

// FUNCTION: STARFLEETOP 0x0074ee9f
template<> unsigned short std::ctype<unsigned short>::do_widen(char value) const
{
	return btowc(value);
}

// FUNCTION: STARFLEETOP 0x0074eedb
template<> char std::ctype<unsigned short>::do_narrow(unsigned short value, char) const
{
	return (char)fn_0074d2ae(value);
}

// MATCH-ONLY: the table of virtual members emits the two specializations above.
template class std::ctype<unsigned short>;
