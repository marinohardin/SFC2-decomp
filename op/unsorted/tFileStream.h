//	tFileStream.h: tFileStream, a stream over a file.

#ifndef tFileStream_h
#define tFileStream_h 1

#include "Tiger/tFile.h"
#include "Tiger/tStream.h"

extern unsigned char g_00882e14;	// HYPOTHESIS: set, files are read byte-swapped

// HYPOTHESIS: tFileStream is a tStream over a tFile held at +0x08; only mSetPos is recovered, so
// the slots between tStream's and mSetPos are not declared.
// The original's table (0x007b7b00) has the class's readers in tStream's own slots: 0x00676250 reads
// through slot 2. Here they follow tStream's slots, because tStream.h names those differently.
class tFileStream: public tStream
{
public:
#ifdef TSTREAM_SWAP_CONSTRUCTOR
	tFileStream( tFile* file ) : tStream( g_00882e14 ) { fFile = file; }
#endif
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
