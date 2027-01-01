#include <windows.h>
#include <string>

#include "Common/Crypto/CRC32.h"

// FUNCTION: STARFLEETOP 0x006fd970
void tCRC32::GenerateCRCTable()
{
	for( int i = 0; i < kTableSize; i++ )
	{
		int32u crc = i << 24;
		for( int j = 0; j < 8; j++ )
		{
			if( crc & 0x80000000 )
				crc = ( crc << 1 ) ^ 0x04C11DB7;	// HYPOTHESIS: the polynomial literal, not fPolynomial, which VC6 would not fold
			else
				crc = crc << 1;
		}
		fTable[ i ] = crc;
	}
}

// FUNCTION: STARFLEETOP 0x006fd9b0
int32u tCRC32::UpdateCRC( int32u crc_accum, const char *data_blk_ptr, int32 data_blk_size )
{
	for( int32 j = 0; j < data_blk_size; j++ )
	{
		int32 i = ( ( int32 )( crc_accum >> 24 ) ^ *data_blk_ptr++ ) & 0xFF;
		crc_accum = ( crc_accum << 8 ) ^ fTable[ i ];
	}
	return crc_accum;
}

// FUNCTION: STARFLEETOP 0x006fd9f0
int32u tCRC32::CalcFileCRC( const std::string& fileName, int32u nSeed )
{
	if( fileName.empty() )
		return 0;

	HANDLE hFile = CreateFileA( fileName.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL );
	if( hFile == INVALID_HANDLE_VALUE )
		return 0;

	DWORD fileSize = GetFileSize( hFile, NULL );
	DWORD totalRead = 0;
	DWORD bytesRead = 0;
	int32u crc = nSeed;
	char buffer[ kCRCBufferSize ];

	while( ReadFile( hFile, buffer, kCRCBufferSize, &bytesRead, NULL ) && bytesRead > 0 )
	{
		totalRead += bytesRead;
		crc = UpdateCRC( crc, buffer, bytesRead );
	}
	CloseHandle( hFile );

	if( totalRead != fileSize )
		return 0;
	return crc;
}

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006fdb00
void fn_006fdb00()
{
	atexit( fn_004bd431 );
}
