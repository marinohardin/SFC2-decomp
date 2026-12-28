//	Streamable.h
//
//	The base class of every object that streams in and out of a data store.
//	Declarations follow the SDK's header.
//
#if !defined( Streamable_h )
#define Streamable_h

#pragma once

#include "Common/BaseTypes.h"
#include "Common/DataStore/DataStorePre.h"
#include "Common/Exceptions/BaseException.h"

#include <string>
#include <map>

class type_info;

namespace nDataStore
{

class tStreamable
{
public:
	typedef int32u iObjectID;
	typedef int8u iObjectVersion;

	class tCRCFailed : public except::tBaseException
	{
	public:
		tCRCFailed( const std::string& toObject, const std::string& forObject, const char* file, int32 lineNumber );
		// MATCH-ONLY: the SDK header has no copy constructor; the compiler's implicit one
		// (thrown by value in operator>>) is written out so that it can carry its address.
		tCRCFailed( const tCRCFailed& other );
		// MATCH-ONLY: no destructor declared; the original's (0x006f8cd0) is the implicit one.

		virtual void ReportException( const char* caughtDescription = NULL );

	protected:
		std::string fToObject;
		std::string fForObject;
	};

	tStreamable( iObjectVersion versionNumber = 0 );
#if defined( STREAMABLE_OUT_OF_LINE_COPY )
	// MATCH-ONLY: the compiler's implicit copy constructor (0x00578cac), declared so that the unit
	// of 0x005bbd62 calls it, as the original does there, and does not expand it.
	tStreamable( const tStreamable& other );
#endif
#if defined( STREAMABLE_OUT_OF_LINE_ASSIGN )
	// MATCH-ONLY: the compiler's implicit copy assignment (0x0053e2b9), declared so that the unit
	// of 0x0054258b calls it, as the original does there, and does not expand it.
	tStreamable& operator=( const tStreamable& other );
#endif
	virtual ~tStreamable();
	void* scalar_deleting_destructor( unsigned char flags );

	friend nDataStore::tInput& operator>>( nDataStore::tInput& input, tStreamable& object );
	friend nDataStore::tOutput& operator<<( nDataStore::tOutput& output, const tStreamable& object );

	virtual	void StreamOut( nDataStore::tOutput& output ) const = 0;
	virtual	void StreamIn( nDataStore::tInput& input ) = 0;

	iObjectID		GetObjectID() const;
	iObjectVersion	GetVersion() const;

public:
	class tObjectIDInfo
	{
	public:
		tObjectIDInfo();

		std::string fObjectName;
		int32u		fCRC;
	};

	typedef std::map< const type_info*, tObjectIDInfo > iObjectIDInfoLookup;
	static iObjectIDInfoLookup fObjectIDInfoLookup;

	mutable iObjectID	fObjectID;
	iObjectVersion 		fObjectVersion;
};

// The friend declarations above do not make these visible to ordinary lookup.
tInput& operator>>( tInput& input, tStreamable& object );
tOutput& operator<<( tOutput& output, const tStreamable& object );

};

#endif
