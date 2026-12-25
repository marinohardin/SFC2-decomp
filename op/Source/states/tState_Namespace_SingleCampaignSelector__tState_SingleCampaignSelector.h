//	tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector.h: the game state
//	that lists the saved single-player campaigns.
// Evidence:  class (RTTI .?AVtState_SingleCampaignSelector@tState_Namespace_SingleCampaignSelector@@,
//            parent tGameState, vtable 0x0079f904); defined in SingleCampaignSelector.cpp

#ifndef tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector_h
#define tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector_h 1

#include <string>
#include "unsorted/tGameState.h"
#include "unsorted/tListBox_Select.h"
#include "unsorted/fn_004d290d_object.h"

namespace tState_Namespace_SingleCampaignSelector { class tState_SingleCampaignSelector : public tGameState
{
public:
	tState_SingleCampaignSelector();
	virtual ~tState_SingleCampaignSelector();
	virtual bool vfunction2();
	virtual bool vfunction4();
	void fn_0047eb28();
	virtual char *vfunction13();
	void fn_0047eaad();
	void fn_0047eb5d( tListBox_Select *listBox );
	void fn_0047ebca();
	void fn_0047f141();
	void fn_0047f41e();

	// HYPOTHESIS: the list boxes of the saved campaigns' names, empires and dates, the selected
	// entry, and the buttons; the flags, strings and the 600 at +0xa8 are known only from the
	// constructor's stores.
	bool m_0x0c;
	bool m_0x0d;
	bool m_0x0e;
	std::string m_0x10;
	std::string m_0x20;
	tListBox_Select *m_0x30;
	tListBox_Select *m_0x34;
	tListBox_Select *m_0x38;
	int m_0x3c;
	// HYPOTHESIS: the constructor calls 0x0045e574 on this member; its header does not declare
	// that constructor yet, so the call is missing from this build.
	fn_004d290d_object m_0x40;
	bool m_0xa4;
	bool m_0xa5;
	bool m_0xa6;
	bool m_0xa7;
	int m_0xa8;
	bool m_0xac;
	bool m_0xad;
	bool m_0xae;
};

}

// HYPOTHESIS: 0xb0, the end of the constructor's last store; no allocation confirms it.
typedef char tState_SingleCampaignSelector_size_is_0xb0[sizeof(tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector) == 0xb0 ? 1 : -1];

#endif	// tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector_h
