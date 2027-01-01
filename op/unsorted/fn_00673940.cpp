#define XTREE_OUT_OF_LINE_INSERT	// MATCH-ONLY: the trees' inserts are called (0x00627a80), never emitted here
#define TGLPIXFMT_OUT_OF_LINE_DESTRUCTOR
#include "unsorted/tSysMemSurf.h"
#include "Tiger/tpart.h"
#include "Tiger/tsay.h"
#include "unsorted/tUIStage.h"
#include "unsorted/c_tMouseOverBtn_00673ae0_Owner.h"
#include "unsorted/tConnectManager.h"
#include "unsorted/tControl.h"
extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980).
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message, ... );

// HYPOTHESIS: the second way of making the connection 0x006739b0 asks for.
bool fn_00674c20( tNotifiee *aNotifiee, const char *aName );
void fn_00673a60( tObjBase *object );

// FUNCTION: STARFLEETOP 0x00673940
unsigned char tSysMemSurf::mRestore()
{
	return 1;
}

// MATCH-ONLY: the SDK header defines this inside the class; it is defined here so that the
// unit at this address emits the out-of-line copy.
// FUNCTION: STARFLEETOP 0x00673950
iTruth	tPart::mIsCommon( tPart* otherPart )
{
	return (otherPart==this);
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006739a0
void fn_006739a0()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x006739b0
bool fn_006739b0( tNotifiee *aNotifiee, const char *aName )
{
	if ( !( g_00c68b94 && g_00c68b94->fn_00671ad0( aNotifiee, aName ) ) && !fn_00674c20( aNotifiee, aName ) )
	{
		if ( !g_00c69414 )
		{
			const char *message = "App could not find '%s' to do connection\n";
			( (fn_006c9980_Message)LogThreadEvent )( message, aName );
			g_00c693a0.mSay( message, aName );
		}
		return false;
	}
	return true;
}

// The walk of fn_00673a60 below, over the children of m4c4.
// MATCH-ONLY: the pointer is set inside the loop, so that VC6 takes the address after the first test.
// FUNCTION: STARFLEETOP 0x00673a20
void tMainStage::fn_00673a20()
{
	tVisObject *child = m4c4.field_24;
	while ( child )
	{
		tObjBase *object = &m4c4;
		tVisObject *next = child->field_04;
		object->vfunction6( child, 1 );
		fn_00673a60( child );
		delete child;
		child = next;
	}
}

// FUNCTION: STARFLEETOP 0x00673a60
void fn_00673a60( tObjBase *object )
{
	tVisObject *child = object->field_24;
	while ( child )
	{
		tVisObject *next = child->field_04;
		object->vfunction6( child, 1 );
		fn_00673a60( child );
		delete child;
		child = next;
	}
}

// FUNCTION: STARFLEETOP 0x00673aa0
bool tMainStage::fn_00673aa0( c_tListBox_Base_Event *event )
{
	if ( m534 && field_480 && field_484 && event->field_00 >= 1 && event->field_00 <= 7 )
		return true;
	return tStageBase::vfunction31( event );
}

// FUNCTION: STARFLEETOP 0x00673ae0
void c_tMouseOverBtn_00673ae0_Owner::fn_00673ae0( tObjBase *object )
{
	if ( field_538 )
		( (tControl *)field_538 )->vfunction39();
	field_538 = object;
}

#include <map>
#include "Tiger/tFile.h"
#include "unsorted/c_00692f60_Error.h"

// HYPOTHESIS: the map at +0x4a0 of the object at 0x00c690d0, ids by name, as in fn_00674000.cpp.
typedef std::map<tString, int, less_ss> fn_00673b20_map;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it (0x00627a80) and emits no copy of it.
template<> fn_00673b20_map::_Imp::_Pairib fn_00673b20_map::_Imp::insert( const value_type& _V );

class tCoopThread;
extern int g_00882c4c;	// HYPOTHESIS: the id the next string gets

// HYPOTHESIS: an inline helper that joins the two bytes of a character, high byte first.
// MATCH-ONLY: both casts are needed: with fewer, VC6 inlines vector's _Ufill (0x00675000) below.
inline unsigned short fn_00673b20_Join( unsigned char hi, unsigned char lo )
{
	return (unsigned short)( ( (unsigned short)hi << 8 ) | (unsigned short)lo );
}

// Reads a file of 16-bit characters, high byte first: |name|text, one string to a line.
// MATCH-ONLY: the joined character is never kept in a variable, and a failed read clears `more`
// rather than leaving the loop, which puts the throw after the return.
// FUNCTION: STARFLEETOP 0x00673b20
void c_00c690d0_Strings::fn_00673b20( const tString &name, bool namesOnly )
{
	tString unused;
	tBufFile file( 4000 );
	unsigned char more = file.mOpenForRead( ( (tString &)name ).mCharStr() );
	while ( more )
	{
		unsigned short text[ 0x1000 ];
		unsigned char raw[ 0x1000 ];
		char tag[ 0x1000 ] = { ' ' };
		unsigned char pair[ 2 ];
		bool ok;
		do
		{
			ok = file.mReadByte( &pair[ 0 ] ) && file.mReadByte( &pair[ 1 ] );
		} while ( fn_00673b20_Join( pair[ 0 ], pair[ 1 ] ) != '|' && ok );
		if ( !ok )
		{
			more = 0;
			continue;
		}

		int count = 0;
		int size = 0;
		unsigned char *p = raw;
		int i;
		int j = 0;
		while ( true )
		{
			if ( size == sizeof( raw ) )
				throw c_00692f60_Error( "String tag entry too big.  Possible buffer overrun.", 1 );
			more = file.mReadByte( p );
			if ( more )
				more = file.mReadByte( p + 1 );
			if ( fn_00673b20_Join( p[ 0 ], p[ 1 ] ) == '|' )
				break;
			size += 2;
			p += 2;
		}
		for ( i = 0; i < size; i += 2 )
			tag[ j++ ] = raw[ i + 1 ];
		*p = 0;
		if ( tag[ 0 ] )
			( *(fn_00673b20_map *)( pad_000 + 0x4a0 ) )[ tag ] = g_00882c4c;
		g_00882c4c++;

		if ( !namesOnly )
		{
			size = 0;
			p = raw;
			while ( size < sizeof( raw ) - 2 )
			{
				more = file.mReadByte( p );
				if ( !more )
					break;
				more = file.mReadByte( p + 1 );
				if ( !more )
					break;
				if ( fn_00673b20_Join( p[ 0 ], p[ 1 ] ) == '\n' || fn_00673b20_Join( p[ 0 ], p[ 1 ] ) == '\r' )
					break;
				size += 2;
				p += 2;
			}
			*p = 0;
			if ( size == sizeof( raw ) - 2 )
			{
				if ( !g_00c69414 )
				{
					const char *message = "WARNING!\n";
					( (fn_006c9980_Message)LogThreadEvent )( message );
					g_00c693a0.mSay( message );
				}
				if ( !g_00c69414 )
				{
					const char *message = "String for tag %s is greater than %d bytes.  It will be truncated!\n";
					( (fn_006c9980_Message)LogThreadEvent )( message, tag, size );
					g_00c693a0.mSay( message, tag, size );
				}
			}
			for ( i = 0; i < size; i += 2 )
			{
				pair[ 0 ] = raw[ i ];
				pair[ 1 ] = raw[ i + 1 ];
				text[ count++ ] = fn_00673b20_Join( pair[ 0 ], pair[ 1 ] );
			}
			text[ count ] = 0;
			// MATCH-ONLY: the cast names the vector's folded members (0x00675000, 0x0068eda0) by the
			// element type the symbol table knows them under.
			( (std::vector< tCoopThread * > *)&m4b4 )->push_back( (tCoopThread *)new tString( text ) );
		}
	}
	file.mClose();
}
