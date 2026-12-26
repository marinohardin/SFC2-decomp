//	tInfoCtlrS.h: the info server's controller, which reports the server to the master server.
// Evidence:  class (RTTI)

#if !defined( tInfoCtlrS_h )
#define tInfoCtlrS_h

#include <string>

#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"
#include "unsorted/tCampaignInfo.h"

struct fn_006ccb20_record;

// Name from the exe's RTTI.
// HYPOTHESIS: the member names are not recovered. The first timer and its callback are owned;
// 0x005d198b starts each timer with the callback after it. No base class destructor is called.
class tInfoCtlrS
{
public:
	tInfoCtlrS();
	virtual ~tInfoCtlrS();

	void fn_005d198b();
	void fn_005d1a5e();
	// HYPOTHESIS: the third timer's callback; only its address is used, by the constructor.
	void fn_005d1c91( int32u context );
	void fn_005d1ca5( char* buffer, int length );
	void fn_005d1ea0( char* buffer, int length );
	void fn_005d212f( char* buffer, int length );
	void fn_005d2224( char* buffer, int length );

protected:
	std::string			m04;	// GameSpy/ServerInfo/GameName
	std::string			m14;	// GameSpy/ServerInfo/GameVersion
	long				m24;	// ServerSetup/CentralSwitchSetup/CentralSwitchPort
	long				m28;	// GameSpy/Connection/LocationID
	fn_006ccb20_record*	m2c;
	tCampaignInfo		m30;
	tOptex				m198;
	tTimer*				m1ac;
	tTimer::iTimerCallback*	m1b0;
	tTimer*				m1b4;
	tTimer::iTimerCallback*	m1b8;
	tTimer*				m1bc;
	tTimer::iTimerCallback*	m1c0;
};

#endif
