//	nSwitch__tAsyncProcedure__tAsyncProcedureException.h: name and base from the exe's RTTI, vftable 0x007bb6d0.

#ifndef nSwitch__tAsyncProcedure__tAsyncProcedureException_h
#define nSwitch__tAsyncProcedure__tAsyncProcedureException_h 1

#include "Common/Exceptions/BaseException.h"
#include "Switch/AsyncProcedure.h"

// The virtuals are the base's; no destructor is declared.
namespace nSwitch { class tAsyncProcedure::tAsyncProcedureException : public nException::tBaseException
	{
	public:
		// 0x00718690: gives the base the class's name as the description.
		tAsyncProcedureException( const char* pFile, int32 lineNumber );
	};
}

#endif	// nSwitch__tAsyncProcedure__tAsyncProcedureException_h
