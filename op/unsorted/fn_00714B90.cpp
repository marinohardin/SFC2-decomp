// Unit:      unsorted/fn_00714B90.cpp
// Functions: 0x00714b90 to 0x00714da0, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/SmartPtr.h"
#include "Switch/Switch.h"

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00714b90
void tSwitch::fn_00714b90( int32 type, void* message )
{
	switch( type )
	{
	case 0:
		fn_007141c0( message );
		break;
	case 1:
		fn_00714380( message );
		break;
	case 2:
		fn_00714570( message );
		break;
	case 3:
		fn_007147f0( message );
		break;
	case 4:
		fn_00714900( message );
		break;
	case 5:
		fn_00714ac0( message );
		break;
	}
}

}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00714c60 is not defined in a unit yet.
void fn_00714c60();

// FUNCTION: STARFLEETOP 0x00714c50
void fn_00714c50()
{
	atexit(fn_00714c60);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd80; its name is not known.
// FUNCTION: STARFLEETOP 0x00714c90
// FUNCTION: STARFLEETOP 0x00714c80
fn_0074d8ad_Object g_00c7fd80;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: a smart pointer to a class that derives from tRefCount at +0xb4; the class is not recovered.
class fn_00714cb0_pad
{
public:
	virtual void fn_slot0();
	char f_04[0xb0];
};

class fn_00714cb0_elem : public fn_00714cb0_pad, public tRefCount
{
};

// FUNCTION: STARFLEETOP 0x00714cb0
tSmartPtr<fn_00714cb0_elem>::tSmartPtr( const tSmartPtr& copy ) : tConstSmartPtr<fn_00714cb0_elem>( copy )
{
}

// FUNCTION: STARFLEETOP 0x00714cd0
fn_00714cb0_elem* tSmartPtr<fn_00714cb0_elem>::operator=( fn_00714cb0_elem* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
			return fObject;
		}
		fObject = 0;
	}
	return fObject;
}

// FUNCTION: STARFLEETOP 0x00714d70
void fn_00714d70()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00714d80
void fn_00714d80()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00714d90
void fn_00714d90()
{
	atexit(fn_004bd431);
}
