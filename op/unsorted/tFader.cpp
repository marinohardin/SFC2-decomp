#include "unsorted/tVisObject.h"
#include "unsorted/tSurface.h"
#include "unsorted/tBucket.h"
#include "unsorted/tApplication.h"
#include "Tiger/tsay.h"
#include "Tiger/tclock.h"
#include "Common/Thread/ThreadEvent.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

extern int dc_g_faderPixelsPerStep;	// 0x00883e58
extern int dc_g_faderSurfaceWidth;	// 0x00c69848
extern int dc_g_faderSurfaceHeight;	// 0x00c6984c
extern int dc_g_faderTimeLeft;	// 0x00c69850; HYPOTHESIS: the milliseconds left for the dissolve (0x00694c30)
extern double dc_g_faderLastStepTime;	// 0x00c69840; HYPOTHESIS: the clock's time at the last step, in microseconds

// The class is in unsorted/tFader.h.
#include "unsorted/tFader.h"

void *fn_00695150( int zero, int size );
unsigned int dc_StepShiftRegister19();
void dc_SetShiftRegisterRange( unsigned int range );
unsigned int dc_StepShiftRegister();

// FUNCTION: STARFLEETOP 0x006946e0
tFader::tFader()
{
	field_40 &= ~8;
	field_F0 = 0;
	field_F4 = 0;
	field_FC = 0;
	field_100 = 0;
	field_90 = 0;
	field_92 = 0;
	field_6C = false;
	field_104 = true;
	field_60 = 0;
}

// FUNCTION: STARFLEETOP 0x00694790
int tFader::dc_InitializeBucket()
{
	if ( !field_6C )
		return 3;

	field_A0 = field_8C;
	if ( field_A8.dc_GetPointOrder() != 7 )
	{
		tPoint *points = (tPoint *)fn_00695150( 0, field_A8.dc_GetCapacity() * sizeof( tPoint ) );
		if ( !points )
		{
			if ( !g_00c69414 )
			{
				const char *message = "error during memory allocation\n";
				( (fn_006c9980_Message)LogThreadEvent )( message );
				g_00c693a0.mSay( message );
			}
			return 0;
		}

		int remaining = field_A0;
		int status = field_A8.dc_Initialize( field_84, field_88, &remaining, points );
		if ( status != 2 )
		{
			if ( !g_00c69414 )
			{
				const char *message = "error during bucket initialization\n";
				( (fn_006c9980_Message)LogThreadEvent )( message );
				g_00c693a0.mSay( message );
			}
			return status;
		}
	}
	field_A4 = false;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694880
int tFader::dc_FinishDissolveOrInitializeBucket()
{
	// The bucket's accessor of +0x4 has the same bytes as the thread event's conversion (0x0070e520).
	if ( !( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() && !field_A4 )
		field_104 = true;
	if ( field_A4 )
	{
		int status = dc_InitializeBucket();
		if ( status != 5 )
			return status;
	}
	return 5;
}

// FUNCTION: STARFLEETOP 0x006948c0
void tFader::fn_006948c0()
{
	if ( !field_104 && ( (tApplication *)this )->fn_00637810() )
	{
		if ( field_0C )
		{
			const tRect *area = &field_34;
			if ( area->left < area->right && area->top < area->bottom )
				field_0C->vfunction32( area );
		}
		dc_FinishDissolveOrInitializeBucket();
	}
}

// FUNCTION: STARFLEETOP 0x00694910
int tFader::dc_GetSurfaceOffset( tPoint point, int *offset )
{
	if ( !field_100 )
		dc_ReadSurfaceInfo();

	int x = field_90 + point.x;
	int y = field_92 + point.y;
	if ( x >= 0 && x < dc_g_faderSurfaceWidth && y >= 0 && y < dc_g_faderSurfaceHeight )
	{
		*offset = field_FC * y + x;
		return 5;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00694980
int tFader::dc_CopyPixel( tPoint point )
{
	if ( point.y >= field_88 || point.x >= field_84 )
		return 1;

	unsigned short *pixel = field_9C + point.y * field_84 + point.x;
	int offset;
	if ( dc_GetSurfaceOffset( point, &offset ) == 5 )
		field_94[offset] = *pixel;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694a00
int tFader::dc_DissolveByShiftRegister()	// for point order 7
{
	int steps = dc_g_faderPixelsPerStep;
	field_A8.dc_SetPointCount( 1 );
	dc_SetShiftRegisterRange( field_8C );
	while ( steps-- > 0 )
	{
		unsigned int index = dc_StepShiftRegister();
		if ( (int)index < field_8C )
		{
			tPoint point;
			point.x = index % field_84;
			point.y = ( index - point.x ) / field_84;
			int status = dc_CopyPixel( point );
			if ( status != 5 )
				return status;
			--field_A0;
		}
		if ( !field_A0 )
		{
			field_A8.dc_SetPointCount( 0 );
			if ( field_60 )
				field_60( field_64, field_68 );
			break;
		}
	}
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694ac0
int tFader::dc_DissolveFromBucket()	// for point orders 0 to 6
{
	int steps = dc_g_faderPixelsPerStep;
	while ( steps-- )
	{
		// The bucket's point count, through the same accessor as in 0x00694880.
		if ( (int)( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() <= 0 )
			break;
		unsigned int random = dc_StepShiftRegister19();
		int index = random % (unsigned int)( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle();
		if ( index >= (int)( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() )
		{
			if ( !g_00c69414 )
			{
				const char *message = "fader.cpp: index into fBucket too large\n";
				( (fn_006c9980_Message)LogThreadEvent )( message );
				g_00c693a0.mSay( message );
			}
			field_A0 = 0;
			field_A8.dc_SetPointCount( 0 );
			break;
		}

		tPoint point;
		point = field_A8.dc_GetPoint( index );
		int status = dc_CopyPixel( point );
		if ( status != 5 )
			return status;
		if ( field_A0 )
		{
			field_A8.dc_ReplacePoint( index );
			--field_A0;
		}
		else
		{
			field_A8.dc_RemoveLastPoint();
			tPoint last = field_A8.dc_GetPoint( (unsigned int)( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() );
			field_A8.dc_SetPoint( index, last );
			if ( !( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() )
			{
				if ( field_60 )
					field_60( field_64, field_68 );
				break;
			}
		}
	}
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694c30
int tFader::dc_StepDissolve()
{
	if ( dc_g_faderTimeLeft )
	{
		double now = aClockPart->mGetMicroseconds();
		int elapsed;
		if ( field_A0 == field_8C )
			elapsed = 66;
		else
		{
			elapsed = (int)( ( now - dc_g_faderLastStepTime ) * 0.001 );
			dc_g_faderTimeLeft -= elapsed;
		}
		int frames = dc_g_faderTimeLeft / elapsed;
		if ( field_A0 > 0 && frames > 0 )
		{
			dc_g_faderPixelsPerStep = field_A0 / frames;
			dc_g_faderLastStepTime = now;
		}
		else
			dc_g_faderLastStepTime = 0;
	}
	if ( field_A8.dc_GetPointOrder() == 7 )
		return dc_DissolveByShiftRegister();
	return dc_DissolveFromBucket();
}

// FUNCTION: STARFLEETOP 0x00694d60
void tFader::vfunction8( const tRect *area )
{
	if ( field_104 )
		return;
	if ( !field_6C )
	{
		if ( !g_00c69414 )
		{
			const char *message = "fader not initialized !!";
			( (fn_006c9980_Message)LogThreadEvent )( message );
			g_00c693a0.mSay( message );
		}
		return;
	}
	// The surface at +0x60, as in 0x00694e00.
	if ( field_10 && *(tSurface **)( (char *)field_10 + 0x60 ) )
	{
		if ( !field_100 )
			dc_ReadSurfaceInfo();
		if ( dc_StepDissolve() != 5 && !g_00c69414 )
		{
			const char *message = "error during dissolve\n";
			( (fn_006c9980_Message)LogThreadEvent )( message );
			g_00c693a0.mSay( message );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00694e00
int tFader::dc_ReadSurfaceInfo()
{
	// 0x00693900 stores the tStageBase surface at +0x60; 0x00693906 sets its target to itself.
	tSurface *surface = *(tSurface **)( (char *)field_10 + 0x60 );
	field_F0 = surface->field_64.mHeight();
	field_F4 = surface->field_64.mWidth();
	field_FC = surface->field_70;
	field_F8 = field_FC * field_F0;
	field_100 = (unsigned short *)surface->field_60;
	field_94 = field_100;
	field_FC /= 2;
	dc_g_faderSurfaceWidth = field_F4;
	dc_g_faderSurfaceHeight = field_F0;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694e90
int tFader::dc_SetPixelsPerStep( int count )
{
	dc_g_faderPixelsPerStep = count;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694eb0
int tFader::dc_SetDissolveTime( int milliseconds )
{
	dc_g_faderTimeLeft = milliseconds;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694ed0
int tFader::dc_SetBucketSize( unsigned int count )
{
	if ( !field_6C )
		return 3;
	if ( !field_104 )
		return 2;
	if ( (int)count <= field_8C && count > 0 )
	{
		field_A8.dc_SetCapacity( count );
		return 5;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00694f20
int tFader::dc_SetDissolveOrder( int order )
{
	if ( !field_6C )
		return 3;
	if ( !field_104 )
		return 2;
	field_A8.dc_SetPointOrder( order );
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694f60
int tFader::dc_StartDissolve( int order )
{
	if ( !field_104 )
		return 2;
	if ( !field_6C )
		return 3;

	int status = dc_SetDissolveOrder( order );
	if ( status == 5 )
	{
		int flags = field_40;
		field_104 = false;
		field_40 = flags | 8;
		return 5;
	}
	return status;
}

// FUNCTION: STARFLEETOP 0x00694fb0
int tFader::dc_StartDissolveWithCallback( void (*callback)(int, int), int firstArgument, int secondArgument, int order )
{
	int status = dc_SetDissolveOrder( order );
	if ( status == 5 )
	{
		field_60 = callback;
		field_64 = firstArgument;
		field_68 = secondArgument;
		status = dc_StartDissolve( field_A8.dc_GetPointOrder() );
	}
	return status;
}

// FUNCTION: STARFLEETOP 0x00694ff0
int tFader::dc_SetPicturePosition( int x, int y )
{
	if ( !field_6C )
		return 3;
	if ( !field_104 )
		return 2;
	field_90 = x;
	field_92 = y;
	dc_UpdateRect();
	return 5;
}

// FUNCTION: STARFLEETOP 0x00695040
void tFader::dc_Reset()
{
	field_104 = true;
	field_40 &= ~8;
	field_F0 = 0;
	field_F4 = 0;
	field_FC = 0;
	field_100 = 0;
	field_90 = 0;
	field_92 = 0;
	field_6C = false;
	field_60 = 0;
}

// FUNCTION: STARFLEETOP 0x00694770
// FUNCTION: STARFLEETOP 0x00695080
tFader::~tFader()
{
	field_A8.dc_FreePoints();
	dc_Reset();
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00695110
void fn_00695110()
{
	atexit( fn_004bd431 );
}
