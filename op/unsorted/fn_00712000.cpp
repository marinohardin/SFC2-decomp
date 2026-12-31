// Unit:      unsorted/fn_00712000.cpp
// Functions: 0x00712370 to 0x00712670, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/AutoPtr.h"	// before any header that brings in the compiler's own <memory>
#include "Common/Exceptions/BaseException.h"
#include "unsorted/nDatabase__tAccessViolationOnNonLockedObject.h"
#include "unsorted/CSymbolEngine.h"
#include <windows.h>
#include <imagehlp.h>
#include <mbstring.h>

extern std::auto_ptr<CSymbolEngine> fSymbolEngine;

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// The callback StackWalk asks for a module's base address (tCallStack::BuildCallStack).
// FUNCTION: STARFLEETOP 0x00712370
DWORD __stdcall fn_00712370( HANDLE process, DWORD address )
{
	IMAGEHLP_MODULE module;
	module.SizeOfStruct = sizeof( module );
	if( ::SymGetModuleInfo( fSymbolEngine.get()->field_4, address, &module ) )
		return module.BaseOfImage;

	MEMORY_BASIC_INFORMATION info;
	if( ::VirtualQueryEx( process, (LPCVOID)address, &info, sizeof( info ) ) )
	{
		char fileName[MAX_PATH];
		DWORD length = ::GetModuleFileName( (HINSTANCE)info.AllocationBase, fileName, MAX_PATH );
		HANDLE file = NULL;
		if( length != 0 )
			file = ::CreateFile( fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL );

		::SymLoadModule( fSymbolEngine.get()->field_4, file, length != 0 ? fileName : NULL, NULL,
			(DWORD)info.AllocationBase, 0 );
		return (DWORD)info.AllocationBase;
	}

	return 0;
}

// HYPOTHESIS: the original expands this from an inline member of CSymbolEngine, as it reads the
// engine once for the whole search; its name is not known. It walks back up to 100 bytes to the
// nearest address that has a line.
class fn_00712450_engine : public CSymbolEngine
{
public:
	BOOL FindLine(DWORD address, DWORD* displacement, IMAGEHLP_LINE* line )
	{
		DWORD back = 0;
		while( !::SymGetLineFromAddr( field_4, address - back, displacement, line ) )
		{
			back++;
			if( back == 100 )
				return FALSE;
		}

		if( back != 0 )
			*displacement = back;

		return TRUE;
	}
};

// Describes a code address in the text and returns the text's length.
// FUNCTION: STARFLEETOP 0x00712450
DWORD ConvertAddress( DWORD address, char* text )
{
	char symbolBuffer[sizeof( IMAGEHLP_SYMBOL ) + MAX_PATH];
	IMAGEHLP_MODULE module;
	memset( symbolBuffer, 0, sizeof( symbolBuffer ) );
	memset( &module, 0, sizeof( module ) );

	IMAGEHLP_SYMBOL* symbol = (IMAGEHLP_SYMBOL*)symbolBuffer;
	symbol->SizeOfStruct = sizeof( IMAGEHLP_SYMBOL );
	symbol->Address = address;
	symbol->MaxNameLength = MAX_PATH;
	module.SizeOfStruct = sizeof( module );

	char* end = text;
	end += wsprintf( end, "0x%08X ", address );

	if( ::SymGetModuleInfo( fSymbolEngine.get()->field_4, address, &module ) )
	{
		char* name = (char*)_mbsrchr( (const unsigned char*)module.ImageName, '\\' );
		if( name != NULL )
			name++;
		else
			name = module.ImageName;

		end += wsprintf( end, "%s: ", name );
	}
	else
	{
		end += wsprintf( end, "<unknown module>: " );
	}

	DWORD displacement;
	if( ::SymGetSymFromAddr( fSymbolEngine.get()->field_4, address, &displacement, symbol ) )
	{
		if( displacement == 0 )
			end += wsprintf( end, "%s", symbol->Name );
		else
			end += wsprintf( end, "%s + %d bytes", symbol->Name, displacement );

		IMAGEHLP_LINE line;
		memset( &line, 0, sizeof( line ) );
		line.SizeOfStruct = sizeof( line );
		if( ( (fn_00712450_engine*)fSymbolEngine.get() )->FindLine( address, &displacement, &line ) )
		{
			end += wsprintf( end, "\n\t\t%s, Line %d", line.FileName, line.LineNumber );
			if( displacement != 0 )
				end += wsprintf( end, " + %d bytes", displacement );
		}
	}
	else
	{
		end += wsprintf( end, "<unknown symbol>" );
	}

	end += wsprintf( end, "\n" );
	return end - text;
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00712660
void fn_00712660()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00712670
nDatabase::tAccessViolationOnNonLockedObject::tAccessViolationOnNonLockedObject( const char* pDescription, const char* pFile, int32 lineNumber )
	: nException::tBaseException( "Access violation on non locked object", pFile, lineNumber ),
	  field_14( pDescription )
{
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x007126c0
void fn_007126c0()
{
	atexit( fn_004bd431 );
}
