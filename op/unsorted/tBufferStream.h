//	tBufferStream.h: name and base from the exe's RTTI, vftable 0x007b7dc4.

#ifndef tBufferStream_h
#define tBufferStream_h 1

#include "Tiger/tStream.h"

// Four slots, tStream's; no destructor is in the table, so none is declared. Slots 0 and 1 are the
// shared bodies 0x0067eb10 (returns the pointer at +0x8) and 0x006454d0 (one argument); tStream.h
// has other signatures for them, so they are not declared here.
extern unsigned char g_008830d0;	// HYPOTHESIS: set, buffers are read byte-swapped

class tBufferStream : public tStream
{
public:
	tBufferStream( void* buffer ) { fSwap = g_008830d0; field_08 = (char*)buffer; }
	// HYPOTHESIS: the position and a move of it over 9-byte entries, as 0x0067e430 expands them; the
	// names are not known.
	// MATCH-ONLY: the sum is kept in the count, for its register.
	char*	fn_position() { return field_08; }
	void	fn_skip( int count ) { count += (int)( field_08 + count * 8 ); field_08 = (char*)count; }
	virtual tStream&	fn_slot2( void* buffer, long size );	// 0x0067eb20: reads
	virtual tStream&	fn_slot3( void* buffer, long size );	// 0x0067eb50: writes

protected:
	char*	field_08;	// the position; both move it on by the size
};

#endif	// tBufferStream_h
