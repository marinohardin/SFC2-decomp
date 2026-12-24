//	tTransporterPanel.h: tTransporterPanel, moved from tTransporterPanel.cpp for 0x0048f689.

#ifndef tTransporterPanel_h
#define tTransporterPanel_h 1

#include "unsorted/tArea6Panel.h"

class tTransporterSystem;
class tSFCRadio;
class tTransporterButton;
class tObject_0042496f;

// vtable 0x007a07c4: tArea6Panel's slots 4 to 6 overridden (slot 6 by a folded body).
class tTransporterPanel : public tArea6Panel
{
public:
	// HYPOTHESIS: the argument's type; the panel keeps it in the base's weapon pointer, as
	// tTractorPanel does with its system.
	tTransporterPanel( tTransporterSystem *system );	// 0x004931c2
	virtual ~tTransporterPanel();
	virtual void vfunction5( int *p );					// 0x004935d6
	virtual void vfunction6();							// 0x00493318
	virtual void vfunction7();							// 0x005d80e0 (folded)

	// HYPOTHESIS: not virtual: slot 5 is a separate function that only jumps here.
	void fn_0049333a();

	tSFCRadio *field_0c;	// the panel's buttons; slot 4 clears their selection
	tTransporterButton *field_10[8];
	tTransporterButton *field_30[4];
	// The entity whose transporters field_30 shows; 0x0049333a looks it up by the ID that the
	// player's ship returns from slot 11.
	tObject_0042496f *field_40;
};

#endif // tTransporterPanel_h
