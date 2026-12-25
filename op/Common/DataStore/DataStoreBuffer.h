//	DataStoreBuffer.h
//	The byte store behind a data store's input and output. Declarations follow the SDK's header,
//	without its operator const byte*() (tools/manifest.py cannot read it yet). The original has the
//	inline functions in DataStoreBuffer.cpp; here they follow the class, only the ones used so far.
//	MATCH-ONLY: tBuffer::Write, defined inline here and inlined by FileDatabaseMgr.cpp's StreamOut,
//	is left out where DATASTORE_OUT_OF_LINE_WRITE is defined: tClientCharacter.cpp holds the copy
//	the compiler emitted out of line (0x0042a0fc), which the harness can claim only from a .cpp.
//	MATCH-ONLY: tBuffer::Get is left out where DATASTORE_OUT_OF_LINE_BUFFER_GET is defined, for
//	the same reason: unsorted/fn_0042A000.cpp holds its out-of-line copy (0x0042a31c). Read, left
//	out by DATASTORE_OUT_OF_LINE_BUFFER_READ; no unit defines it yet, so a consumer keeps its original code.
#if !defined( DataStoreBuffer_h )
#define DataStoreBuffer_h
#pragma once
#include "Common/BaseTypes.h"
#include "Common/Object.h"
#include "Common/Exceptions/OutOfBounds.h"
#include <vector>
#include <iosfwd>
// MATCH-ONLY: unsorted/fn_005D6000.cpp names the byte vector's folded destructor through this.
#ifndef DATASTORE_BUFFER_VECTOR
#define DATASTORE_BUFFER_VECTOR iBuffer
#endif
template<> void std::vector< byte >::insert( iterator _P, const_iterator _F, const_iterator _L );	// defined in unsorted/fn_00428417.cpp
namespace nDataStore
{

typedef int32u iPos;

class tBuffer : public tObject
{
public:
	typedef int32u iBufferSize;

	inline tBuffer( iBufferSize initSize = 0 );
	inline ~tBuffer();

	inline void Clear();

	inline void Put( byte data );
	inline void Write( const byte* data, int32u size );

	inline byte Get( iPos getPos ) const;
	inline void Read( byte* data, int32 size, iPos getPos ) const;

	inline iBufferSize Size() const;

protected:
#ifndef DATASTORE_FOLDED_BUFFER_VECTOR
	typedef std::vector<byte> iBuffer;
#else	// MATCH-ONLY: units that expand ~tBuffer (tNewsStory.cpp) and must name 0x00571a7a's claimed type
	typedef fn_005717f7_vector iBuffer;
#endif

	DATASTORE_BUFFER_VECTOR fBuffer;
};

std::istream& operator>>( std::istream& inputStream, tBuffer& input );
std::ostream& operator<<( std::ostream& outputStream, const tBuffer& output );

#ifndef DATASTORE_OUT_OF_LINE_WRITE
void tBuffer::Write( const byte* data, int32u size )
{
	fBuffer.insert( fBuffer.end(), data, data + size );
}
#endif
#ifndef DATASTORE_OUT_OF_LINE_BUFFER_GET
byte tBuffer::Get( iPos getPos ) const
{
	if( getPos >= Size() )
	{
#if defined( DATASTORE_BUFFER_FILE )	// MATCH-ONLY: the exe's file and line as constants, for a unit that emits Read out of line
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos, DATASTORE_BUFFER_FILE, 117 );
#else
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos, __FILE__, __LINE__ );
#endif
	}

	return fBuffer[getPos];
}
#endif
#ifndef DATASTORE_OUT_OF_LINE_BUFFER_READ
void tBuffer::Read( byte* data, int32 size, iPos getPos ) const
{
	if( getPos + size > Size() )
	{
// MATCH-ONLY: the original defines this inline body in DataStoreBuffer.cpp, which its header
// includes; the exe's exception carries that file and line (0x006fc090). Only a unit that
// defines DATASTORE_BUFFER_READ_LINE gets them: a unit that emits Read out of line has its
// source listing open the named file from the unit's folder, which fails outside this one.
#if defined( DATASTORE_BUFFER_FILE )
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos + size, DATASTORE_BUFFER_FILE, 129 );
#else
#if defined( DATASTORE_BUFFER_READ_LINE )
#line 128 "DataStoreBuffer.cpp"
#endif
		throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos + size, __FILE__, __LINE__ );
#if defined( DATASTORE_BUFFER_READ_LINE )
#line 99 "DataStoreBuffer.h"
#endif
#endif
	}

	iBuffer::const_iterator start = fBuffer.begin() + getPos;
	iBuffer::const_iterator end = start + size;

	std::copy( start, end, data );
}
#endif
#ifndef DATASTORE_FOLDED_BUFFER_VECTOR
void tBuffer::Put( byte data )
{
	fBuffer.push_back( data );
}

tBuffer::iBufferSize tBuffer::Size() const
{
	return fBuffer.size();
}
#endif

};

#endif
