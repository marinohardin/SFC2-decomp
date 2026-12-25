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
	};
}

#endif	// nSwitch__tAsyncDataHandler__tImpl__tAsyncDataHandlerExcpetion_h
