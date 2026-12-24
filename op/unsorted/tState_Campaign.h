//	tState_Campaign.h: tState_Campaign, the campaign game state.
// Evidence:  class (RTTI .?AVtState_Campaign@@, parent tCampaignState, vtable 0x0079e800;
//            original file unknown)

#ifndef tState_Campaign_h
#define tState_Campaign_h 1

#include "unsorted/tCampaignState.h"

class tState_Campaign : public tCampaignState {
public:
	// The constructor (0x0045dde5) is not inline: the global's initializer calls it.
	tState_Campaign();
	// The original declares no destructor: its implicit one (0x0045dde0) jumps to tCampaignState's.
	// Slot 1 (0x0045d963): returns true in al, as tGameState's slot 1 does.
	virtual bool vfunction2();
	virtual void vfunction3();
	// 0x0045d9ee, slot 3.
	virtual bool vfunction4();
	// HYPOTHESIS: the argument is not read here.
	virtual void vfunction6(int arg);
	// The state's name (0x0045d95d); this state overrides slots 1, 2, 3, 5 and 12 of the base.
	virtual char *vfunction13();

	void fn_0045dc99(int id);
	bool fn_0045dd02();

	char m_1128[0x4];
	// HYPOTHESIS: the name compared against the top of the stack (the bottom entry).
	const char *m_112c;
	// HYPOTHESIS: set once the player's name has been sent.
	bool m_1130;
};

// HYPOTHESIS: 0x1134, the end of the last member the functions read; no allocation confirms it.
typedef char tState_Campaign_size_is_0x1134[sizeof(tState_Campaign) == 0x1134 ? 1 : -1];

#endif	// tState_Campaign_h
