//	tHelmPanel.h: tHelmPanel, the helm officer's panel of area 3.
// Evidence:  RTTI (original file unknown). Moved from tHelmPanel.cpp for its other users.

#ifndef tHelmPanel_h
#define tHelmPanel_h 1

#include "Tiger/tstring.h"
#include "unsorted/tArea3Panel.h"

// HYPOTHESIS: layout recovered from tHelmPanel.cpp's functions; unknown members are padding.
class tHelmPanel : public tArea3Panel
{
public:
	tHelmPanel();
	virtual ~tHelmPanel();
	virtual void vfunction4();

	int m_n08;	// HYPOTHESIS: the panel's kind; the constructor sets 1
	char m_pad0c[4];
	tString m_str10;	// HYPOTHESIS: the text shown as "A3_HetPercent"
	double m_d38;	// HYPOTHESIS: the time of the next update
};

#endif	// tHelmPanel_h
