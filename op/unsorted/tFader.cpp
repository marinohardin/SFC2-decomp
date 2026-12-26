#include "unsorted/tVisObject.h"
#include "unsorted/tSurface.h"
#include "unsorted/tBucket.h"
#include "unsorted/tApplication.h"
#include "Tiger/tsay.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

extern int g_00883e58;
extern int g_00c69848;
extern int g_00c6984c;
extern int g_00c69850;

// RTTI names tFader at 0x00883e60. The constructor at 0x006946e0 calls tObjBase's
// constructor and installs tFader's vftable, 0x007b8a84. The caller at 0x00674529
// allocates 0x108 bytes and uses the resulting object as the receiver of these methods.
class tFader : public tObjBase
{
public:
	tFader();
	virtual ~tFader();
	virtual void vfunction8( const tRect *area );	// 0x00694d60: one step of the dissolve
	int fn_00694c30(); // HYPOTHESIS: no stack arguments and a status in EAX, 5 when it went well.
	int fn_00694610(); // HYPOTHESIS: no stack arguments and a status value of 5 in EAX.
	int fn_00694910( tPoint point, int *offset );
	int fn_00694980( tPoint point );
	int fn_00694e00(); // HYPOTHESIS: member call with no stack arguments. The callee returns 5 in EAX.
	int fn_00694e90( int value );
	int fn_00694eb0( int value );
	int fn_00694f20( int mode );
	int fn_00694f60( int mode );
	int fn_00694ff0( short x, short y );
	void fn_00695040();
	void fn_00694880();
	void fn_006948c0();

	void (*field_60)(int, int);
	unsigned char padding_64[0x6c - 0x64];
	bool field_6C;
	unsigned char padding_6D[0x84 - 0x6d];
	int field_84;
	int field_88;
	unsigned char padding_8C[0x90 - 0x8c];
	short field_90;
	short field_92;
	unsigned short *field_94;
	unsigned char padding_98[4];
	unsigned short *field_9C;
	unsigned char padding_A0[0xa8 - 0xa0];
	tBucket field_A8;
	int field_F0;
	int field_F4;
	int field_F8;
	int field_FC;
	unsigned short *field_100;
	bool field_104;
};

typedef char tFader_size_check[ sizeof( tFader ) == 0x108 ? 1 : -1 ];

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
