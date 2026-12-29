//	tFileStream.h: tFileStream, a stream over a file.

#ifndef tFileStream_h
#define tFileStream_h 1

#include "Tiger/tFile.h"
#include "Tiger/tStream.h"

// HYPOTHESIS: tFileStream is a tStream over a tFile held at +0x08; only mSetPos is recovered, so
// the slots between tStream's and mSetPos are not declared.
class tFileStream: public tStream
{
public:
	virtual void	fn_slot4( void );
	virtual void	fn_slot5( void );
	virtual void	fn_slot6( void );
	virtual void	fn_slot7( void );
	virtual void	mSetPos( unsigned long pos );
	virtual tStream&	mGet( void* buffer, unsigned long size );
	virtual tStream&	mPut( void* buffer, unsigned long size );
	// HYPOTHESIS: a virtual of this class or its base, declared non-virtual.
	long	fn_00677bc0( void );
	tFile*	fFile;
};

#endif // tFileStream_h
