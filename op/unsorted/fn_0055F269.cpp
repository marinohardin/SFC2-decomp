// Unit:      unsorted/fn_0055F269.cpp
// Functions: 0x0055f269 to 0x0055f26d, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0055f26d_owner.h"
#include "unsorted/tMetaClientMapPanel.h"









// FUNCTION: STARFLEETOP 0x0055f269
int tMetaClientMapQueue::fn_0055f269()
{
	// HYPOTHESIS: the word at +0xc; the classes that share this getter are not all declared.
	return *(int*)( (char*)this + 0xc );
}

// FUNCTION: STARFLEETOP 0x0055f26d
char fn_0055f26d_owner::fn_0055f26d()
{
	return m_10;
}
