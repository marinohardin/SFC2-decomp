//	unsorted/fn_005c5e5a_owner.h
//
//	The function of this class is in unsorted/fn_005C5E5A.cpp.

#if !defined( fn_005c5e5a_owner_h )
#define fn_005c5e5a_owner_h

#include "Switch/AsyncProcedure.h"
#include "Common/Thread/Optex.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_005c799e_Object.h"

// HYPOTHESIS: the object at +0xd4 of the clock relay; only the slots called are known.
class fn_005c6b26_clock
{
public:
	virtual void vfunction1();
	virtual void vfunction2( int param_1, int param_2, void* param_3, int param_4 );
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
};

// HYPOTHESIS: the object the procedure works for. Its members lie where tClockRelayS has them
// (unsorted/tClockRelayS.cpp), so it is probably that class; 0x005c6b26, 0x005c6b96 and
// 0x005c6ea1 are taken to be its too.
class fn_005c5e5a_target
{
public:
	void fn_005c6b26();
	void fn_005c6b96();
	void fn_005c6ea1();
	void fn_005c6f12();

	char					pad00[0xb8];
	tOptex					m_b8;
	nSwitch::tSwitch*		m_cc;
	char					padd0[4];
	fn_005c6b26_clock*		m_d4;
	void*					m_d8;
	fn_005c799e_Object		m_dc;
	char					pad100[0x5c];
	int						m_15c;
	bool					m_160;
	bool					m_161;
	nSwitch::tAddress		m_164;
	int						m_1ac;
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005c5e5a_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005c5e5a( int param_1 );

	fn_005c5e5a_target	*m_44;
};

#endif
