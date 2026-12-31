// Unit:      unsorted/fn_00714B90.cpp
// Functions: 0x00714b90 to 0x00714da0, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/SmartPtr.h"
#include "Switch/Switch.h"

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include <ios>

extern "C" int atexit(void (*func)(void));

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00714b90
void nSwitch::tSwitch::fn_00714b90( int32 type, void* message )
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

// HYPOTHESIS: a holder like the one at 0x00607364, an ownership flag at +0x00 that deletes the object it
// points to; its virtual destructor is at vtable offset 0x28. The names are unknown.
class fn_00714c10_target
{
public:
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual void v10();
	virtual void v14();
	virtual void v18();
	virtual void v1c();
	virtual void v20();
	virtual void v24();
	virtual ~fn_00714c10_target();
};

class fn_00714c10_holder
{
public:
	void fn_00714c10();

	bool	m_00;
	fn_00714c10_target	*m_04;
};

// FUNCTION: STARFLEETOP 0x00714c10
void fn_00714c10_holder::fn_00714c10()
{
	if( m_00 )
		delete m_04;
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd81; its name is not known.
// FUNCTION: STARFLEETOP 0x00714c40
fn_0074d41f_Object g_00c7fd81;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00714c60 is not defined in a unit yet.
void fn_00714c60();

// FUNCTION: STARFLEETOP 0x00714c50
void fn_00714c50()
{
	atexit(fn_00714c60);
}

// HYPOTHESIS: the destructor of the global at 0x00c7fd81, a std::ios_base::Init by what it calls.
// FUNCTION: STARFLEETOP 0x00714c60
void fn_00714c60()
{
	((std::ios_base::Init*)&g_00c7fd81)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fd80; its name is not known.
// FUNCTION: STARFLEETOP 0x00714ca0
// FUNCTION: STARFLEETOP 0x00714c90
// FUNCTION: STARFLEETOP 0x00714c80
fn_0074d8ad_Object g_00c7fd80;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// The class is in unsorted/fn_00714cb0_elem.h; empty lines keep the line numbers.
#include "unsorted/fn_00714cb0_elem.h"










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

#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"

class fn_007134c0_Object;
fn_007134c0_Object* dc_GetSwitchThreadState();

namespace nSwitch
{

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// FUNCTION: STARFLEETOP 0x00714da0
tUniqueName::tUniqueName() :
	fAccess( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() )
{
}

}
