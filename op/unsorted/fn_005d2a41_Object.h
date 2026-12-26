//	fn_005d2a41_Object.h
//
//	The object that keeps the addresses of the relays, shared by unsorted/fn_005D27BB.cpp and
//	unsorted/fn_005D3000.cpp.
//
#if !defined( fn_005d2a41_Object_h )
#define fn_005d2a41_Object_h

#include "Common/SmartPtr.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the class of the object fn_005d2a41 and fn_005d2a58 work on; nothing in the exe
// names it. Only the members these bytes need are declared. The eighteen members from +0x08 are
// zeroed one by one with an unwind state each, so each is taken for a smart pointer; they are
// assigned through 0x005513ca, tSmartPtr<nSwitch::tAddress>'s assignment from a pointer.
class fn_005d2a41_Object
{
public:
	fn_005d2a41_Object();
	~fn_005d2a41_Object();	// 0x005d28c1
	void fn_005d2a41();
	void fn_005d2a58();
	void fn_005d2b03();
	tSmartPtr<nSwitch::tAddress> fn_005d2bdc();
	tSmartPtr<nSwitch::tAddress> fn_005d2cad();
	tSmartPtr<nSwitch::tAddress> fn_005d30c2();
	tSmartPtr<nSwitch::tAddress> fn_005d3264();
	tSmartPtr<nSwitch::tAddress> fn_005d3335();
	tSmartPtr<nSwitch::tAddress> fn_005d3406();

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

#endif
