// Unit:      unsorted/tSetupScript.cpp

#include "unsorted/tSetupScript.h"

// The definition is in unsorted/fn_00430981.cpp.
void* __fastcall fn_004309ad( void* object );

// HYPOTHESIS: fn_004309ad is probably the constructor of m_2a54's class: the original stores the
// vtable pointer after this call, where this form stores it before.
// FUNCTION: STARFLEETOP 0x00534eb9
tSetupScript::tSetupScript()
{
	fn_004309ad( m_2a54 );
}

// FUNCTION: STARFLEETOP 0x00534f05
// FUNCTION: STARFLEETOP 0x00534f21
tSetupScript::~tSetupScript()
{
}
