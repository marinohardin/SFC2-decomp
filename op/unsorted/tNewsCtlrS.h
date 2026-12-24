//	unsorted/tNewsCtlrS.h
//
//	tNewsCtlrS; its functions are in unsorted/tNewsCtlrS.cpp.
//
#if !defined( tNewsCtlrS_h )
#define tNewsCtlrS_h

#include "Common/Object.h"
#include "Common/Thread/Optex.h"

class tNewsCtlrS : public tObject
{
public:
	tNewsCtlrS();
	virtual ~tNewsCtlrS();

private:
	tOptex fOptex;	// HYPOTHESIS: member name
};

#endif
