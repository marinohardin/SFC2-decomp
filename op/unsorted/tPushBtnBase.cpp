// tPushBtnBase.cpp

#include "unsorted/tPushBtnBase.h"
#include "unsorted/tValueBase.h"

#include "unsorted/tControl.h"
// The class is in unsorted/tControl.h; empty lines keep the line numbers. tControl sits
// between tVisObject and tButton in the original; tValueBtn.h declares tButton on tVisObject
// for now, so the calls below cast through tVisObject.







// HYPOTHESIS: 0x0067f830 is a free cdecl function called when the string at +0xe4 contains '.'.
class c_00c692fc_Object *fn_0067f830( tVisObject *object, const char *name, tVisObject *frame, const int *a, const int *b );

// HYPOTHESIS: the global object at 0x00c690d0; 0x00674250 takes the id at +0x10c.
class c_tPushBtnBase_00674250_Owner
{
public:
	void fn_00674250( int param_1 );
};
extern c_tPushBtnBase_00674250_Owner *g_00c690d0;

#include "unsorted/tUIActionBase.h"
// The class is in unsorted/tUIActionBase.h; empty lines keep the line numbers.





#include "unsorted/tActionBase.h"
// The notifier the button follows is called through tActionBase's slot 1.






// FUNCTION: STARFLEETOP 0x00686640
void tPushBtnBase::vfunction43( tPoint pt )
{
	( (tMachine *)&field_74 )->fn_0067f090( (tVisGroup *)this, 2, 0 );

	tString *str = (tString *)( (unsigned char *)this + 0xe4 );
	unsigned int dot = (unsigned int)str->find( '.' );
	if ( dot < (unsigned int)str->mStrLen() )
	{
		fn_0067f830( this, str->mCharStr(), 0, 0, 0 );
	}
	else
	{
		int id = *(int *)( (unsigned char *)this + 0x10c );
		if ( id != 0 && g_00c690d0 != 0 )
		{
			g_00c690d0->fn_00674250( id );
		}
	}

	tNotifier *action = *(tNotifier **)( (unsigned char *)this + 0x114 );
	if ( dynamic_cast< tUIActionBase * >( action ) == 0 )
	{
		unsigned char *sub = (unsigned char *)this + 0x110;
		tNotifier *target = *(tNotifier **)( sub + 4 );
		if ( target != 0 )
		{
			( (tActionBase *)target )->vfunction2( sub, 1 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006866f0
void tPushBtnBase::vfunction44( tPoint pt )
{
	*(int *)( (unsigned char *)this + 0x70 ) = 1;
	( (tControl *)(tVisObject *)this )->fn_00685ee0( pt );
}

// FUNCTION: STARFLEETOP 0x00686720
void tPushBtnBase::vfunction45( tPoint pt )
{
	*(int *)( (unsigned char *)this + 0x70 ) = 0;
	( (tControl *)(tVisObject *)this )->fn_00685f10( pt );
}

// FUNCTION: STARFLEETOP 0x00686750
void tPushBtnBase::vfunction47()
{
	if ( *( (unsigned char *)this + 0xe0 ) & 2 )
	{
		*(int *)( (unsigned char *)this + 0x70 ) = 1;
	}
	( (tControl *)(tVisObject *)this )->fn_00685f40();
}

// FUNCTION: STARFLEETOP 0x00686770
void tPushBtnBase::vfunction39()
{
	*(int *)( (unsigned char *)this + 0x70 ) = 0;
	( (tControl *)(tVisObject *)this )->fn_00685f80();
}

// FUNCTION: STARFLEETOP 0x00686780
void tPushBtnBase::fn_00686780( int a )
{
	switch ( a )
	{
	case 1:
	case 3:
		{
			unsigned char *sub = *(unsigned char **)( (unsigned char *)this + 4 );
			if ( *(short *)( sub + 0x18 ) == 0 )
			{
				( (tPushBtnBase *)( (unsigned char *)this - 0x110 ) )->vfunction15( false );
			}
		}
		break;
	}
}

#define c_00684c00_from_words 1	// MATCH-ONLY: see c_00684c00.h
#include "unsorted/c_00684c00.h"

// HYPOTHESIS: the table of words at 0x008833d4; its name is not known.
extern const unsigned int g_008833d4[ 4 ][ 3 ];

// FUNCTION: STARFLEETOP 0x006867c0
c_00684c00 g_00c69308( &g_008833d4[ 0 ][ 0 ] );
