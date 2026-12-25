#include "Tiger/tbasic.h"
#include "Tiger/tbasicfile.h"

// The class is in unsorted/tBasicFileMirror.h; empty lines keep the line numbers.
#include "unsorted/tBasicFileMirror.h"



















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

// FUNCTION: STARFLEETOP 0x005106e4 ??_GtBasicFileMirror@@UAEPAXI@Z

// MATCH-ONLY: exists only to make this unit emit the class's vftable and so its deleting
// destructor; not a function of the original.
tBasicFile *fn_emit_005106e4( tBasicFile *source, tBasicFile *copy )
{
	return new tBasicFileMirror( source, copy );
}
