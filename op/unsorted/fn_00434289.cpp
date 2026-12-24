// unsorted/fn_00434289.cpp: functions of the 4 KB page at 0x00434289.
// Evidence:  page (functions with no unit or class evidence; original file unknown)

#include "unsorted/tNetControl.h"
#include <vector>

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offsets are field_8's and field_C's.
// FUNCTION: STARFLEETOP 0x004343a3
float tNetControl::fn_004343a3()
{
	if( !field_8 )
		return 0.0f;
	return field_C;
}

// FUNCTION: STARFLEETOP 0x0043452d
void tNetControl::fn_0043452d()
{
	field_8D05 = true;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x0043453c
void tNetControl::fn_0043453c()
{
	field_8D06 = true;
	field_8D04 = true;
}

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offsets are field_8D04's and field_8D08's.
// FUNCTION: STARFLEETOP 0x0043454b
void tNetControl::fn_0043454b( const tString &s )
{
	field_8D08 = s;
	field_8D04 = true;
}

// FUNCTION: STARFLEETOP 0x00434568
bool tNetControl::fn_00434568()
{
	return field_8D04;
}

// FUNCTION: STARFLEETOP 0x0043456f
bool tNetControl::fn_0043456f()
{
	return field_8D05;
}

// HYPOTHESIS: a tNetControl member; the symbol table gives no class, the offset is field_8D06's.
// FUNCTION: STARFLEETOP 0x00434576
bool tNetControl::fn_00434576()
{
	return field_8D06;
}

// FUNCTION: STARFLEETOP 0x0043457d
tString &tNetControl::fn_0043457d()
{
	return field_8D08;
}

extern bool g_008f5b91;

// FUNCTION: STARFLEETOP 0x00434584
bool fn_00434584()
{
	return g_008f5b91;
}

// HYPOTHESIS: the element class of this entry pointer vector is declared in unsorted/fn_0053434B.cpp.
class fn_00534461_entry;

// MATCH-ONLY: the library's single-element insert for the entry pointer vectors; the original is
// the template in the library header. It is written out here so that it has source lines in this
// unit: it passes a count of one to the out-of-line insert at 0x0043463f.
// FUNCTION: STARFLEETOP 0x00434616
template<>
std::vector< fn_00534461_entry* >::iterator std::vector< fn_00534461_entry* >::insert( iterator _P, fn_00534461_entry* const& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return begin() + _O;
}

// MATCH-ONLY: nothing in this unit calls the insert above, and it is only emitted with the class.
template class std::vector< fn_00534461_entry* >;
