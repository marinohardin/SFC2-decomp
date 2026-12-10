//	tHelmPanel.cpp: tHelmPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "Tiger/tstring.h"
#include "unsorted/tArea3Panel.h"

// HYPOTHESIS: layout recovered from the destructor (0x0048c7a8) only; unknown members are
// padding.
class tHelmPanel : public tArea3Panel
{
public:
	virtual ~tHelmPanel();

	char m_pad08[8];
	tString m_str10;	// HYPOTHESIS: name; the destructor destroys a tString here
};

// FUNCTION: STARFLEETOP 0x0048c78c
// FUNCTION: STARFLEETOP 0x0048c7a8
tHelmPanel::~tHelmPanel()
{
}
