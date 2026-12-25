//	tBufferStream.h: name and base from the exe's RTTI, vftable 0x007b7dc4.

#ifndef tBufferStream_h
#define tBufferStream_h 1

#include "Tiger/tStream.h"

// Four slots, tStream's; no destructor is in the table, so none is declared. Slots 0 and 1 are the
// shared bodies 0x0067eb10 (returns the pointer at +0x8) and 0x006454d0 (one argument); tStream.h
// has other signatures for them, so they are not declared here.
class tBufferStream : public tStream
{
public:
	virtual tStream&	fn_slot2( void* buffer, long size );	// 0x0067eb20: reads
	virtual tStream&	fn_slot3( void* buffer, long size );	// 0x0067eb50: writes

protected:
	char*	field_08;	// the position; both move it on by the size
};

#endif	// tBufferStream_h
