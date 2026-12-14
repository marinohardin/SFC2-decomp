#include "unsorted/tMetaClientShipPanelCreator.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

// HYPOTHESIS: 0x00556ab0 is a destructor (it erases the object's nodes, frees them and zeroes the
// members) and 0x005f1f3c is the compiler-generated destructor of a class built on it. Neither
// class is named, so both are written as functions of the object pointer.
void __fastcall fn_00556ab0(void *object);

// FUNCTION: STARFLEETOP 0x005f1f3c
void __fastcall fn_005f1f3c(void *object)
{
	fn_00556ab0(object);
}

// The members at +0xe0, +0x168, +0x17c and +0x1a4 are not destroyed yet (see the class).
// FUNCTION: STARFLEETOP 0x005f1f20
// FUNCTION: STARFLEETOP 0x005f1f46
tMetaClientShipPanel::~tMetaClientShipPanel()
{
    tOptex::tGuard guard( &field_b8 );

    if( field_158 )
    {
        delete field_158;
        field_158 = 0;
    }

    if( field_15c )
    {
        delete field_15c;
        field_15c = 0;
    }
}
