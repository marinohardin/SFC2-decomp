#include "Tiger/tbasic.h"
#include "Tiger/tbasicfile.h"

// HYPOTHESIS: a file that forwards to two files; only the members the matched functions use
// are declared, and the member names are unknown.
class tBasicFileMirror : public tBasicFile
{
public:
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

// FUNCTION: STARFLEETOP 0x005105f9
unsigned char tBasicFileMirror::mIsOpen( void )
{
	return field_4->mIsOpen() && field_8->mIsOpen();
}

// FUNCTION: STARFLEETOP 0x0051061d
unsigned char tBasicFileMirror::mClose( void )
{
	return field_4->mClose() && field_8->mClose();
}

// FUNCTION: STARFLEETOP 0x00510641
unsigned char tBasicFileMirror::mEOF( void )
{
	return field_4->mEOF() && field_8->mEOF();
}

// FUNCTION: STARFLEETOP 0x00510665
unsigned long tBasicFileMirror::mRead( void *buffer, unsigned long size )
{
	unsigned long count = field_4->mRead( buffer, size );
	field_8->mWrite( buffer, count );
	return count;
}

// FUNCTION: STARFLEETOP 0x0051068f
unsigned long tBasicFileMirror::mWrite( const void *buffer, unsigned long size )
{
	assert( 0 );
	return 0;
}

// FUNCTION: STARFLEETOP 0x005106a7
unsigned long tBasicFileMirror::mFilePos( void )
{
	return field_4->mFilePos();
}

// FUNCTION: STARFLEETOP 0x005106af
unsigned long tBasicFileMirror::mFileSize( void )
{
	return field_4->mFileSize();
}

// FUNCTION: STARFLEETOP 0x005106b7
unsigned char tBasicFileMirror::mSeekSet( long position )
{
	return field_4->mSeekSet( position );
}

// FUNCTION: STARFLEETOP 0x005106c6
unsigned char tBasicFileMirror::mSeekCur( long offset )
{
	return field_4->mSeekCur( offset );
}

// FUNCTION: STARFLEETOP 0x005106d5
unsigned char tBasicFileMirror::mSeekEnd( long offset )
{
	return field_4->mSeekEnd( offset );
}
