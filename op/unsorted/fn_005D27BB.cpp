#include "Switch/Switch.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"

// MATCH-ONLY: the original's smart pointer default constructors are inline (SmartPtr.h only
// declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// HYPOTHESIS: the class of the object fn_005d2a41 and fn_005d2a58 work on; nothing in the exe
// names it. Only the members these bytes need are declared. The eighteen members from +0x08 are
// zeroed one by one with an unwind state each, so each is taken for a smart pointer; they are
// assigned through 0x005513ca, tSmartPtr<nSwitch::tAddress>'s assignment from a pointer.
class fn_005d2a41_Object
{
public:
	fn_005d2a41_Object();
	void fn_005d2a41();
	void fn_005d2a58();
	void fn_005d2b03();

	bool m_00;
	nSwitch::tSwitch* m_04;
	tSmartPtr<nSwitch::tAddress> m_08;
	tSmartPtr<nSwitch::tAddress> m_0c;
	tSmartPtr<nSwitch::tAddress> m_10;
	tSmartPtr<nSwitch::tAddress> m_14;
	tSmartPtr<nSwitch::tAddress> m_18;
	tSmartPtr<nSwitch::tAddress> m_1c;
	tSmartPtr<nSwitch::tAddress> m_20;
	tSmartPtr<nSwitch::tAddress> m_24;
	tSmartPtr<nSwitch::tAddress> m_28;
	tSmartPtr<nSwitch::tAddress> m_2c;
	tSmartPtr<nSwitch::tAddress> m_30;
	tSmartPtr<nSwitch::tAddress> m_34;
	tSmartPtr<nSwitch::tAddress> m_38;
	tSmartPtr<nSwitch::tAddress> m_3c;
	tSmartPtr<nSwitch::tAddress> m_40;
	tSmartPtr<nSwitch::tAddress> m_44;
	tSmartPtr<nSwitch::tAddress> m_48;
	tSmartPtr<nSwitch::tAddress> m_4c;
};

// FUNCTION: STARFLEETOP 0x005d285b
fn_005d2a41_Object::fn_005d2a41_Object() :
	m_00( false )
{
	fn_005d2a58();
}

// FUNCTION: STARFLEETOP 0x005d2a41
void fn_005d2a41_Object::fn_005d2a41()
{
	m_04 = nSwitch::tSwitch::fn_00713b20();
	fn_005d2a58();
	m_00 = true;
}

// FUNCTION: STARFLEETOP 0x005d2a58
void fn_005d2a41_Object::fn_005d2a58()
{
	m_08 = NULL;
	m_0c = NULL;
	m_10 = NULL;
	m_14 = NULL;
	m_18 = NULL;
	m_1c = NULL;
	m_20 = NULL;
	m_24 = NULL;
	m_28 = NULL;
	m_2c = NULL;
	m_30 = NULL;
	m_34 = NULL;
	m_38 = NULL;
	m_3c = NULL;
	m_40 = NULL;
	m_44 = NULL;
	m_48 = NULL;
	m_4c = NULL;
}

// FUNCTION: STARFLEETOP 0x005d2b03
void fn_005d2a41_Object::fn_005d2b03()
{
	m_00 = false;
	fn_005d2a58();
}
