//	nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion.h: name and base from the exe's RTTI, vftable 0x007bb710.

#ifndef nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion_h
#define nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion_h 1

#include "Common/Exceptions/BaseException.h"
#include "Switch/AsyncDataHandlerImpl.h"

// The virtuals are the base's; no destructor is declared.
namespace nSwitch { class tAsyncDataHandler::tImpl::tAsyncDataHandlerExcpetion : public nException::tBaseException
	{
	public:
		// 0x00719790: gives the base the class's name as the description.
		tAsyncDataHandlerExcpetion( const char* pFile, int32 lineNumber );
#ifdef EXCEPTION_EXPANDED_BASE_COPY
		// MATCH-ONLY: the compiler's implicit copy constructor (0x0071af70) written out, for the unit
		// that claims it: the implicit one emits a copy of the base's (0x004283d4).
		tAsyncDataHandlerExcpetion( const tAsyncDataHandlerExcpetion& other );
#endif
	};
}

#endif	// nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion_h
