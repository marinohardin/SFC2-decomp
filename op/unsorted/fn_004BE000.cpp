






#include "unsorted/tListBox_Base.h"
#include "unsorted/tListBox_BigChat_Session.h"
#include "unsorted/tListBox_Chat_Session.h"
#include "unsorted/c_00c690d0_Object.h"
#include <stdlib.h>

void fn_004bd431();

typedef tVisObject *(*fn_00683b30_factory)();
bool fn_00683b30( const char *name, fn_00683b30_factory factory );

tListBox_Base *fn_004be165( void );
tListBox_Base *fn_004be1ca( void );
tListBox_Base *fn_004be67d( void );
tListBox_Base *fn_004be6e2( void );

// HYPOTHESIS: looks up what a name identifies (0x00675ec0 follows tCastMgr's constructor).
int fn_00675ec0( const tString &name );

extern c_00c690d0_Object *g_p00c690d0;

// FUNCTION: STARFLEETOP 0x004be0d0
void fn_004be0d0( void )
{
	int id = fn_00675ec0( tString( "metachatscrollbox2" ) );
	if ( id )
	{
		tListBox_BigChat_Session *list = dynamic_cast< tListBox_BigChat_Session * >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		if ( list )
			list->vfunction66();
	}
}

// HYPOTHESIS: a static initializer that registers the factory below under its name; it stores
// nothing, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004be153
void fn_004be153()
{
	fn_00683b30( "chatmsgbox", (fn_00683b30_factory)fn_004be165 );
}

// HYPOTHESIS: this and 0x004be1ca, 0x004be67d and 0x004be6e2 each make a chat list box of one class.
// FUNCTION: STARFLEETOP 0x004be165
tListBox_Base *fn_004be165( void )
{
	return new tListBox_BigChat;
}

// HYPOTHESIS: the same registration for the big session chat list box.
// FUNCTION: STARFLEETOP 0x004be1b8
void fn_004be1b8()
{
	fn_00683b30( "sessionChatmsgbox2", (fn_00683b30_factory)fn_004be1ca );
}

// FUNCTION: STARFLEETOP 0x004be1ca
tListBox_Base *fn_004be1ca( void )
{
	return new tListBox_BigChat_Session;
}

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (0x004bd431); the object has no other claimed piece, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004be233
void fn_004be233()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004be23f
int tListBox_Base::fn_004be23f()
{
	return field_34.right - field_34.left;
}

// FUNCTION: STARFLEETOP 0x004be24a
int tListBox_Base::fn_004be24a( tString *text )
{
	unsigned short *chars = text->fn_00618920();
	int length = text->mStrLen();
	return field_B0->vfunction3( chars, length );
}

// HYPOTHESIS: returns where to break a text for the list box: the space at or before the first
// character that no longer fits; -1 when the text is narrower than the width given.
// FUNCTION: STARFLEETOP 0x004be274
int tListBox_Base::fn_004be274( tString *text, int width )
{
	if ( fn_004be24a( text ) < width || width <= 0 )
		return -1;

	int i = 0;
	tString newline( "\n" );
	int newlineWidth = field_B0->vfunction3( newline.mWideStr(), 1 );
	unsigned short *chars = text->fn_00618920();
	int length = text->mStrLen();
	int lineWidth = fn_004be23f();
	while ( field_B0->vfunction3( chars, i ) + newlineWidth < lineWidth && i <= length )
		i++;

	if ( chars[ i ] != ' ' )
	{
		int n = 1;
		while ( chars[ i - n ] != ' ' )
			n++;
		if ( chars[ i - n ] == ' ' )
			i -= n;
	}
	return i;
}

// FUNCTION: STARFLEETOP 0x004be365
void fn_004be365( void )
{
	int id = fn_00675ec0( tString( "chatscrollbox" ) );
	if ( id )
	{
		tListBox_Chat_Session *list = dynamic_cast< tListBox_Chat_Session * >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		if ( list )
			list->vfunction66();
	}
}

// FUNCTION: STARFLEETOP 0x004be3e3
void fn_004be3e3( void )
{
	int id = fn_00675ec0( tString( "metachatscrollbox" ) );
	if ( id )
	{
		tListBox_Chat_Session *list = dynamic_cast< tListBox_Chat_Session * >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		if ( list )
			list->vfunction66();
	}
}

// HYPOTHESIS: empties the chat list box; its slot at +0xc8 is vfunction51.
// FUNCTION: STARFLEETOP 0x004be461
void fn_004be461( void )
{
	int id = fn_00675ec0( tString( "chatscrollbox" ) );
	if ( id )
	{
		tListBox_Chat_Session *list = dynamic_cast< tListBox_Chat_Session * >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		if ( list )
			list->vfunction51();
	}
}

// FUNCTION: STARFLEETOP 0x004be4df
int fn_004be4df( void )
{
	int id = fn_00675ec0( tString( "chatscrollbox" ) );
	if ( id )
	{
		tListBox_Chat_Session *list = dynamic_cast< tListBox_Chat_Session * >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		if ( list )
			return list->fn_004be23f();
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004be55e
int fn_004be55e( tString *text )
{
	int id = fn_00675ec0( tString( "chatscrollbox" ) );
	if ( id )
	{
		tListBox_Chat_Session *list = dynamic_cast< tListBox_Chat_Session * >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		if ( list )
			return list->fn_004be24a( text );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004be5e0
int fn_004be5e0( tString *text, int width )
{
	int id = fn_00675ec0( tString( "chatscrollbox" ) );
	if ( id )
	{
		tListBox_Chat_Session *list = dynamic_cast< tListBox_Chat_Session * >( g_p00c690d0 ? g_p00c690d0->fn_00674750( id ) : 0 );
		if ( list )
			return list->fn_004be274( text, width );
	}
	return -1;
}

// HYPOTHESIS: the same registration for the chat list box.
// FUNCTION: STARFLEETOP 0x004be66b
void fn_004be66b()
{
	fn_00683b30( "chatmsgbox", (fn_00683b30_factory)fn_004be67d );
}

// FUNCTION: STARFLEETOP 0x004be67d
tListBox_Base *fn_004be67d( void )
{
	return new tListBox_Chat;
}

// HYPOTHESIS: the same registration for the session chat list box.
// FUNCTION: STARFLEETOP 0x004be6d0
void fn_004be6d0()
{
	fn_00683b30( "sessionChatmsgbox", (fn_00683b30_factory)fn_004be6e2 );
}

// FUNCTION: STARFLEETOP 0x004be6e2
tListBox_Base *fn_004be6e2( void )
{
	return new tListBox_Chat_Session;
}
