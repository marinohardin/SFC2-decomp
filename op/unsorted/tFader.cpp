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

extern int g_00883e58;
extern int g_00c69848;
extern int g_00c6984c;
extern int g_00c69850;	// HYPOTHESIS: the milliseconds left for the dissolve (0x00694c30)
extern double g_00c69840;	// HYPOTHESIS: the clock's time at the last step, in microseconds

// The class is in unsorted/tFader.h.
#include "unsorted/tFader.h"

void *fn_00695150( int zero, int size );
unsigned int fn_00698e90();
void fn_00698eb0( unsigned int range );
unsigned int fn_00698ee0();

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
int tFader::fn_00694790()
{
	if ( !field_6C )
		return 3;

	field_A0 = field_8C;
	if ( field_A8.fn_00699560() != 7 )
	{
		tPoint *points = (tPoint *)fn_00695150( 0, field_A8.fn_00699620() * sizeof( tPoint ) );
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
		int status = field_A8.fn_00699440( field_84, field_88, &remaining, points );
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
int tFader::fn_00694880()
{
	// The bucket's accessor of +0x4 has the same bytes as the thread event's conversion (0x0070e520).
	if ( !( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() && !field_A4 )
		field_104 = true;
	if ( field_A4 )
	{
		int status = fn_00694790();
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
		fn_00694880();
	}
}

// FUNCTION: STARFLEETOP 0x00694910
int tFader::fn_00694910( tPoint point, int *offset )
{
	if ( !field_100 )
		fn_00694e00();

	int x = field_90 + point.x;
	int y = field_92 + point.y;
	if ( x >= 0 && x < g_00c69848 && y >= 0 && y < g_00c6984c )
	{
		*offset = field_FC * y + x;
		return 5;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00694980
int tFader::fn_00694980( tPoint point )
{
	if ( point.y >= field_88 || point.x >= field_84 )
		return 1;

	unsigned short *pixel = field_9C + point.y * field_84 + point.x;
	int offset;
	if ( fn_00694910( point, &offset ) == 5 )
		field_94[offset] = *pixel;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694a00
int tFader::fn_00694a00()
{
	int steps = g_00883e58;
	field_A8.fn_006994b0( 1 );
	fn_00698eb0( field_8C );
	while ( steps-- > 0 )
	{
		unsigned int index = fn_00698ee0();
		if ( (int)index < field_8C )
		{
			tPoint point;
			point.x = index % field_84;
			point.y = ( index - point.x ) / field_84;
			int status = fn_00694980( point );
			if ( status != 5 )
				return status;
			--field_A0;
		}
		if ( !field_A0 )
		{
			field_A8.fn_006994b0( 0 );
			if ( field_60 )
				field_60( field_64, field_68 );
			break;
		}
	}
	return 5;
}

// HYPOTHESIS: the original keeps this in ebx and the index in edi; here the two are swapped, and
// the first test sits one instruction later. Everything else is the same.
// FUNCTION: STARFLEETOP 0x00694ac0
int tFader::fn_00694ac0()
{
	int steps = g_00883e58;
	while ( steps-- )
	{
		// The bucket's point count, through the same accessor as in 0x00694880.
		if ( (int)( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() <= 0 )
			break;
		unsigned int random = fn_00698e90();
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
			field_A8.fn_006994b0( 0 );
			return 5;
		}

		tPoint point;
		point = field_A8.fn_006995e0( index );
		int status = fn_00694980( point );
		if ( status != 5 )
			return status;
		if ( field_A0 )
		{
			field_A8.fn_00699570( index );
			--field_A0;
		}
		else
		{
			field_A8.fn_006994c0();
			tPoint last = field_A8.fn_006995e0( (unsigned int)( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() );
			field_A8.fn_006995b0( index, last );
			if ( !( (tThreadEvent *)&field_A8 )->operator tThreadEvent::tHandle() )
			{
				if ( field_60 )
					field_60( field_64, field_68 );
				return 5;
			}
		}
	}
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694c30
int tFader::fn_00694c30()
{
	if ( g_00c69850 )
	{
		double now = aClockPart->mGetMicroseconds();
		int elapsed;
		if ( field_A0 == field_8C )
			elapsed = 66;
		else
		{
			elapsed = (int)( ( now - g_00c69840 ) * 0.001 );
			g_00c69850 -= elapsed;
		}
		int frames = g_00c69850 / elapsed;
		if ( field_A0 > 0 && frames > 0 )
		{
			g_00883e58 = field_A0 / frames;
			g_00c69840 = now;
		}
		else
			g_00c69840 = 0;
	}
	if ( field_A8.fn_00699560() == 7 )
		return fn_00694a00();
	return fn_00694ac0();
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
			fn_00694e00();
		if ( fn_00694c30() != 5 && !g_00c69414 )
		{
			const char *message = "error during dissolve\n";
			( (fn_006c9980_Message)LogThreadEvent )( message );
			g_00c693a0.mSay( message );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00694e00
int tFader::fn_00694e00()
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
	g_00c69848 = field_F4;
	g_00c6984c = field_F0;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694e90
int tFader::fn_00694e90( int value )
{
	g_00883e58 = value;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694eb0
int tFader::fn_00694eb0( int value )
{
	g_00c69850 = value;
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694ed0
int tFader::fn_00694ed0( unsigned int count )
{
	if ( !field_6C )
		return 3;
	if ( !field_104 )
		return 2;
	if ( (int)count <= field_8C && count > 0 )
	{
		field_A8.fn_006994d0( count );
		return 5;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00694f20
int tFader::fn_00694f20( int mode )
{
	if ( !field_6C )
		return 3;
	if ( !field_104 )
		return 2;
	field_A8.fn_006994f0( mode );
	return 5;
}

// FUNCTION: STARFLEETOP 0x00694f60
int tFader::fn_00694f60( int mode )
{
	if ( !field_104 )
		return 2;
	if ( !field_6C )
		return 3;

	int status = fn_00694f20( mode );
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
int tFader::fn_00694fb0( void (*first)(int, int), int second, int third, int mode )
{
	int status = fn_00694f20( mode );
	if ( status == 5 )
	{
		field_60 = first;
		field_64 = second;
		field_68 = third;
		status = fn_00694f60( field_A8.fn_00699560() );
	}
	return status;
}

// FUNCTION: STARFLEETOP 0x00694ff0
int tFader::fn_00694ff0( short x, short y )
{
	if ( !field_6C )
		return 3;
	if ( !field_104 )
		return 2;
	field_90 = x;
	field_92 = y;
	fn_00694610();
	return 5;
}

// FUNCTION: STARFLEETOP 0x00695040
void tFader::fn_00695040()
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
	field_A8.fn_00699630();
	fn_00695040();
}
