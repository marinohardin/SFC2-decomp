//	nDatabase__tAccessViolationOnNonLockedObject.h: name from the RTTI; original file unknown.

#ifndef nDatabase__tAccessViolationOnNonLockedObject_h
#define nDatabase__tAccessViolationOnNonLockedObject_h 1

#include "Common/Exceptions/BaseException.h"

// Name and base from the exe's RTTI, vftable 0x007bb4dc: every virtual is the base's.
namespace nDatabase { class tAccessViolationOnNonLockedObject : public nException::tBaseException
	{
	public:
		tAccessViolationOnNonLockedObject( const char* pDescription, const char* pFile, int32 lineNumber );
#ifdef ACCESSVIOLATION_OUT_OF_LINE_COPY
		// MATCH-ONLY: the compiler's implicit copy constructor (0x00705cd0), declared for the unit that names
		// it only in the table of what it throws.
		tAccessViolationOnNonLockedObject( const tAccessViolationOnNonLockedObject& other );
#endif

	protected:
		const char* field_14;	// the constructor's first argument
	};
}

#endif	// nDatabase__tAccessViolationOnNonLockedObject_h
