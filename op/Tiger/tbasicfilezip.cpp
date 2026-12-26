//	tbasicfilezip.cpp: tBasicFileZip, the file interface over a file stored in the data zip.

#define TBASICFILE_DESTRUCTOR_ELSEWHERE	// MATCH-ONLY: the deleting destructor (0x0050ba24) is the copy in unsorted/tBasicFile.cpp
#include "Tiger/tbasicfilezip.h"
#include "Tiger/tZipInfoMgr.h"

namespace tBasicFileZipNamespace
{

// FUNCTION: STARFLEETOP 0x00628610
unsigned char tBasicFileZip::mOpenForRead( const char *name )
{
	mClose();
	if ( field_4 )
	{
		if ( field_4->mOpenForRead( name ) )
		{
			field_14 = 0;
			return 1;
		}
		if ( field_18 )
		{
			const tZipInfoMgr::tZipEntry *pEntry = field_18->mFindEntry( name );
			if ( pEntry && pEntry->field_10 == 0 && pEntry->field_8 == pEntry->field_c &&
				 field_4->mOpenForRead( field_18->field_8 ) )
			{
				field_8 = pEntry->field_c;
				field_c = 0;
				field_10 = pEntry->field_4;
				field_14 = 1;
				if ( !mSeekSet( 0 ) )
				{
					mClose();
					return 0;
				}
				return 1;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006286b0
unsigned char tBasicFileZip::mOpenForWrite( const char *name )
{
	mClose();
	if ( field_4 )
	{
		if ( field_4->mOpenForWrite( name ) )
		{
			field_14 = 0;
			return 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006286e0
unsigned char tBasicFileZip::mIsOpen( void )
{
	if ( !field_4 )
		return 0;
	return field_4->mIsOpen();
}

// FUNCTION: STARFLEETOP 0x006286f0
unsigned char tBasicFileZip::mClose( void )
{
	if ( field_4 )
		return field_4->mClose();
	return 1;
}

// FUNCTION: STARFLEETOP 0x00628700
unsigned char tBasicFileZip::mEOF( void )
{
	if ( !field_4 )
		return 0;
	if ( !field_14 )
		return field_4->mEOF();
	return field_c >= field_8;
}

// FUNCTION: STARFLEETOP 0x00628730
unsigned long tBasicFileZip::mRead( void *buffer, unsigned long size )
{
	if ( !field_4 )
		return 0;
	if ( !field_14 )
		return field_4->mRead( buffer, size );
	unsigned long count = ( field_c + size > field_8 ) ? field_8 - field_c : size;
	if ( count )
		count = field_4->mRead( buffer, count );
	field_c += count;
	return count;
}

// FUNCTION: STARFLEETOP 0x00628790
unsigned long tBasicFileZip::mWrite( const void *buffer, unsigned long size )
{
	if ( !field_4 )
		return 0;
	if ( field_14 )
		return 0;
	return field_4->mWrite( buffer, size );
}

// FUNCTION: STARFLEETOP 0x006287c0
unsigned long tBasicFileZip::mFilePos( void )
{
	if ( !field_4 )
		return 0;
	if ( !field_14 )
		return field_4->mFilePos();
	return field_c;
}

// FUNCTION: STARFLEETOP 0x006287e0
unsigned long tBasicFileZip::mFileSize( void )
{
	if ( !field_4 )
		return 0;
	if ( !field_14 )
		return field_4->mFileSize();
	return field_8;
}

// FUNCTION: STARFLEETOP 0x00628800
unsigned char tBasicFileZip::mSeekSet( long position )
{
	if ( field_4 )
	{
		if ( !field_14 )
			return field_4->mSeekSet( position );
		if ( position >= 0 && (unsigned long)position <= field_8 )
		{
			if ( field_4->mSeekSet( field_10 + position ) )
			{
				field_c = position;
				return 1;
			}
			field_c = field_4->mFilePos() - field_10;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00628860
unsigned char tBasicFileZip::mSeekCur( long offset )
{
	if ( field_4 )
	{
		if ( !field_14 )
			return field_4->mSeekCur( offset );
		unsigned long position = field_c + offset;
		if ( (long)position >= 0 && position <= field_8 )
		{
			if ( field_4->mSeekSet( field_10 + position ) )
			{
				field_c = position;
				return 1;
			}
			field_c = field_4->mFilePos() - field_10;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006288c0
unsigned char tBasicFileZip::mSeekEnd( long offset )
{
	if ( field_4 )
	{
		if ( !field_14 )
			return field_4->mSeekEnd( offset );
		unsigned long position = field_8 + offset;
		if ( (long)position >= 0 && position <= field_8 )
		{
			if ( field_4->mSeekSet( field_10 + position ) )
			{
				field_c = position;
				return 1;
			}
			field_c = field_4->mFilePos() - field_10;
		}
	}
	return 0;
}

}

// FUNCTION: STARFLEETOP 0x00628930
tBasicFile *_NewBasicFileZip( tZipInfoMgr *zipInfoMgr )
{
	return new tBasicFileZipNamespace::tBasicFileZip( zipInfoMgr );
}
