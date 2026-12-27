// Unit:      unsorted/fn_006C0000.cpp
// Functions: 0x006c0100 to 0x006c0a50, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <winsock.h>

// HYPOTHESIS: an entry of the list at +0x48 of a connection; only these words are known.
struct fn_006c0540_entry
{
	char* m00;
	char m04[0xc];
	int m10;
	fn_006c0540_entry* m14;
};

// HYPOTHESIS: 0x54 bytes (0x006c06e0); the buffers at +0x18, +0x28 and +0x38 are freed by 0x006c0540.
struct fn_006c06e0_connection
{
	int m00;
	int m04;
	SOCKET m08;
	int m0c;
	long m10;
	int m14;
	char* m18;
	char m1c[0xc];
	char* m28;
	char m2c[0xc];
	char* m38;
	char m3c[0xc];
	fn_006c0540_entry* m48;
	int m4c;
	fn_006c06e0_connection* m50;
};

// HYPOTHESIS: only the head of the connection list, at +0x418, is known.
struct fn_006c06e0_object
{
	char m000[0x418];
	fn_006c06e0_connection* m418;
};

// HYPOTHESIS: the two words 0x006c04f0 reads of its second argument.
struct fn_006c04f0_argument
{
	int m0;
	int m4;
};

void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( fn_006c06e0_object** handle, const char* message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

void fn_006bf490( fn_006c06e0_object** handle, int, int );
int fn_006bfe60( void* handle, fn_006c04f0_argument* argument );
int fn_006c0100( void* handle, fn_006c04f0_argument* argument );
int fn_006c02f0( void* handle, fn_006c04f0_argument* argument );

// FUNCTION: STARFLEETOP 0x006c04f0
int fn_006c04f0( void* handle, fn_006c04f0_argument* argument )
{
	int result = 0;
	if ( argument->m0 != 0x69 )
	{
		if ( argument->m4 )
			result = fn_006bfe60( handle, argument );
		else
			result = fn_006c0100( handle, argument );
	}
	if ( !result && argument->m0 == 0x69 )
		result = fn_006c02f0( handle, argument );
	return result;
}

// FUNCTION: STARFLEETOP 0x006c0540
void fn_006c0540( fn_006c06e0_object** handle, fn_006c06e0_connection* connection )
{
	fn_006c0540_entry* entry = connection->m48;
	while ( entry )
	{
		fn_006c0540_entry* next = entry->m14;
		delete entry->m00;
		entry->m00 = 0;
		entry = next;
	}
	shutdown( connection->m08, 2 );
	closesocket( connection->m08 );
	delete connection->m18;
	connection->m18 = 0;
	delete connection->m28;
	connection->m28 = 0;
	delete connection->m38;
	connection->m38 = 0;
	delete connection;
}

// FUNCTION: STARFLEETOP 0x006c05c0
void fn_006c05c0( fn_006c06e0_object** handle, fn_006c06e0_connection* connection )
{
	fn_006c06e0_object* object = *handle;
	if ( object->m418 == connection )
		object->m418 = connection->m50;
	else
	{
		fn_006c06e0_connection* previous = object->m418;
		while ( previous->m50 != connection )
		{
			if ( !previous->m50 )
			{
				( (fn_006c9980_Message) LogThreadEvent )( handle, "Tried to remove peer not in list." );
				return;
			}
			previous = previous->m50;
		}
		previous->m50 = connection->m50;
	}
	for ( fn_006c0540_entry* entry = connection->m48; entry; entry = entry->m14 )
		fn_006bf490( handle, connection->m0c, entry->m10 );
	fn_006c0540( handle, connection );
}

// FUNCTION: STARFLEETOP 0x006c06e0
fn_006c06e0_connection* fn_006c06e0( fn_006c06e0_object** handle, int a2, int a3 )
{
	fn_006c06e0_object* object = *handle;
	fn_006c06e0_connection* connection = (fn_006c06e0_connection*) malloc( sizeof( fn_006c06e0_connection ) );
	if ( !connection )
		return 0;
	memset( connection, 0, sizeof( fn_006c06e0_connection ) );
	connection->m00 = 0x64;
	connection->m04 = a3;
	connection->m08 = (SOCKET) -1;
	connection->m0c = a2;
	connection->m10 = time( 0 ) + 300;
	connection->m50 = object->m418;
	object->m418 = connection;
	return connection;
}
