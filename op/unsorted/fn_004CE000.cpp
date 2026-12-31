#define tvectormath_destructor
#include "unsorted/tShipUI.h"







// FUNCTION: STARFLEETOP 0x004ce194
int tShipUI::fn_004ce194(int index)
{
    if (index >= 0 && index < 54)
        return m_1028[index];
    return 0;
}

#include <stdlib.h>
#include "Tiger/tstring.h"
#include "unsorted/fn_004ce28c_Text.h"
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004ce1c4
void fn_004ce1c4()
{
	atexit( fn_004bd431 );
}

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
// HYPOTHESIS: makes a 16-bit character lower case.
unsigned short fn_0073996d( unsigned short c );

// HYPOTHESIS: copies a command's argument, the text between two colons, as 8-bit characters; false
// when there is none or a character does not fit.
// FUNCTION: STARFLEETOP 0x004ce1d0
bool fn_004ce28c_Text::fn_004ce1d0( char *dest, int size )
{
	if( field_88 >= field_04 )
		return false;
	if( field_00[ field_88 ] != ':' )
	{
		while( field_88 < field_04 )
		{
			unsigned short c = field_00[ field_88 ];
			if( c == ':' )
			{
				field_88++;
				break;
			}
			if( c == '~' )
				break;
			field_88++;
		}
		return false;
	}

	field_88++;
	int last = size - 1;
	bool wide = false;
	int i = 0;
	while( field_88 < field_04 && i < last )
	{
		unsigned short c = field_00[ field_88 ];
		unsigned int code = c;
		if( code == 0 )
			break;
		if( c == ':' )
		{
			field_88++;
			break;
		}
		if( c == '~' )
			break;
		dest[ i ] = (char)code;
		if( code > 0xff )
			wide = true;
		field_88++;
		i++;
	}
	dest[ i ] = 0;
	return !wide;
}

// FUNCTION: STARFLEETOP 0x004ce28c
fn_004ce28c_Text *fn_004ce28c_Text::fn_004ce28c( const tString &s )
{
	field_00 = ( (tString &)s ).fn_00618920();
	field_04 = s.mStrLen();
	field_08[ 0 ] = 0;
	field_80 = 0;
	field_84 = 0;
	if( field_04 >= 5 && field_00[ 0 ] == '~' && field_00[ 2 ] == ':' )
	{
		char text[ 120 ];
		char *end;
		long value;
		field_88 = 1;
		bool more = true;
		while( field_88 < field_04 && more )
		{
			switch( fn_0073996d( field_00[ field_88++ ] ) )
			{
			case 'y':
				if( fn_004ce1d0( text, sizeof( text ) ) )
				{
					end = text;
					value = strtol( text, &end, 10 );
					if( *end == 0 )
						field_84 = value;
				}
				break;
			case 'x':
				if( fn_004ce1d0( text, sizeof( text ) ) )
				{
					end = text;
					value = strtol( text, &end, 10 );
					if( *end == 0 )
						field_80 = value;
				}
				break;
			case 'f':
				if( fn_004ce1d0( text, sizeof( text ) ) )
					strcpy( field_08, text );
				break;
			case '~':
				more = false;
				break;
			default:
				more = false;
				while( field_88 < field_04 && field_00[ field_88 ] != '~' )
					field_88++;
				break;
			}
		}
		field_00 += field_88;
		field_04 -= field_88;
	}
	return this;
}

#include "unsorted/t_004ce41b.h"






// FUNCTION: STARFLEETOP 0x004ce41b
t_004ce41b::t_004ce41b()
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
}

#include "unsorted/t_004ce434.h"

// FUNCTION: STARFLEETOP 0x004ce434
t_004ce41b::~t_004ce41b()
{
    if (field_00) {
        field_00->slot_2c();
        field_00 = 0;
    }
}

#include "unsorted/fn_004c229e_owner.h"
#include "unsorted/tBitmapFontEx.h"

class tObjBase;

// HYPOTHESIS: the signature is the symbol table's; what it returns here is a font.
tObjBase *fn_004be773( int name, int size );

// HYPOTHESIS: sets the object up with the font a string names (its commands give the offsets) in the
// size in the low byte of a2; the high byte of a2 selects m_18.
// FUNCTION: STARFLEETOP 0x004ce447
void fn_004c229e_owner::fn_004ce447( const tString &font, int a1, int a2 )
{
	switch( (unsigned int)a2 >> 24 )
	{
	default:
		m_18 = 0;
		break;
	case 4:
		m_18 = 3;
		break;
	case 3:
		m_18 = 2;
		break;
	case 2:
		m_18 = 1;
		break;
	}
	fn_004ce28c_Text text;
	text.fn_004ce28c( font );
	m_10 = (int)text.field_00;
	m_14 = text.field_04;
	m_04 = text.field_80;
	m_08 = text.field_84;
	m_0c = a1;
	if( m_00.field_00 )
		( (tBitmapFontEx *)m_00.field_00 )->vfunction11();
	const char *name = text.field_08[ 0 ] ? text.field_08 : 0;
	m_00.field_00 = (t_004ce434_target *)fn_004be773( (int)name, a2 & 0xff );
}

// HYPOTHESIS: the argument is the address of another object of the class; the int type is the one
// 0x004c229e passes on.
// FUNCTION: STARFLEETOP 0x004ce4ea
int fn_004c229e_owner::fn_004ce4ea(int a1)
{
	const fn_004c229e_owner *src = (const fn_004c229e_owner *)a1;
	char name[256];
	( (tBitmapFontEx *)src->m_00.field_00 )->vfunction4( name, 255 );
	if( m_00.field_00 )
		( (tBitmapFontEx *)m_00.field_00 )->vfunction11();
	m_00.field_00 = (t_004ce434_target *)fn_004be773( (int)name, 0 );
	m_10 = src->m_10;
	m_04 = src->m_04;
	m_08 = src->m_08;
	m_0c = src->m_0c;
	m_14 = src->m_14;
	m_18 = src->m_18;
	return (int)this;
}

#include "unsorted/t2DMapControl.h"

// HYPOTHESIS: a factory for t2DMapControl; the symbol table gives it no name.
// HYPOTHESIS: a global matrix at 0x00925850; its name is not known.
// FUNCTION: STARFLEETOP 0x004ce56b
// FUNCTION: STARFLEETOP 0x004ce57c
tMatrix g_00925850;

// FUNCTION: STARFLEETOP 0x004ce58e
t2DMapControl *fn_004ce58e()
{
	return new t2DMapControl;
}
