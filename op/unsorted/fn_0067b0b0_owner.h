//	fn_0067b0b0_owner.h: the stream whose dword reader is STARFLEETOP 0x0067b0b0.

#ifndef fn_0067b0b0_owner_h
#define fn_0067b0b0_owner_h 1

// HYPOTHESIS: the owner is the reading side of tStream (Tiger/tStream.h declares only the writing
// operators): slot 2 (+0x8) reads a buffer, the byte at +4 asks for the values to be byte-swapped.
class fn_0067b0b0_owner
{
public:
	virtual void fn_slot0( void );
	virtual void fn_slot1( void );
	virtual fn_0067b0b0_owner &fn_slot2( void *buffer, long size );
	fn_0067b0b0_owner &fn_0067b0b0( unsigned long &v );
	unsigned char fSwap;
};

#endif	// fn_0067b0b0_owner_h
