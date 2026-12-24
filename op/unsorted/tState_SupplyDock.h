//	tState_SupplyDock.h: tState_Namespace_SupplyDock::tState_SupplyDock, the supply dock's state.
// Evidence:  class (RTTI; the original file is unknown); two units define its members.

#ifndef tState_SupplyDock_h
#define tState_SupplyDock_h 1

#include <map>
#include <string>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tGameState.h"
#include "unsorted/fn_0048589c_Lock.h"
#include "unsorted/fn_004d2636_object.h"

struct c_0046aa10_message;
class tSupplyDockShipInfo;

// Defined in unsorted/fn_00485000.cpp.
template<> void tSingleAccessWrapper<std::map<std::string, double> >::Delete();
template<> void tSingleAccessWrapper<std::map<std::string, float> >::Delete();

// MATCH-ONLY: tSingleAccessWrapper with its inline destructor under a name of this unit's own.
// 0x00484d16 expands the destructor and stores the unwind state before each ~tOptex, which the
// out-of-line copies (0x0048586d, 0x004858c4 in unsorted/fn_00485000.cpp) do not; the SDK's
// template would make this unit emit second, differing copies of those two.
template<class tPtrType> class fn_00484d16_wrapper : public fn_0048589c_Lock
{
public:
	~fn_00484d16_wrapper()
	{
		((tSingleAccessWrapper<tPtrType> *)this)->Delete();
	}
};

namespace tState_Namespace_SupplyDock
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slots and members
// recovered here are declared.
class tState_SupplyDock : public tGameState
{
public:
	tState_SupplyDock();
	virtual ~tState_SupplyDock();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *param_1);

	// HYPOTHESIS: members, called with this in ecx; what they return is not known.
	void fn_00485137();
	void fn_00485285();
	void fn_004855da(long ship);
	void fn_0048565e();
	void fn_0048573d();

	// HYPOTHESIS: a flag the constructor clears.
	bool m_0c;
	char pad_0d[0x10 - 0x0d];
	// HYPOTHESIS: the owned ships' pages; m_7c counts them and m_b4 is the index of the shown one.
	tSupplyDockShipInfo **m_10;
	fn_004d2636_object m_14;
	long m_78;
	long m_7c;
	// tSingleAccessWrapper objects (see fn_00484d16_wrapper).
	fn_00484d16_wrapper<std::map<std::string, double> > m_80;
	fn_00484d16_wrapper<std::map<std::string, float> > m_98;
	char pad_b0[0xb4 - 0xb0];
	long m_b4;
	bool m_b8;
};

}

#endif // tState_SupplyDock_h
