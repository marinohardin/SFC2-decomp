#include "Switch/Switch.h"
#include "Common/SmartPtr.h"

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
// zeroed one by one with an unwind state each, so each is taken for a smart pointer; what they
// point to is not known (tRefCount stands for it).
class fn_005d2a41_Object
{
public:
	fn_005d2a41_Object();
	void fn_005d2a41();
	void fn_005d2a58();
	void fn_005d2b03();

	bool m_00;
	nSwitch::tSwitch* m_04;
	tSmartPtr<tRefCount> m_08;
	tSmartPtr<tRefCount> m_0c;
	tSmartPtr<tRefCount> m_10;
	tSmartPtr<tRefCount> m_14;
	tSmartPtr<tRefCount> m_18;
	tSmartPtr<tRefCount> m_1c;
	tSmartPtr<tRefCount> m_20;
	tSmartPtr<tRefCount> m_24;
	tSmartPtr<tRefCount> m_28;
	tSmartPtr<tRefCount> m_2c;
	tSmartPtr<tRefCount> m_30;
	tSmartPtr<tRefCount> m_34;
	tSmartPtr<tRefCount> m_38;
	tSmartPtr<tRefCount> m_3c;
	tSmartPtr<tRefCount> m_40;
	tSmartPtr<tRefCount> m_44;
	tSmartPtr<tRefCount> m_48;
	tSmartPtr<tRefCount> m_4c;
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

// FUNCTION: STARFLEETOP 0x005d2b03
void fn_005d2a41_Object::fn_005d2b03()
{
	m_00 = false;
	fn_005d2a58();
}
