//	nSwitch__tInvalidSwitchID.h
//
//	Name from the exe's RTTI (.?AVtInvalidSwitchID@nSwitch@@, base nException::tBaseException),
//	vftable 0x007bb8a0.
//
#if !defined( nSwitch__tInvalidSwitchID_h )
#define nSwitch__tInvalidSwitchID_h

#include "Common/Exceptions/BaseException.h"

namespace nSwitch { class tInvalidSwitchID : public nException::tBaseException
	{
	public:
		// 0x00726e40: stores the first argument at +0x14 and passes the others to the base with a
		// description of its own. The copy constructor (0x0071fd50) is the implicit one.
		tInvalidSwitchID( int32 switchID, const char* pFile, int32 lineNumber );

		virtual void ReportException( const char* caughtDescription = NULL ) throw();	// 0x00726e70
		virtual const char* GetDescription() throw();	// 0x00726fb0

	protected:
		int32 field_14;	// the switch ID ReportException prints
	};
}

typedef char nSwitch_tInvalidSwitchID_size_is_0x18[ sizeof( nSwitch::tInvalidSwitchID ) == 0x18 ? 1 : -1 ];

#endif
