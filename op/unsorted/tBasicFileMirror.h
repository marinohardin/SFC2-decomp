//	tBasicFileMirror.h: tBasicFileMirror, a file that copies what is read from one file to another.
// Evidence:  class (RTTI: base tBasicFile, vftable 0x007ab0d8; original file unknown)

#ifndef tBasicFileMirror_h
#define tBasicFileMirror_h 1

#include "Tiger/tbasicfile.h"

// HYPOTHESIS: a file that forwards to two files; only the members the matched functions use
// are declared, and the member names are unknown.
class tBasicFileMirror : public tBasicFile
{
public:
	// Inline: 0x00510470 expands it.
	tBasicFileMirror( tBasicFile *source, tBasicFile *copy )
	{
		field_4 = source;
		field_8 = copy;
	}

	virtual unsigned char	mIsOpen( void );
	virtual unsigned char	mClose( void );
	virtual unsigned char	mEOF( void );
	virtual unsigned long	mRead( void *buffer, unsigned long size );
	virtual unsigned long	mWrite( const void *buffer, unsigned long size );
	virtual unsigned long	mFilePos( void );
	virtual unsigned long	mFileSize( void );
	virtual unsigned char	mSeekSet( long position );
	virtual unsigned char	mSeekCur( long offset );
	virtual unsigned char	mSeekEnd( long offset );

private:
	tBasicFile				*field_4;
	tBasicFile				*field_8;
};

#endif	// tBasicFileMirror_h
