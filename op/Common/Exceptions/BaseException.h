//	BaseException.h
//
//	The base of every exception the Common library throws.
//	Declarations follow the SDK's header.
//
#if !defined( BaseException_h )
#define BaseException_h

#pragma once

#include "Common/BaseTypes.h"

#include <exception>

namespace nException
{

class tBaseException : public std::exception
{
public:
	tBaseException() throw();
	tBaseException( const char* pDescription, const char* pFile = NULL, int32 lineNumber = -1 ) throw();
#ifdef EXCEPTION_OUT_OF_LINE_BASE_COPY
	// MATCH-ONLY: the compiler's implicit copy constructor, declared for the units that name it only
	// in the tables of what they throw; the one copy the game kept is 0x004283d4
	// (unsorted/nException__tBaseException.cpp).
	tBaseException( const tBaseException& other );
#endif
#ifdef EXCEPTION_EXPANDED_BASE_COPY
	// MATCH-ONLY: the body of 0x004283d4 as an overload, for a unit whose copy constructor of a derived
	// exception expands it.
	enum eExpanded { kExpanded };
	tBaseException( const tBaseException& other, eExpanded )
		: std::exception( other ), fpFileName( other.fpFileName ), fLineNumber( other.fLineNumber )
	{
	}
#endif
	virtual ~tBaseException() throw();
#ifdef EXCEPTION_BASE_DELETING_DESTRUCTOR
	// MATCH-ONLY: the compiler-generated deleting destructor, spelled out by the one unit that claims
	// it (0x004283fb, unsorted/nException__tBaseException.cpp).
	tBaseException* scalar_deleting_destructor( unsigned char flags );
#endif

	virtual void ReportHeader( const char* caughtDescription = NULL ) throw();
	virtual void ReportFooter() throw();
	virtual void ReportException( const char* caughtDescription = NULL ) throw();

	virtual const char* GetDescription() throw();
	virtual const char* GetFile() throw();
	virtual int32 GetLineNumber() throw();

protected:
	const char* fpFileName;
	int32		fLineNumber;
};

};

namespace except = nException;

#endif
