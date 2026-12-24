//	unsorted/tNotifyCtrlS.h
//
//	tNotifyCtrlS; its functions are in unsorted/tNotifyCtrlS.cpp, where the layout's
//	hypotheses are given.
//
#if !defined( tNotifyCtrlS_h )
#define tNotifyCtrlS_h

#include <vector>

#include "Common/Thread/Optex.h"
#include "Switch/Switch.h"

namespace nSwitch { class tDataHandler; }

class tNotifyCtrlS
{
public:
	tNotifyCtrlS();
	virtual ~tNotifyCtrlS();

protected:
	std::vector<nSwitch::tDataHandler*>	m04;
	nSwitch::tSwitch*	m14;
	tOptex				m18;
};

#endif
