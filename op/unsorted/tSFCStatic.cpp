// Unit:      unsorted/tSFCStatic.cpp
// Functions: 0x004cc162 to 0x004cc59e, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>

#include "unsorted/tSFCStatic.h"
#include "unsorted/tListBox_Base.h"	// fn_005381a3, c_00c68c24_Object
#include "unsorted/tAsset.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_00692f60_Error.h"	// g_0083b344
#include "Tiger/tgStrMgr.h"
#include "Tiger/tsay.h"

extern tStrMgrCore g_0092e458;
extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
void fn_006c9980( const char *message );	// HYPOTHESIS: empty in the release build

// HYPOTHESIS: what 0x004ce28c makes of a string: its text in 16-bit characters, the length, and the
// name of the font to draw it with (empty for the default one). 0x8c bytes, from vfunction24's frame.
struct fn_004ce28c_Text
{
	unsigned short *field_00;
	int field_04;
	char field_08[ 0x8c - 0x08 ];
	void fn_004ce28c( const tString &s );
};

// FUNCTION: STARFLEETOP 0x004cc162
// FUNCTION: STARFLEETOP 0x004cc17e
tSFCStatic::~tSFCStatic()
{
	if ( field_a0 )
		operator delete( field_a0 );
	if ( field_b0 )
	{
		field_b0->vfunction12();
		field_b0 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004cc212
void tSFCStatic::vfunction8( const tRect *area )
{
	if ( field_b0 && field_a0 && field_a4 )
	{
		RECT clip;
		clip.left = field_34.left;
		clip.top = field_34.top;
		clip.right = field_34.right;
		clip.bottom = field_34.bottom;
		if ( area )
		{
			if ( clip.left < area->left )
				clip.left = area->left;
			if ( clip.top < area->top )
				clip.top = area->top;
			if ( clip.right > area->right )
				clip.right = area->right;
			if ( clip.bottom > area->bottom )
				clip.bottom = area->bottom;
		}
		if ( clip.left < clip.right && clip.top < clip.bottom )
		{
			int target = g_p00c68c24->fn_00673840();
			fn_005381a3( target, field_b0, field_34.mWidth(), field_34.left, field_34.top, field_ac,
				field_b4, 4, field_a0, field_a4, &clip, 0, 1 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004cc2fe
void tSFCStatic::vfunction24( const tString &s )
{
	fn_004ce28c_Text parsed;
	parsed.fn_004ce28c( s );
	const unsigned short *text = parsed.field_00;
	int length = parsed.field_04;
	const char *font = parsed.field_08[ 0 ] ? parsed.field_08 : 0;

	if ( field_b0 )
		field_b0->vfunction11();
	field_b0 = fn_004be773( font, field_b8 );

	int size = length + 1;
	if ( size > field_a8 )
	{
		if ( field_a0 )
			delete [] field_a0;
		field_a0 = new unsigned short[ size ];
		if ( field_a0 == 0 )
		{
			if ( !g_00c69414 )
			{
				const char *message = "Out of memory.\n";
				fn_006c9980( message );
				g_00c693a0.mSay( message );
			}
			field_a8 = 0;
			field_a4 = 0;
			return;
		}
		field_a8 = size;
	}

	field_a4 = length;
	for ( int i = 0; i < field_a4; i++ )
		field_a0[ i ] = text[ i ];
	field_a0[ field_a4 ] = 0;
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x004cc40c
void tSFCStatic::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		vfunction24( vfunction43() );
		break;
	case 2:
		vfunction24( tString( "" ) );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004cc48a
void tSFCStatic::vfunction37( tAsset *asset )
{
	tStaticTextAsset *text = dynamic_cast< tStaticTextAsset * >( asset );
	// The original tests the asset here, not the result of the cast.
	if ( asset )
	{
		field_34.mSet( 0, 0, text->field_5C, text->field_5E );
		field_48 = asset->field_04;
		field_ac = (unsigned short)text->field_8C;

		int size = text->field_88 & 0xff;
		switch ( text->field_88 >> 24 )
		{
		case 2:
			field_b4 = 1;
			break;
		case 3:
			field_b4 = 2;
			break;
		case 4:
			field_b4 = 3;
			break;
		default:
			field_b4 = 0;
			break;
		}
		if ( field_b0 )
			field_b0->vfunction11();
		field_b0 = fn_004be773( 0, size );
		field_b8 = size;

		// HYPOTHESIS: a text with a '.' inside is the name of a notifier to join; any other is looked
		// up in the string table.
		tString &name = text->field_60;
		int length = name.mStrLen();
		if ( length )
		{
			int dot = name.find( '.' );
			if ( dot >= 0 && dot < length )
				fn_00684920( name );
			else
			{
				int index = g_0092e458.mGetStringIndex( name );
				if ( index > 0 )
				{
					const tString &string = g_0092e458.mGetString( index );
					vfunction24( string );
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004cc59e
tString tSFCStatic::vfunction43()
{
	if ( field_0x4 )
	{
		tValueI<tString> *string = dynamic_cast< tValueI<tString> * >( field_0x4 );
		if ( string )
			return string->m18;

		tValue<long> *integer = dynamic_cast< tValue<long> * >( field_0x4 );
		if ( integer )
		{
			tString text;
			text.mAppendInt32s( (long)*integer, 1 );
			return text;
		}

		tValue<float> *real = dynamic_cast< tValue<float> * >( field_0x4 );
		if ( real )
		{
			tString text;
			float number = *real;
			long whole = (long)number;
			text.mAppendInt32s( whole, 1 );
			number = ( number - whole ) * 100.0f;
			text += (iBasicStringElement)'.';
			text.mAppendInt32s( (long)number, 1 );
			return text;
		}
	}
	return g_0083b344;
}
