//	tState_CampaignSelector.h: tState_Namespace_CampaignSelector::tState_CampaignSelector.
// Evidence:  class (RTTI; original file unknown)

#ifndef tState_CampaignSelector_h
#define tState_CampaignSelector_h 1

#include <string>
#include "unsorted/tGameState.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/fn_00460b73_class.h"

class c_00468677_source;
class fn_0046018d_member_class;

// The 0x60-byte object the state allocates when it starts; 0x005daf4f constructs it. RTTI names its
// class (the vftable at 0x007b4c18); the older name stays for the units that use it.
class tServerListAquisition;
typedef tServerListAquisition fn_005daf4f_object;

namespace tState_Namespace_CampaignSelector
{

// HYPOTHESIS: derived from tGameState like the other states; the constructor is at 0x0045e40a
// and the destructor at 0x0045e681. The members are placed by the constructor's stores and
// named by offset.
class tState_CampaignSelector : public tGameState
{
public:
	tState_CampaignSelector();
	virtual ~tState_CampaignSelector();
	// The vtable at 0x0079e8cc overrides slots 1, 2, 3, 12 and 14 of tGameState's (named as the
	// vtable export names them: slot N is vfunctionN+1); the rest are inherited.
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *param_1);
	// 0x0045e70f calls these on itself without arguments (it loads ecx for each).
	void fn_0045f264();
	void fn_0045f500();
	void fn_0045f571();
	// HYPOTHESIS: a member of this class: it uses the members at +0x2c and +0xa4 and calls
	// 0x0046018d on itself.
	bool fn_0045f400();
	// HYPOTHESIS: members of this class: they use the members at +0x18, +0x2c, +0xa4 and +0xec and
	// call 0x0046018d, 0x004601db, 0x004602b2 and 0x00460539 on themselves.
	void fn_0045fd54();
	void fn_0045fecc( int code );

	bool m_0c;
	bool m_0d;
	// HYPOTHESIS: the controls 0x10005 and 0x10006.
	c_00468677_source *m_10;
	c_00468677_source *m_14;
	int m_18;
	std::string m_1c;
	fn_004d2636_object m_2c;
	bool m_90;
	std::string m_94;
	int m_a4;
	bool m_a8;
	std::string m_ac;
	std::string m_bc;
	double m_d0;
	double m_d8;
	int m_e0;
	bool m_e4;
	fn_005daf4f_object *m_e8;
	fn_00460b73_class m_ec;
	int m_fc;
	fn_0046018d_member_class *m_100;
};

}

#endif	// tState_CampaignSelector_h
