// Unit:      unsorted/fn_00713DA0.cpp
// Functions: 0x00713da0 to 0x00713fd0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define SWITCH_UNNAMED_MEMBERS 1
#define INTERLOCKED_OUT_OF_LINE_CONVERSION	// MATCH-ONLY: 0x00713ed0 calls the <bool> conversion (0x005d8f12)
#include "Common/AutoPtr.h"	// before any header that brings in the compiler's own <memory>
#include "Switch/ObjectDirectory.h"
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_00713f90_owner.h"

// HYPOTHESIS: the class of the object at +0xdc of the switch is not known; its virtual functions
// at slots 3 and 4 are called.
class fn_00713da0_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
};

// The owner of the one switch, at 0x00c7fd88; the name is in an assertion's text.
// HYPOTHESIS: its scope is not known.
extern std::auto_ptr<nSwitch::tSwitch> fSwitch;

// HYPOTHESIS: the object at +0xb4 of the switch, seen through its slot 21 only; the slot takes a
// name and a word and builds the address it returns (tObjectDirectory::fn_slot21 has this shape).
class fn_00713fd0_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual tSmartPtr<nSwitch::tAddress> vfunction21( const nSwitch::tUniqueName& name, int32u arg );
};

// FUNCTION: STARFLEETOP 0x00713da0
void nSwitch::tSwitch::fn_00713da0()
{
	fn_00713b20()->f_b8.Get()->fn_0071f1d0();
	if( fn_00713b20()->f_dc.Get() )
		( (fn_00713da0_object*)fn_00713b20()->f_dc.Get() )->vfunction3();
}

// HYPOTHESIS: the form of the test on f_dc is not recovered: the original loads the pointer into
// ecx for it, this into eax; every other instruction agrees.
// FUNCTION: STARFLEETOP 0x00713de0
bool nSwitch::tSwitch::fn_00713de0()
{
	if( fn_00713b20() == NULL )
		return true;

	if( fn_00713b20()->f_b8.Get()->fn_0071f3b0() )
	{
		if( fn_00713b20()->f_dc.Get() == NULL || ( (fn_00713da0_object*)fn_00713b20()->f_dc.Get() )->vfunction4() )
		{
			delete fSwitch.release();
			fSwitch = std::auto_ptr<tSwitch>( NULL );
			return true;
		}
	}

	return false;
}

// FUNCTION: STARFLEETOP 0x00713ed0
bool nSwitch::tSwitch::fn_00713ed0()
{
	if( f_bc && f_b8.Get()->fn_0071f160() )
		return true;
	return false;
}

// The SDK defines this constructor inline; SmartPtr.h only declares it.
template <class tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// FUNCTION: STARFLEETOP 0x00713f00
tSmartPtr<nSwitch::tAddress> nSwitch::tSwitch::fn_00713f00( tDataHandler* handler )
{
	tSmartPtr<tAddress> address = ( (tObjectDirectory*)f_b4.Get() )->fn_slot14( handler );
	return address;
}

// FUNCTION: STARFLEETOP 0x00713f90
void fn_00713f90_owner::fn_00713f90( int arg0, int arg1 )
{
	m_b4->vfunction16( arg0, arg1 );
}

// MATCH-ONLY: the cast; the slot is declared with a pointer to a number.
// FUNCTION: STARFLEETOP 0x00713fb0
void nSwitch::tSwitch::fn_00713fb0( tDataHandler* handler )
{
	( (tObjectDirectory*)f_b4.Get() )->fn_slot23( (int32u*)handler );
}

// FUNCTION: STARFLEETOP 0x00713fd0
tSmartPtr<nSwitch::tAddress> nSwitch::tSwitch::fn_00713fd0( const tUniqueName& name )
{
	return ( (fn_00713fd0_object*)f_b4.Get() )->vfunction21( name, 0 );
}
