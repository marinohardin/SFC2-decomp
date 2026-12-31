// Unit:      unsorted/fn_00429000.cpp
// Functions: 0x004290da to 0x00429a18, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <windows.h>
#include <stdlib.h>
#include "Common/Thread/Optex.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_0096eca8.h"

int fn_0041f089( int param_1, int param_2, float param_3 );

inline void tOptex::SetSpinCount( int32u spinCount )
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	// No spinning on single CPU machines
	if( fProccessorState == kMultiProccessor )
	{
		::InterlockedExchange( (long*) &fpSharedInfo->fSpinCount, spinCount );
	}
}

// A member that does not use this: 0x004288d1 loads its own this into ecx for both calls.
// FUNCTION: STARFLEETOP 0x004290da
int fn_004288d1_Object::fn_004290da( short param_1 )
{
	return abs( param_1 - 0x2000 );
}

// FUNCTION: STARFLEETOP 0x004290ee
int8u tObject_00429103::fn_004290ee( int param_1 )
{
	fn_00429103_Table *table = field_08[param_1];
	int8u count;
	if( table )
		count = table->field_00;
	else
		count = 0;
	return count;
}

// FUNCTION: STARFLEETOP 0x00429103
bool tObject_00429103::fn_00429103( float param_1, int param_2, int param_3 )
{
	fn_00429103_Table *table = field_08[param_2];
	if( table && (int8u)param_3 < table->field_00 && table->field_04[(int8u)param_3] <= param_1 )
	{
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00429130
float tObject_00429103::fn_00429130( int param_1, int param_2, int param_3, int8u param_4, float param_5 )
{
	if( field_08[param_1] )
	{
		int type = field_08[param_1]->field_14;
		if( type == 1 )
		{
			return fn_004291a7( param_1, param_3, param_4 );
		}
		if( type == 0 )
		{
			float value;
			gObject_0096eca8.fn_00528fd1( field_d0[param_1]->field_30, field_00->fID, param_2, param_5, &value );
			return fn_00429220( param_1, param_3, value );
		}
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004291a7
float tObject_00429103::fn_004291a7( int param_1, int param_2, int8u param_3 )
{
	if( param_1 >= 0 && param_1 < 25 && field_08[param_1]->field_18[param_2] == 1 && field_6c[param_1] )
	{
		fn_004d703f_Array *array = (fn_004d703f_Array *)field_174[param_2];
		if( param_3 < ((fn_004d77ec_type *)array)->fn_005da49d() )
		{
			param_3 = field_6c[param_1]->field_24.fn_004d7099( array->fn_004d707c( param_3 ) );
			return field_6c[param_1]->field_24.fn_004d70ce( param_3 );
		}
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x00429220
float tObject_00429103::fn_00429220( int param_1, int param_2, float param_3 )
{
	if( param_1 >= 0 && param_1 < 25 && field_08[param_1]->field_18[param_2] == 1 )
	{
		fn_00429130_Source *source = field_d0[param_1];
		if( source )
		{
			if( source->field_24 == 1 )
			{
				return (float)fn_0041f089( (int)source->field_2c, source->field_28, param_3 );
			}
			if( param_3 < source->field_34 )
			{
				return source->field_2c;
			}
		}
	}
	return 0.0f;
}

#include <vector>
#include "unsorted/tClientCharacter.h"
#include "unsorted/tMetaMapHex.h"

// The SDK's inline destructor, the same body tClientCharacter.cpp claims as the game's copy
// (0x004296c8).
// MATCH-ONLY: with throw(), as in unsorted/fn_0042C000.cpp, so that this unit's copies of the
// wrappers' destructors store no unwind state before calling it.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

tThreadState *fn_005d4c97();

void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x0042929f
void fn_0042929f()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004292ab
tClientCharacter::tClientCharacter()
	: m_2c( 0 ),
	m_40( 0 ),
	m_44( 0 ),
	m_48( -1 ),
	m_4c( 1500 ),
	m_50( 0 ),
	m_54( 0 ),
	m_98( 0 ),
	m_9c( false ),
	m_b4( new std::vector<int> ),
	m_cc( (tObject_005391b0 *)new tMetaMapHex( false ) ),
	m_e4( fn_005d4c97()->DefaultThreadObjectUse() )
{
}

// FUNCTION: STARFLEETOP 0x00429403
inline void tOptex::CommonConstructor( tThreadState::eUse use, int32u spinCount, bool unicode, const void* pName )
{
	fUse = use;

	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fProccessorState == kNotSet )
	{
		// This is the 1st object constructed, get the number of CPUs
		SYSTEM_INFO sysInfo;
		::GetSystemInfo( &sysInfo );
		// MATCH-ONLY: validate( sysInfo.dwNumberOfProcessors > 0 ) written out, as in
		// Common/Thread/Optex.inl: the original's check names its file and line as below.
		if( !(sysInfo.dwNumberOfProcessors > 0) )
		{
			nException::tValidationFailed failed( "sysInfo.dwNumberOfProcessors > 0", "..\\..\\Common\\Thread\\Optex.cpp", 148 );
			failed.ReportException();
		}

		if( sysInfo.dwNumberOfProcessors == 1 )
		{
			fProccessorState = kSingleProccessor;
		}
		else
		{
			fProccessorState = kMultiProccessor;
		}

		fTreatWindows98As95 = false;

		fIsWindows95		= tOSVersion::Instance()->IsWindows95();
		fIsWindows98		= tOSVersion::Instance()->IsWindows98();
	}

	fUseCriticalSections = fIsWindows95;
	if ( fTreatWindows98As95 )
	{
		fUseCriticalSections = fIsWindows98;
	}

	fEvent				 = NULL;
	fFileMapping		 = NULL;
	fpSharedInfo		 = NULL;

	if( pName == NULL ) // Creating a single-process optex
	{
		if( ! fUseCriticalSections )
		{
			fEvent = ::CreateEventA( NULL, false, false, NULL );
		}

		fpSharedInfo = new tSharedInfo;
		::ZeroMemory( fpSharedInfo, sizeof(*fpSharedInfo) );
	}
	else // Creating a cross-process optex
	{
		char name[100];

		name[0] = 0;
		::wsprintfA( name, unicode ? "%s%S" : "%s%s", "Optex_Event_", pName );
		fEvent = ::CreateEventA( NULL, false, false, name );

		name[0] = 0;
		::wsprintfA( name, unicode ? "%s%S" : "%s%s", "Optex_MMF_", pName );
		fFileMapping = ::CreateFileMappingA( INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(*fpSharedInfo), name );
		fpSharedInfo = (tSharedInfo*) ::MapViewOfFile( fFileMapping, FILE_MAP_WRITE, 0, 0, 0 );
	}

	SetSpinCount( spinCount );

	// Windows 9x is slow at CreateEvent, so we use CriticalSections instead.
	if ( fUseCriticalSections )
	{
		::InitializeCriticalSection( &( fpSharedInfo->fCriticalSection ) );
	}
}

// MATCH-ONLY: never called; makes VC6 emit the constructor's common part above out of line.
struct fn_00429403_use : tOptex
{
	void fn_use( const void* pName ) { CommonConstructor( tThreadState::kIgnoreThreadObject, 0, false, pName ); }
};
#pragma inline_depth( 0 )
void fn_00429403_emit( fn_00429403_use* optex, const void* pName )
{
	optex->fn_use( pName );
}
#pragma inline_depth()
