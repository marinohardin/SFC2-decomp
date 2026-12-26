// Unit:      unsorted/twDLLMgrBase.cpp
// Functions: 0x006b58a0 to 0x006b5fa0, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

#include "unsorted/twDLLMgrBase.h"

// HYPOTHESIS: the types of the two functions mEnumerate looks up in a DLL.
typedef int (*tVersionFunction)();
typedef unsigned char (*tInfoFunction)( void **info, unsigned int *size );

// FUNCTION: STARFLEETOP 0x006b58a0
twDLLMgrBase::twDLLMgrBase()
{
	field_4 = 0;
	field_8 = 0;
}

// FUNCTION: STARFLEETOP 0x006b58c0
unsigned char twDLLMgrBase::mInit( const char *path, const char *subPath, const char *pattern )
{
	mDone();

	const UINT kOldErrorMode = SetErrorMode( SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX );
	HINSTANCE hInst = GetModuleHandleA( 0 );
	char fullPath[260];

	int length;
	char *pAppend;
	int subDirMode;

	// HYPOTHESIS: the endless loop and its labels. The original tests the count at the bottom and
	// jumps back to the top, which a for loop does not give.
	int searchMode = 0;
	while( 1 )
	{
		switch( searchMode )
		{
			case 0:
				if( path == 0 )
				{
					goto next;
				}
				strcpy( fullPath, path );
				if( strlen( fullPath ) == 0 )
				{
					goto next;
				}
				break;
			case 1:
			{
				if( GetModuleFileNameA( hInst, fullPath, sizeof( fullPath ) - 1 ) == 0 )
				{
					goto next;
				}
				char *slash = strrchr( fullPath, '\\' );
				if( slash == 0 )
				{
					goto next;
				}
				*slash = 0;
				break;
			}
			case 2:
				if( GetCurrentDirectoryA( sizeof( fullPath ) - 1, fullPath ) == 0 )
				{
					goto next;
				}
				break;
			case 3:
			{
				static const char *kEnvStr = "QSDRIVERS";
				if( GetEnvironmentVariableA( kEnvStr, fullPath, sizeof( fullPath ) ) == 0 )
				{
					goto next;
				}
				length = strlen( fullPath );
				if( length == 0 )
				{
					goto next;
				}
				if( fullPath[0] == '"' && fullPath[length - 1] == '"' )
				{
					length -= 2;
					for( int i = 0; i < length; i++ )
					{
						fullPath[i] = fullPath[i + 1];
					}
					fullPath[length] = 0;
				}
				break;
			}
			default:
				SetErrorMode( kOldErrorMode );
				return 0;
		}

		length = strlen( fullPath );
		if( length == 0 )
		{
			goto next;
		}
		if( fullPath[length - 1] != '\\' )
		{
			fullPath[length] = '\\';
			fullPath[length + 1] = 0;
			length++;
		}
		pAppend = fullPath + length;

		for( subDirMode = 0; subDirMode < 4; subDirMode++ )
		{
			switch( subDirMode )
			{
				case 0:
					if( subPath == 0 || *subPath == 0 )
					{
						continue;
					}
					strcpy( pAppend, subPath );
					break;
				case 1:
					*pAppend = 0;
					break;
				case 2:
					strcpy( pAppend, "DLL" );
					break;
				case 3:
					strcpy( pAppend, "DRIVERS" );
					break;
				default:
					continue;
			}

			length = strlen( fullPath );
			if( fullPath[length - 1] != '\\' )
			{
				fullPath[length] = '\\';
				fullPath[length + 1] = 0;
				length++;
			}
			char *pName = fullPath + length;
			strcpy( pName, pattern != 0 ? pattern : "*.dll" );

			WIN32_FIND_DATAA fdata;
			HANDLE handle = FindFirstFileA( fullPath, &fdata );
			if( handle == INVALID_HANDLE_VALUE )
			{
				continue;
			}
			do
			{
				if( !( fdata.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ) )
				{
					strcpy( pName, fdata.cFileName );
					tDLLInfo *info = new tDLLInfo;
					if( info != 0 )
					{
						int id = field_8;
						info->field_000 = 0;
						strcpy( info->field_004, fullPath );
						info->field_108 = id;
						info->field_10c = 0;
						info->field_110 = 0;
						info->field_114 = 0;
						info->field_118 = 0;
						for( int i = 0; i < 8; i++ )
						{
							info->field_11c[i] = 0;
						}
						info->field_000 = field_4;
						field_4 = info;
						field_8++;
					}
					else
					{
						FindClose( handle );
						mDone();
						SetErrorMode( kOldErrorMode );
						return 0;
					}
				}
			}
			while( FindNextFileA( handle, &fdata ) );
			FindClose( handle );
			if( field_8 > 0 )
			{
				goto done;
			}
		}
next:
		searchMode++;
		if( searchMode >= 4 )
		{
			break;
		}
	}

done:
	SetErrorMode( kOldErrorMode );
	return field_8 > 0;
}

// FUNCTION: STARFLEETOP 0x006b5ca0
void twDLLMgrBase::mDone()
{
	tDLLInfo *next;
	for( tDLLInfo *info = field_4; info != 0; info = next )
	{
		next = info->field_000;
		if( info != 0 )
		{
			while( info->field_10c > 0 )
			{
				if( --info->field_10c == 0 )
				{
					FreeLibrary( (HMODULE)info->field_110 );
					info->field_110 = 0;
				}
			}
			if( info->field_114 != 0 )
			{
				delete info->field_114;
			}
			delete info;
		}
	}
	field_4 = 0;
	field_8 = 0;
}

// FUNCTION: STARFLEETOP 0x006b5d30
unsigned char twDLLMgrBase::mEnumerate( const char *infoFunction, unsigned char (*callback)( tDLLInfo *, void * ), void *data, const char *versionFunction, int version )
{
	const UINT kOldErrorMode = SetErrorMode( SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX );
	int numCalls = 0;
	for( tDLLInfo *info = field_4; info != 0; info = info->field_000 )
	{
		if( info->field_10c == 0 )
		{
			info->field_110 = LoadLibraryA( info->field_004 );
			if( info->field_110 == 0 )
			{
				continue;
			}
		}
		info->field_10c++;
		HMODULE module = (HMODULE)info->field_110;
		if( module == 0 )
		{
			continue;
		}
		if( versionFunction != 0 )
		{
			tVersionFunction getVersion = (tVersionFunction)GetProcAddress( module, versionFunction );
			if( getVersion == 0 || getVersion() < version )
			{
				if( info->field_10c > 0 )
				{
					if( --info->field_10c == 0 )
					{
						FreeLibrary( (HMODULE)info->field_110 );
						info->field_110 = 0;
					}
				}
				continue;
			}
		}
		tInfoFunction getInfo = (tInfoFunction)GetProcAddress( module, infoFunction );
		unsigned int infoSize = 0;
		void *pInfo = 0;
		if( getInfo == 0 || !getInfo( &pInfo, &infoSize ) )
		{
			if( info->field_10c > 0 )
			{
				if( --info->field_10c == 0 )
				{
					FreeLibrary( (HMODULE)info->field_110 );
					info->field_110 = 0;
				}
			}
			continue;
		}
		unsigned int size = infoSize;
		const void *source = pInfo;
		if( info->field_114 != 0 )
		{
			delete info->field_114;
		}
		void *copy = new char[size];
		if( copy != 0 )
		{
			memcpy( copy, source, size );
			info->field_114 = copy;
			numCalls++;
			if( !callback( info, data ) )
			{
				if( info->field_10c > 0 )
				{
					if( --info->field_10c == 0 )
					{
						FreeLibrary( (HMODULE)info->field_110 );
						info->field_110 = 0;
					}
				}
				break;
			}
		}
		if( info->field_10c > 0 )
		{
			if( --info->field_10c == 0 )
			{
				FreeLibrary( (HMODULE)info->field_110 );
				info->field_110 = 0;
			}
		}
	}
	SetErrorMode( kOldErrorMode );
	return numCalls > 0;
}

// FUNCTION: STARFLEETOP 0x006b5ee0
void *twDLLMgrBase::mCreateInterface( const char *createFunction, int id )
{
	tDLLInfo *info = field_4;
	while( info->field_108 != id )
	{
		info = info->field_000;
	}
	if( info != 0 )
	{
		if( info->field_10c == 0 )
		{
			info->field_110 = LoadLibraryA( info->field_004 );
			if( info->field_110 == 0 )
			{
				return 0;
			}
		}
		info->field_10c++;
		HMODULE module = (HMODULE)info->field_110;
		if( module != 0 )
		{
			FARPROC create = GetProcAddress( module, createFunction );
			if( create == 0 )
			{
				if( info->field_10c > 0 )
				{
					if( --info->field_10c == 0 )
					{
						FreeLibrary( (HMODULE)info->field_110 );
						info->field_110 = 0;
					}
				}
			}
			else
			{
				void *result = (void *)create();
				if( result != 0 )
				{
					return result;
				}
				if( info->field_10c > 0 )
				{
					if( --info->field_10c == 0 )
					{
						FreeLibrary( (HMODULE)info->field_110 );
						info->field_110 = 0;
					}
				}
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006b5fa0
void twDLLMgrBase::mFreeInterface( tDLLInfo *info )
{
	if( info->field_10c > 0 )
	{
		if( --info->field_10c == 0 )
		{
			FreeLibrary( (HMODULE)info->field_110 );
			info->field_110 = 0;
		}
	}
}
