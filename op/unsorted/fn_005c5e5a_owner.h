//	unsorted/fn_005c5e5a_owner.h
//
//	The function of this class is in unsorted/fn_005C5E5A.cpp.

#if !defined( fn_005c5e5a_owner_h )
#define fn_005c5e5a_owner_h

#include <vector>

#include "Switch/AsyncProcedure.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/tCurrentTime.h"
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
	void fn_005c6bde();
	bool fn_005c6d63( const nSwitch::tUniqueName& name, int32u turns );
	// HYPOTHESIS: sets the clock position at +0x100; 0x005c5aec passes the campaign info's.
	void fn_005c6e71( const tCurrentTime& time );
	void fn_005c6ea1();
	void fn_005c6f12();
	// HYPOTHESIS: the argument is not read; its type is not known.
	void fn_005c6f5c( int param_1 );
	void fn_005c6ffb( bool param_1 );
	// HYPOTHESIS: 0x005c70f2 hands its two arguments on to 0x005c7088; their types are not known.
	void fn_005c7088( int param_1, int param_2 );
	void fn_005c70f2( int param_1, int param_2 );

	char					pad00[0xac];
	// HYPOTHESIS: the address the turn request is answered to.
	tSmartPtr<nSwitch::tAddress>	m_ac;
	char					padb0[8];
	tOptex					m_b8;
	nSwitch::tSwitch*		m_cc;
	tSmartPtr<nSwitch::tAddress>	m_d0;
	fn_005c6b26_clock*		m_d4;
	void*					m_d8;
	fn_005c799e_Object		m_dc;
	tCurrentTime			m_100;
	// HYPOTHESIS: a guarded map from a relay's name to its entry (unsorted/fn_005c764f_Tree.h),
	// declared as the instance the folded Lock (0x0042c709) is claimed with.
	tSingleAccessWrapper< std::vector< int > >	m_130;
	char					pad148[0x14];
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
