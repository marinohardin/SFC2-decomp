// Unit:      unsorted/tDropItem.cpp
// Functions: 0x004c1ef5 to 0x004c2190, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDropItem.h"
#include "unsorted/tDropList.h"
#include "unsorted/fn_0046b742_Owner.h"
#include "unsorted/fn_004b550b_owner.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tScrollBar.h"
#include "unsorted/tSurface.h"

// MATCH-ONLY: the destructor expands tButton's (0x004c1847), which unsorted/tButton.cpp defines.
inline tButton::~tButton()
{
}

// FUNCTION: STARFLEETOP 0x004c1ef5
tDropItem::tDropItem( tPoint pt, fn_004c229e_owner *measure, const tString *text, int index, void *image0,
		void *image6, void *image5, void *image4, tDropList *list, int width )
{
	field_3C = pt;
	field_114 = index;
	field_110 = list;
	field_17c = g_00c69100.fn_00677380( (int)image0 );
	field_180 = g_00c69100.fn_00677380( (int)image6 );
	field_184 = g_00c69100.fn_00677380( (int)image5 );
	field_188 = g_00c69100.fn_00677380( (int)image4 );
	field_180->field_04 = field_17c->field_04 - 1;
	field_184->field_04 = field_180->field_04;
	field_188->field_04 = field_180->field_04;
	field_154 = *text;

	int count = 1;
	int ends = field_180->field_00 + field_188->field_00;
	short middle = field_184->field_00;
	int total = ends + middle;
	if ( total < width && middle != 0 )
	{
		count = ( width - ends ) / middle + 1;
		total = middle * count + ends;
	}
	field_18c = count;
	field_34.left = field_3C.x - field_180->field_04;
	field_34.top = field_3C.y - field_180->field_06;
	field_34.right = field_34.left + total;
	field_34.bottom = field_34.top + field_180->field_02;
	g_00c690d0->vfunction5( this );
	// HYPOTHESIS: 0x004c229e takes the object to copy from; its parameter is declared an int.
	( (fn_004c229e_owner &)field_190 ).fn_004c229e( (int)measure );
}

// HYPOTHESIS: the class is not known; only its destructor's two callees are.
class fn_004c2095_object
{
public:
	~fn_004c2095_object();

	fn_004c2095_member m_00;
};

// MATCH-ONLY: the callee takes the object in ecx and nothing on the stack, as tFx_Base calls it.
typedef void (*fn_005d80e0_NoArg)();

// FUNCTION: STARFLEETOP 0x004c2095
fn_004c2095_object::~fn_004c2095_object()
{
	((fn_005d80e0_NoArg)fn_005d80e0)();
}

// MATCH-ONLY: the same call with the object loaded into ecx, as the original expands it below.
typedef void (__fastcall *fn_005d80e0_Ecx)( void * );

inline fn_004c2095_twin::~fn_004c2095_twin()
{
	((fn_005d80e0_Ecx)fn_005d80e0)( this );
}

// FUNCTION: STARFLEETOP 0x004c20c4
// FUNCTION: STARFLEETOP 0x004c20e0
tDropItem::~tDropItem()
{
	g_00c690d0->vfunction6( this, true );
}

// FUNCTION: STARFLEETOP 0x004c217c
void tDropItem::vfunction43( tPoint pt )
{
	field_110->fn_004c1dcb( field_114 );
}

// FUNCTION: STARFLEETOP 0x004c2190
void tDropItem::vfunction8( const tRect *area )
{
	if ( field_180 && field_184 && field_188 )
	{
		field_14->fn_00675280( field_180, field_3C.x, field_3C.y, area, 0, 1 );
		int x = field_180->field_00;
		for ( int i = 0; i < field_18c; i++ )
		{
			field_14->fn_00675280( field_184, field_3C.x + x, field_3C.y, area, 0, 1 );
			x += field_184->field_00;
		}
		field_14->fn_00675280( field_188, field_3C.x + x, field_3C.y, area, 0, 1 );
	}
	field_190.fn_004c230c( field_14, area, &field_34, &field_154 );
}
