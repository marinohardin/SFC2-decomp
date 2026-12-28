//	tShuttlePanel.h: tShuttlePanel, moved from tShuttlePanel.cpp for 0x0048f689.

#ifndef tShuttlePanel_h
#define tShuttlePanel_h 1

#include "unsorted/tArea6Panel.h"

class tShuttleBaySystem;
class tSFCRadio;
class tFlashShuttle;

class tShuttlePanel : public tArea6Panel
{
public:
	// HYPOTHESIS: the argument's type; the panel keeps it in the base's weapon pointer.
	tShuttlePanel( tShuttleBaySystem *system );			// 0x004926b9
	virtual ~tShuttlePanel();						// slot 0, 0x00492d04
	virtual void vfunction5( int *p );					// slot 4, 0x00492e55
	virtual void vfunction6();							// slot 5, 0x00492d61
	// HYPOTHESIS: refreshes the panel before slot 5 moves the highlight.
	void fn_00492858();

	bool field_0c;					// HYPOTHESIS: the type; the constructor sets the byte to 1
	tSFCRadio *field_10;			// the group "ShuttleCommands"
	tSFCRadio *field_14;			// the group "mShuttleSlots"
	tFlashShuttle *field_18[8];		// the buttons of field_14 that g_0084d1fc names
	tFlashShuttle *field_38[8];		// the shuttle buttons
	int field_58[8];				// HYPOTHESIS: the kind of each entry of field_18, -1 for none
	int field_78[8];				// HYPOTHESIS: the bay slot of each entry of field_18
	int field_98[8];				// HYPOTHESIS: the kind of each entry; 5 and up is another group
	int field_b8[8];				// HYPOTHESIS: the bay slot of each entry
	int field_d8;					// HYPOTHESIS: how many entries of field_b8 the last refresh found in use
};

#endif // tShuttlePanel_h
