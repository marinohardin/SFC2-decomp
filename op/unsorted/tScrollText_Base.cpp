#define tScrollText_Base_INLINE_DTOR	// MATCH-ONLY: see the header
#include "unsorted/tScrollText_Base.h"
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "Tiger/tFormatStr.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a guarded static of a common header; its object is not known.
// FUNCTION: STARFLEETOP 0x0050afbe
void fn_0050afbe()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x0050afcf
tMatrix g_00969190;

// FUNCTION: STARFLEETOP 0x0050afe1
void tScrollText_Base::vfunction4( tFormatStr* format, char* tag, long param_3, float delay )
{
	if ( delay > 0.0f && !vfunction13( delay, tag, -1 ) )
		return;

	tString text;
	tStringTag stringTag( tag );
	format->mGenFormattedStr( text, stringTag.mGetString() );
	vfunction8( text.mWideStr(), param_3 );
}

// FUNCTION: STARFLEETOP 0x0050b07d
void tScrollText_Base::vfunction3( tFormatStr* format, char* group, long index, long param_4, float delay )
{
	if ( delay > 0.0f && !vfunction13( delay, group, index ) )
		return;

	tString text;
	tStringGroupTag groupTag( group );
	format->mGenFormattedStr( text, groupTag.mGetString( index ) );
	vfunction8( text.mWideStr(), param_4 );
}

// FUNCTION: STARFLEETOP 0x0050b11d
void tScrollText_Base::vfunction6( char* tag, long param_2, float delay )
{
	if ( delay > 0.0f && !vfunction13( delay, tag, -1 ) )
		return;

	tStringTag stringTag( tag );
	tString text( stringTag.mGetString() );
	vfunction8( text.mWideStr(), param_2 );
}

// FUNCTION: STARFLEETOP 0x0050b1a0
void tScrollText_Base::vfunction5( char* group, long index, long param_3, float delay )
{
	if ( delay > 0.0f && !vfunction13( delay, group, index ) )
		return;

	tStringGroupTag groupTag( group );
	tString text( groupTag.mGetString( index ) );
	vfunction8( text.mWideStr(), param_3 );
}

// HYPOTHESIS: the two text buffers and the time of the last text; they have no symbols.
extern char g_00969090[];
extern char g_00918738[];
extern double g_00850b68;
extern double g_0090bef0;
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x0050b227
bool tScrollText_Base::vfunction13( float delay, const char* text, int count )
{
	bool result = true;
	if ( count >= 0 )
		sprintf( g_00969090, "%s-%d", text, count );
	else
		strcpy( g_00969090, text );

	double now = g_0090bef0;
	if ( stricmp( g_00918738, g_00969090 ) != 0 || delay + g_00850b68 <= now )
	{
		g_00850b68 = now;
		strcpy( g_00918738, g_00969090 );
	}
	else
		result = false;
	return result;
}

// MATCH-ONLY: exists only to make this unit emit the destructor (in the header) and the vftable
// (0x0050b469, 0x0050b470); not a function of the original.
#pragma inline_depth( 0 )	// MATCH-ONLY: the call keeps the destructor's out-of-line copy
void fn_emit_0050b469( tScrollText_Base* text )
{
	text->tScrollText_Base::~tScrollText_Base();
}
#pragma inline_depth()
