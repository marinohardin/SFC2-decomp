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

#include "unsorted/fn_005ccd8e_elem.h"

namespace nSwitch { class tDataHandler; }
class tNotify;

class tNotifyCtrlS
{
public:
	tNotifyCtrlS();
	virtual ~tNotifyCtrlS();

	// HYPOTHESIS: a member by its use of this; 0x005cb8d2 passes the event's three fields. The
	// parameter types are those tNotifyEvent streams.
	void fn_005ccaf2( int32 category, int8u notifyEvent, int32 extraID );
	// HYPOTHESIS: the parameter's type; 0x005cb723 hands it the notification of the request and
	// tests the byte it returns.
	bool fn_005cc942( const tNotify& notify );

protected:
	std::vector<nSwitch::tDataHandler*>	m04;
	nSwitch::tSwitch*	m14;
	tOptex				m18;
};

#endif
