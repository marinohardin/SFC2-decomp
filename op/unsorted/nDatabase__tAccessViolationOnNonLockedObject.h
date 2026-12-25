//	nDatabase__tAccessViolationOnNonLockedObject.h: name from the RTTI; original file unknown.

#ifndef nDatabase__tAccessViolationOnNonLockedObject_h
#define nDatabase__tAccessViolationOnNonLockedObject_h 1

#include "Common/Exceptions/BaseException.h"

// Name and base from the exe's RTTI, vftable 0x007bb4dc: every virtual is the base's.
namespace nDatabase { class tAccessViolationOnNonLockedObject : public nException::tBaseException
	{
	public:
		tAccessViolationOnNonLockedObject( const char* pDescription, const char* pFile, int32 lineNumber );

	protected:
		const char* field_14;	// the constructor's first argument
	};
}

#endif	// nDatabase__tAccessViolationOnNonLockedObject_h
