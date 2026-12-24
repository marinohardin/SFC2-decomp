//	tCommunicationsPanel.h
//
//	tCommunicationsPanel, a tArea3Panel: the communications page of the lower panel.
//
#if !defined( tCommunicationsPanel_h )
#define tCommunicationsPanel_h

#include "unsorted/tArea3Panel.h"

// 0x18 bytes (0x004b5776 allocates that much). HYPOTHESIS: only the overrides matched code
// uses are declared.
class tCommunicationsPanel : public tArea3Panel
{
public:
	tCommunicationsPanel();	// 0x0048ab3a
	virtual ~tCommunicationsPanel();
	virtual void vfunction2();
	virtual void vfunction3(int *param_1);	// 0x0048acc0
	virtual void vfunction4();	// 0x0048adfe

	int field_8;	// HYPOTHESIS: the type; the constructor clears it
	double field_10;
};

typedef char tCommunicationsPanel_size_is_0x18[ sizeof( tCommunicationsPanel ) == 0x18 ? 1 : -1 ];

#endif
