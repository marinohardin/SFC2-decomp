// tObjBase.cpp: the class declaration only; the functions are written one at a time.

#include <string.h>
#include "unsorted/tObjBase.h"
#include "unsorted/tSurface.h"
#include "Tiger/tstring.h"

// FUNCTION: STARFLEETOP 0x0067cb70
tObjBase::tObjBase()
{
	field_5C = -1;
	field_0C = 0;
	field_08 = 0;
	field_04 = 0;
	field_10 = 0;
	field_14 = 0;
	field_20 = 0;
	field_2C = 0;
	field_28 = 0;
	field_24 = 0;
	field_30 = 0;
	field_3C.y = 0;
	field_3C.x = 0;
	field_34.mSet( 0, 0, 0, 0 );
	field_40 = field_40 & 0xffffffc1 | 1;
	field_44 = -1;
	field_48 = -1;
	field_4C = 0;
	field_54 = 0;
	field_58 = 0;
	field_50 = 0;
}

// FUNCTION: STARFLEETOP 0x0067cbf0
void tObjBase::vfunction32( const tRect *area )
{
	if ( field_0C )
		field_0C->vfunction32( area );
}

// FUNCTION: STARFLEETOP 0x0067cc10
void tObjBase::vfunction33( tRect *area )
{
	if ( field_40 & 1 )
	{
		area->fn_006985f0( &field_34 );
		for ( tVisObject *child = field_24; child; child = child->field_04 )
			child->vfunction33( area );
	}
}

// MATCH-ONLY: the original inlined this test; it has no address of its own.
inline bool fn_RectNotEmpty( const tRect *r )
{
	return r->left < r->right && r->top < r->bottom;
}

#include "unsorted/tCastMgr.h"

extern tCastMgr g_00c69100;

// FUNCTION: STARFLEETOP 0x0067cc50
int tVisObject::fn_0067cc50( int a )
{
	return g_00c69100.fn_00675f90( field_48, a );
}

// FUNCTION: STARFLEETOP 0x0067cc70
void tObjBase::vfunction9( int left, int top, int right, int bottom )
{
	if ( field_0C && fn_RectNotEmpty( &field_34 ) )
		field_0C->vfunction32( &field_34 );
	field_34 = tRect( left, top, right, bottom );
	if ( field_0C )
	{
		field_34 = field_0C->vfunction34( field_34 );
		if ( field_0C && fn_RectNotEmpty( &field_34 ) )
			field_0C->vfunction32( &field_34 );
	}
}

// FUNCTION: STARFLEETOP 0x0067cd50
void tObjBase::vfunction7( int x, int y )
{
	fn_0067cd70( x - field_3C.x, y - field_3C.y );
}

// FUNCTION: STARFLEETOP 0x0067cd70
void tObjBase::fn_0067cd70( int dx, int dy )
{
	if ( dx || dy )
	{
		if ( field_0C && !field_34.mIsEmpty() )
			field_0C->vfunction32( &field_34 );
		field_3C.x += (short)dx;
		field_3C.y += (short)dy;
		field_34.mOffset( dx, dy );
		for ( tVisObject *child = field_24; child; child = child->field_04 )
			child->fn_0067cd70( dx, dy );
		if ( field_0C && !field_34.mIsEmpty() )
			field_0C->vfunction32( &field_34 );
	}
}

// FUNCTION: STARFLEETOP 0x0067ce20
void tObjBase::vfunction18()
{
	if ( field_40 & 1 )
	{
		for ( tVisObject *child = field_24; child; child = child->field_04 )
			child->vfunction18();
		tVisObject *parent = field_0C;
		if ( parent && fn_RectNotEmpty( &field_34 ) )
			parent->vfunction32( &field_34 );
		field_40 &= 0xfffffffe;
		parent = field_0C;
		if ( parent && ( field_2C || parent->field_2C == this ) )
		{
			parent->fn_0067d310( this );
			field_2C = 0;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0067ce90
void tVisObject::fn_0067ce90()
{
	tVisObject *parent = field_0C;
	if ( parent && fn_RectNotEmpty( &field_34 ) )
		parent->vfunction32( &field_34 );
	field_40 |= 1;
	for ( tVisObject *child = field_24; child; child = child->field_04 )
		child->fn_0067ce90();
}

#include "unsorted/fn_00674980_Owner.h"






extern fn_00674980_Owner *g_00c690d0;

// FUNCTION: STARFLEETOP 0x0067cee0
void tObjBase::fn_0067cee0()
{
	field_40 |= 0x20;
	if ( field_0C )
		field_0C->vfunction6( this, 1 );
	if ( g_00c690d0 )
		g_00c690d0->fn_00674980( this );
}

// FUNCTION: STARFLEETOP 0x0067cf10
bool tObjBase::vfunction36( int x, int y )
{
	if ( field_34.left <= (short)x && field_34.top <= (short)y && field_34.right > (short)x && field_34.bottom > (short)y )
	{
		if ( field_4C )
		{
			if ( field_40 & 2 )
				return true;
			return fn_00696b40( field_4C, x - field_3C.x, y - field_3C.y );
		}
		return true;
	}

	return false;
}

// FUNCTION: STARFLEETOP 0x0067cf70
void tObjBase::fn_0067cf70( c_tObjBase_Field4C *shape, unsigned char visible )
{
	if ( field_0C && fn_RectNotEmpty( &field_34 ) )
		field_0C->vfunction32( &field_34 );
	if ( visible != 0 )
		field_40 |= 2;
	else
		field_40 &= 0xfffffffd;
	field_4C = shape;
	if ( shape != 0 )
	{
		field_34.left = field_3C.x - shape->field_04;
		field_34.top = field_3C.y - shape->field_06;
		field_34.right = shape->field_00 + field_34.left;
		field_34.bottom = shape->field_02 + field_34.top;
		if ( field_0C && fn_RectNotEmpty( &field_34 ) )
			field_0C->vfunction32( &field_34 );
	}
	else
	{
		field_34.left = 0;
		field_34.top = 0;
		field_34.right = 0;
		field_34.bottom = 0;
	}
}

// HYPOTHESIS: a colour; 0x004ab0f1 passes one from its table of races.
extern int g_00c692d4;

// FUNCTION: STARFLEETOP 0x0067d030
void fn_0067d030( int colour )
{
	g_00c692d4 = colour;
}

// HYPOTHESIS: returns the name of an asset's id.
tString fn_0067d950( int id );

// MATCH-ONLY: the original inlined this setter; it has no address of its own.
inline void fn_SetField50( tObjBase *object, int colour )
{
	object->field_50 = colour;
}

// FUNCTION: STARFLEETOP 0x0067d040
void tObjBase::vfunction8( const tRect *area )
{
	if ( field_5C == -1 )
	{
		tString name = fn_0067d950( field_48 );
		if ( strstr( name.mCharStr( 0 ), "VERTICALS_" ) || strstr( name.mCharStr( 0 ), "HORIZONTALS_" ) )
			field_5C = 1;
		else
			field_5C = 0;
	}
	if ( field_10 )
	{
		if ( field_4C && field_14 )
		{
			// HYPOTHESIS: the shape at +0x4c and the image 0x00675280 takes are one type in the original.
			if ( field_50 )
				field_14->fn_00675280( (c_tScrollBar_FieldA8 *)field_4C, field_3C.x, field_3C.y, area, field_50, 0 );
			else
				field_14->fn_00675280( (c_tScrollBar_FieldA8 *)field_4C, field_3C.x, field_3C.y, area, 0, 1 );
		}
		for ( tVisObject *child = field_28; child; child = child->field_08 )
		{
			if ( child->field_40 & 1 )
			{
				if ( child == field_28 && field_5C == 1 )
				{
					fn_SetField50( child, g_00c692d4 );
					child->vfunction8( area );
				}
				else
				{
					fn_SetField50( child, 0 );
					child->vfunction8( area );
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0067d160
void tObjBase::vfunction30()
{
	field_18 = field_24;
	field_1C &= 0xfffffffe;
	while ( field_18 )
	{
		if ( field_18->field_40 & 8 )
		{
			if ( field_18->field_58 )
				field_18->field_58( field_18 );
			field_18->vfunction30();
		}
		if ( field_1C & 1 )
			field_1C &= 0xfffffffe;
		else
			field_18 = field_18->field_04;
	}
	field_18 = 0;
}

// FUNCTION: STARFLEETOP 0x0067d1c0
bool tObjBase::vfunction31( c_tListBox_Base_Event *event )
{
	if ( field_54 && field_54( event, this ) )
		return true;
	if ( event->field_00 >= 1 && event->field_00 <= 7 && field_2C )
	{
		if ( field_2C->field_54 && field_2C->field_54( event, field_2C ) )
			return true;
		if ( field_2C->vfunction31( event ) )
			return true;
		int x = event->field_04;
		int y = event->field_08;
		for ( tVisObject *child = field_24; child; child = child->field_04 )
		{
			if ( ( child->field_40 & 1 ) && ( child->field_40 & 4 )
				&& ( ( child->field_40 & 0x10 ) || child->vfunction36( x, y ) ) )
			{
				if ( child->field_54 && child->field_54( event, child ) )
					return true;
				if ( child->vfunction31( event ) )
					return true;
			}
		}
		return false;
	}
	for ( tVisObject *child = field_24; child; child = child->field_04 )
	{
		if ( child->field_54 && child->field_54( event, child ) )
			return true;
		if ( child->vfunction31( event ) )
			return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0067d2d0
bool tVisObject::fn_0067d2d0( tVisObject *object )
{
	if ( field_2C != 0 )
		return false;
	if ( field_0C != 0 )
	{
		if ( field_0C->fn_0067d2d0( this ) )
		{
			field_2C = object;
			return true;
		}
		return false;
	}
	field_2C = object;
	return true;
}

// FUNCTION: STARFLEETOP 0x0067d310
bool tObjBase::fn_0067d310( tObjBase *child )
{
	if ( field_2C != child || field_2C == 0 )
		return false;
	if ( field_0C == 0 || field_0C->fn_0067d310( this ) )
	{
		field_2C = 0;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0067d350
bool tObjBase::vfunction2( tObjBase *a )
{
	if ( field_30 != 0 )
	{
		if ( vfunction3() )
		{
			if ( a != this )
				field_30 = a;
			return true;
		}
	}
	else if ( field_0C != 0 )
	{
		if ( field_0C->vfunction2( this ) )
		{
			if ( a != this )
				field_30 = a;
			return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0067d3a0
bool tObjBase::vfunction3()
{
	if ( field_30 != 0 )
	{
		if ( field_30->vfunction3() )
		{
			field_30 = 0;
			return true;
		}
		return false;
	}
	vfunction13();
	if ( field_0C != 0 )
	{
		tRect *r = &field_34;
		if ( r->left < r->right && r->top < r->bottom )
			field_0C->vfunction32( r );
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x0067d400
void tObjBase::vfunction15( bool a )
{
	tVisObject *child = field_24;
	char flag = a;
	tVisObject *parent;
	if ( flag == 1 && ( parent = field_0C ) != 0 && ( field_2C != 0 || parent->field_2C == this ) )
	{
		parent->fn_0067d310( this );
		field_2C = 0;
	}
	for ( ; child != 0; child = child->field_04 )
		child->vfunction15( a );
}

// FUNCTION: STARFLEETOP 0x0067d450
void tObjBase::vfunction35( c_tObjBase_Field10 *target )
{
	if ( field_10 != target )
	{
		tVisObject *child = field_24;
		field_10 = target;
		for ( ; child != 0; child = child->field_04 )
			child->vfunction35( target );
		if ( field_10 != 0 )
			field_14 = *(tSurface **)( (char *)field_10 + 0x14 );
		else
			field_14 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0067d4a0
void tObjBase::fn_0067d4a0( tSurface *surface )
{
	if ( field_14 != surface )
	{
		tVisObject *child = field_24;
		field_14 = surface;
		for ( ; child != 0; child = child->field_04 )
			child->fn_0067d4a0( surface );
	}
}

// FUNCTION: STARFLEETOP 0x0067d4d0
tObjBase *tObjBase::vfunction5( tObjBase *child )
{
	tVisObject *c = (tVisObject *)child;
	int key = c->field_44;
	bool ordered = key != -1;
	if ( c != 0 )
	{
		tVisObject *p;
		tVisObject *last;
		tVisObject *prev;
		if ( !ordered || ( p = field_24 ) == 0 || !ordered )
		{
			tVisObject *old = field_24;
			field_24 = c;
			c->field_08 = 0;
			c->field_04 = old;
			if ( old != 0 )
				old->field_08 = c;
			else
				field_28 = c;
		}
		else
		{
			for ( ; p != 0; p = p->field_04 )
			{
				if ( p->field_44 >= key )
				{
					if ( p != 0 )
					{
						prev = p->field_08;
						c->field_04 = p;
						c->field_08 = prev;
						p->field_08 = c;
						if ( p == field_24 )
							field_24 = c;
						else if ( prev != 0 )
							prev->field_04 = c;
						goto linked;
					}
					break;
				}
			}
			last = field_28;
			field_28 = c;
			c->field_08 = last;
			c->field_04 = 0;
			if ( last != 0 )
				last->field_04 = c;
		}
linked:
		field_20++;
		c->field_0C = (tVisObject *)this;
		c->vfunction35( field_10 );
		c->fn_0067ce90();
		if ( c->field_40 & 8 )
			vfunction1( 1 );
	}
	return child;
}

// FUNCTION: STARFLEETOP 0x0067d590
tObjBase *tObjBase::vfunction6( tObjBase *child, char flag )
{
	tVisObject *c = (tVisObject *)child;
	if ( child == field_30 )
	{
		c->vfunction3();
		field_30 = 0;
	}
	if ( c != 0 && c->field_0C == (tVisObject *)this )
	{
		if ( flag != 0 )
			c->vfunction18();
		tVisObject *prev = c->field_08;
		tVisObject *next = c->field_04;
		if ( prev == 0 )
		{
			field_24 = next;
			if ( next != 0 )
				next->field_08 = 0;
			else
				field_28 = 0;
		}
		else
		{
			prev->field_04 = next;
			if ( next != 0 )
				next->field_08 = prev;
			else
				field_28 = prev;
		}
		if ( field_2C == c )
		{
			tVisObject *q = field_0C;
			if ( q != 0 )
				q->fn_0067d310( this );
			field_2C = 0;
		}
		if ( field_20 != 0 )
			field_20--;
		tVisObject *p = field_0C;
		if ( p != 0 && p->field_18 == c )
		{
			p->field_1C |= 1;
			field_0C->field_18 = c->field_04;
		}
		c->field_40 &= ~1;
		c->field_08 = 0;
		c->field_04 = 0;
		c->field_0C = 0;
		c->vfunction35( 0 );
	}
	return child;
}
