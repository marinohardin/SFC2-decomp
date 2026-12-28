// Unit:      unsorted/fn_006C0000.cpp
// Functions: 0x006c0100 to 0x006c0a50, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <winsock.h>

#include "unsorted/fn_006c0900_ctx.h"

// HYPOTHESIS: an entry of the list at +0x48 of a connection; only these words are known.
struct fn_006c0540_entry
{
	char* m00;
	int m04;
	int m08;
	int m0c;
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

// HYPOTHESIS: a callback and its context, passed by value to 0x006bfc20.
struct fn_006c02f0_callback
{
	void (*m0)();
	void* m4;
};

// HYPOTHESIS: only the head of the connection list, at +0x418, the callback at +0x1a8, the listening
// socket at +0x1e8, and the string and the number that 0x006c0100 hashes are known.
struct fn_006c06e0_object
{
	char m000[0x15e];
	char m15e[0x2a];
	int m188;
	char m18c[0x1c];
	fn_006c02f0_callback m1a8;
	char m1b0[0x38];
	SOCKET m1e8;
	char m1ec[0x22c];
	fn_006c06e0_connection* m418;
};

// HYPOTHESIS: the members 0x006c04f0, 0x006c0100 and 0x006c02f0 use of their second argument, which
// has the layout of the connection above and is probably the same structure.
struct fn_006c04f0_argument
{
	int m0;
	int m4;
	SOCKET m08;
	int m0c;
	long m10;
	int m14;
	char* m18;
	int m1c;
	int m20;
	int m24;
	char* m28;
	int m2c;
	int m30;
	char m34[0x14];
	fn_006c0540_entry* m48;
	fn_006c0540_entry* m4c;
};

// HYPOTHESIS: the 12 bytes 0x006c02f0 allocates and passes on with the callback at +0x1a8.
struct fn_006c02f0_message
{
	int m0;
	long m4;
	char* m8;
};

// HYPOTHESIS: what 0x006bde20 looks up; only the address and the port, in the structure at +8, are known.
struct fn_006c07a0_status
{
	char m00[0x10];
	unsigned int m10;
	unsigned short m14;
};

struct fn_006c07a0_profile
{
	char m0[8];
	fn_006c07a0_status* m8;
};

void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( fn_006c06e0_object** handle, const char* message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

void fn_006bf490( fn_006c06e0_object** handle, int, int );
int fn_006bfe60( void* handle, fn_006c04f0_argument* argument );
int fn_006c02f0( void* handle, fn_006c04f0_argument* argument );

// HYPOTHESIS: the buffer these take is the address of its first word, the text.
int fn_006ba840( void* handle, const char* command, const char* key, char* value, int size );
int fn_006bea60( void* handle, char** buffer, const char* text );
int fn_006beac0( void* handle, SOCKET s, char** buffer, int* received, int* closed, const char* );
void fn_006c14c0( unsigned char *input, unsigned int inputLen, char *output );
int fn_006bebe0( void* handle, SOCKET s, char** buffer, int* closed, int, const char* );
int fn_006bece0( void* handle, char** buffer, char** message );
int fn_006bfc20( void* handle, fn_006c02f0_callback callback, void* argument, int, int );
int fn_006bf590( SOCKET s, int );
int fn_006bde20( fn_006c06e0_object** handle, int id, fn_006c07a0_profile** profile );
void fn_006baa90( fn_006c06e0_object** handle, int, const char* text );
void fn_006bfbb0( fn_006c06e0_object** handle, int, int );
struct fn_006b9c80_object;
void fn_006baac0( fn_006b9c80_object** handle, const char* text );
extern const char g_00887f54[];

// FUNCTION: STARFLEETOP 0x006c0100
int fn_006c0100( void* handle, fn_006c04f0_argument* argument )
{
	fn_006c06e0_object* object = *(fn_006c06e0_object**) handle;
	char* text;
	int received;
	int closed;
	int result;
	int id;
	char number[16];
	char nickname[31];
	char signature[33];
	char digest[33];
	char buffer[256];

	result = fn_006beac0( handle, argument->m08, &argument->m18, &received, &closed, g_00887f54 );
	if ( result )
		return result;
	if ( !closed )
	{
		text = strstr( argument->m18, "\\final\\" );
		if ( !text )
			return 0;
		*text = 0;
		if ( strncmp( argument->m18, "\\auth\\", 6 ) == 0
			&& fn_006ba840( handle, argument->m18, "\\pid\\", number, sizeof( number ) ) )
		{
			id = atoi( number );
			if ( fn_006ba840( handle, argument->m18, "\\nick\\", nickname, sizeof( nickname ) )
				&& fn_006ba840( handle, argument->m18, "\\sig\\", signature, sizeof( signature ) ) )
			{
				sprintf( buffer, "%s%d%d", object->m15e, object->m188, id );
				fn_006c14c0( (unsigned char*) buffer, strlen( buffer ), digest );
				if ( strcmp( signature, digest ) != 0 )
				{
					fn_006bea60( handle, &argument->m28, "\\anack\\" );
					fn_006bea60( handle, &argument->m28, "\\final\\" );
					argument->m0 = 0x6a;
					return 0;
				}
				fn_006bea60( handle, &argument->m28, "\\aack\\" );
				fn_006bea60( handle, &argument->m28, "\\final\\" );
				argument->m0 = 0x69;
				argument->m0c = id;
				argument->m20 = 0;
				return 0;
			}
		}
	}
	argument->m0 = 0x6a;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006c02f0
int fn_006c02f0( void* handle, fn_006c04f0_argument* argument )
{
	fn_006c06e0_object* object = *(fn_006c06e0_object**) handle;
	int result;
	int closed;
	int received;
	char* text;

	if ( argument->m30 > 0 )
	{
		result = fn_006bebe0( handle, argument->m08, &argument->m28, &closed, 1, g_00887f54 );
		if ( result )
			return result;
		if ( closed )
		{
			argument->m0 = 0x6a;
			return 0;
		}
	}
	if ( argument->m48 )
	{
		int last = 0;
		do
		{
			fn_006c0540_entry* entry = argument->m48;
			result = fn_006bebe0( handle, argument->m08, &entry->m00, &closed, 0, g_00887f54 );
			if ( result )
				return result;
			if ( closed )
			{
				argument->m0 = 0x6a;
				return 0;
			}
			if ( entry->m0c != entry->m08 )
				break;
			argument->m48 = entry->m14;
			if ( argument->m4c == entry )
			{
				last = 1;
				argument->m4c = 0;
			}
			delete entry->m00;
			entry->m00 = 0;
			delete entry;
		}
		while ( !last );
	}
	result = fn_006beac0( handle, argument->m08, &argument->m18, &received, &closed, g_00887f54 );
	if ( result )
		return result;
	if ( closed )
	{
		argument->m0 = 0x6a;
		return 0;
	}
	if ( received > 0 )
		argument->m10 = time( 0 ) + 300;
	if ( argument->m20 > 10 )
	{
		result = fn_006bece0( handle, &argument->m18, &text );
		if ( result )
			return result;
		if ( text )
		{
			fn_006c02f0_callback callback = object->m1a8;
			if ( callback.m0 )
			{
				fn_006c02f0_message* message = (fn_006c02f0_message*) malloc( sizeof( fn_006c02f0_message ) );
				if ( !message )
				{
					fn_006baac0( (fn_006b9c80_object**) handle, "Out of memory." );
					return 1;
				}
				message->m0 = argument->m0c;
				message->m8 = text;
				message->m4 = time( 0 );
				result = fn_006bfc20( handle, callback, message, 0, 2 );
				if ( result )
					return result;
			}
		}
	}
	return 0;
}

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

fn_006c06e0_connection* fn_006c06e0( fn_006c06e0_object** handle, int a2, int a3 );

// FUNCTION: STARFLEETOP 0x006c0640
int fn_006c0640( fn_006c06e0_object** handle )
{
	fn_006c06e0_object* object = *handle;
	fn_006c06e0_connection* connection;
	fn_006c06e0_connection* next;
	int result;

	SOCKET s = accept( object->m1e8, 0, 0 );
	if ( s != INVALID_SOCKET )
	{
		connection = fn_006c06e0( handle, -1, 0 );
		if ( connection )
		{
			connection->m00 = 0x68;
			connection->m08 = s;
			fn_006bf590( s, 0 );
		}
		else
			closesocket( s );
	}
	for ( connection = object->m418; connection; connection = next )
	{
		next = connection->m50;
		result = fn_006c04f0( handle, (fn_006c04f0_argument*) connection );
		if ( connection->m00 == 0x6a || result || time( 0 ) > connection->m10 )
			fn_006c05c0( handle, connection );
	}
	return 0;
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

// HYPOTHESIS: what 0x006bf930 hands back; only the word at +0x18, passed to 0x006be810, is known.
struct fn_006c0750_data
{
	char m00[0x18];
	int m18;
};

int fn_006bf930( void* handle, int, int, fn_006c0750_data** data, int, int, int );
int fn_006be810( void* handle, int, int );

// FUNCTION: STARFLEETOP 0x006c0750
void fn_006c0750( void* handle, fn_006c04f0_argument* argument )
{
	fn_006c0750_data* data;

	if ( !fn_006bf930( handle, 2, 0, &data, 0, 0, 0 ) )
	{
		if ( !fn_006be810( handle, argument->m0c, data->m18 ) )
			argument->m0 = 0x65;
	}
}

// FUNCTION: STARFLEETOP 0x006c07a0
int fn_006c07a0( fn_006c06e0_object** handle, fn_006c06e0_connection* connection )
{
	fn_006c07a0_profile* profile;
	struct sockaddr_in address;

	if ( !fn_006bde20( handle, connection->m0c, &profile ) )
	{
		fn_006baac0( (fn_006b9c80_object**) handle, "Error connecting to a peer." );
		return 3;
	}
	connection->m08 = socket( AF_INET, SOCK_STREAM, 0 );
	if ( connection->m08 == INVALID_SOCKET )
	{
		fn_006baa90( handle, 5, "There was an error creating a socket." );
		fn_006bfbb0( handle, 3, 0 );
		return 3;
	}
	if ( !fn_006bf590( connection->m08, 0 ) )
	{
		fn_006baa90( handle, 5, "There was an error making a socket non-blocking." );
		fn_006bfbb0( handle, 3, 0 );
		return 3;
	}
	memset( &address, 0, sizeof( address ) );
	address.sin_family = AF_INET;
	if ( bind( connection->m08, (struct sockaddr*) &address, sizeof( address ) ) == SOCKET_ERROR )
	{
		fn_006baa90( handle, 5, "There was an error binding a socket." );
		fn_006bfbb0( handle, 3, 0 );
		return 3;
	}
	memset( &address, 0, sizeof( address ) );
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = profile->m8->m10;
	address.sin_port = profile->m8->m14;
	if ( connect( connection->m08, (struct sockaddr*) &address, sizeof( address ) ) == SOCKET_ERROR
		&& WSAGetLastError() != WSAEWOULDBLOCK && WSAGetLastError() != WSAEINPROGRESS )
	{
		fn_006baa90( handle, 5, "There was an error connecting a socket." );
		fn_006bfbb0( handle, 3, 1 );
		return 3;
	}
	connection->m00 = 0x67;
	return 0;
}

// HYPOTHESIS: starts a digest (the context of 0x006c14c0).
// FUNCTION: STARFLEETOP 0x006c0900
void fn_006c0900( fn_006c0900_ctx* context )
{
	context->count[0] = context->count[1] = 0;
	context->state[0] = 0x67452301;
	context->state[1] = 0xefcdab89;
	context->state[2] = 0x98badcfe;
	context->state[3] = 0x10325476;
}

void fn_006c0a50( unsigned long* state, unsigned char* block );
void fn_006c1440( unsigned char* output, unsigned char* input, unsigned int len );

// HYPOTHESIS: adds input to a digest: counts its bits and digests each full 64-byte block.
// FUNCTION: STARFLEETOP 0x006c0930
void fn_006c0930( fn_006c0900_ctx* context, unsigned char* input, unsigned int inputLen )
{
	unsigned int i;
	unsigned int index;
	unsigned int partLen;

	index = (unsigned int) ( ( context->count[0] >> 3 ) & 0x3f );
	if ( ( context->count[0] += ( (unsigned long) inputLen << 3 ) ) < ( (unsigned long) inputLen << 3 ) )
		context->count[1]++;
	context->count[1] += ( (unsigned long) inputLen >> 29 );
	partLen = 64 - index;
	if ( inputLen >= partLen )
	{
		fn_006c1440( &context->buffer[index], input, partLen );
		fn_006c0a50( context->state, context->buffer );
		for ( i = partLen; i + 63 < inputLen; i += 64 )
			fn_006c0a50( context->state, &input[i] );
		index = 0;
	}
	else
		i = 0;
	fn_006c1440( &context->buffer[index], &input[i], inputLen - i );
}

void fn_006c13a0( unsigned char* output, unsigned long* input, unsigned int len );
void fn_006c1460( unsigned char* output, int value, unsigned int len );
extern unsigned char g_00887f84[];

// HYPOTHESIS: pads the message, appends its length, writes the digest and clears the context.
// FUNCTION: STARFLEETOP 0x006c09e0
void fn_006c09e0( unsigned char* digest, fn_006c0900_ctx* context )
{
	unsigned char bits[8];
	unsigned int index;
	unsigned int padLen;

	fn_006c13a0( bits, context->count, 8 );
	index = (unsigned int) ( ( context->count[0] >> 3 ) & 0x3f );
	padLen = ( index < 56 ) ? ( 56 - index ) : ( 120 - index );
	fn_006c0930( context, g_00887f84, padLen );
	fn_006c0930( context, bits, 8 );
	fn_006c13a0( digest, context->state, 16 );
	fn_006c1460( (unsigned char*) context, 0, sizeof( *context ) );
}

void fn_006c13f0( unsigned long* output, unsigned char* input, unsigned int len );

// The four round functions of the digest, the rotation, and one step of a round.
#define DIGEST_F( x, y, z ) ( ( (x) & (y) ) | ( ( ~x ) & (z) ) )
#define DIGEST_G( x, y, z ) ( ( (x) & (z) ) | ( (y) & ( ~z ) ) )
#define DIGEST_H( x, y, z ) ( (x) ^ (y) ^ (z) )
#define DIGEST_I( x, y, z ) ( (y) ^ ( (x) | ( ~z ) ) )
#define DIGEST_ROTATE( x, n ) ( ( (x) << (n) ) | ( (x) >> ( 32 - (n) ) ) )
#define DIGEST_STEP( f, a, b, c, d, x, s, k ) \
	{ \
		(a) += f( (b), (c), (d) ) + (x) + (unsigned long) (k); \
		(a) = DIGEST_ROTATE( (a), (s) ); \
		(a) += (b); \
	}

// HYPOTHESIS: digests one 64-byte block into the four state words.
// FUNCTION: STARFLEETOP 0x006c0a50
void fn_006c0a50( unsigned long* state, unsigned char* block )
{
	unsigned long a = state[0], b = state[1], c = state[2], d = state[3], x[16];

	fn_006c13f0( x, block, 64 );

	DIGEST_STEP( DIGEST_F, a, b, c, d, x[0], 7, 0xd76aa478 );
	DIGEST_STEP( DIGEST_F, d, a, b, c, x[1], 12, 0xe8c7b756 );
	DIGEST_STEP( DIGEST_F, c, d, a, b, x[2], 17, 0x242070db );
	DIGEST_STEP( DIGEST_F, b, c, d, a, x[3], 22, 0xc1bdceee );
	DIGEST_STEP( DIGEST_F, a, b, c, d, x[4], 7, 0xf57c0faf );
	DIGEST_STEP( DIGEST_F, d, a, b, c, x[5], 12, 0x4787c62a );
	DIGEST_STEP( DIGEST_F, c, d, a, b, x[6], 17, 0xa8304613 );
	DIGEST_STEP( DIGEST_F, b, c, d, a, x[7], 22, 0xfd469501 );
	DIGEST_STEP( DIGEST_F, a, b, c, d, x[8], 7, 0x698098d8 );
	DIGEST_STEP( DIGEST_F, d, a, b, c, x[9], 12, 0x8b44f7af );
	DIGEST_STEP( DIGEST_F, c, d, a, b, x[10], 17, 0xffff5bb1 );
	DIGEST_STEP( DIGEST_F, b, c, d, a, x[11], 22, 0x895cd7be );
	DIGEST_STEP( DIGEST_F, a, b, c, d, x[12], 7, 0x6b901122 );
	DIGEST_STEP( DIGEST_F, d, a, b, c, x[13], 12, 0xfd987193 );
	DIGEST_STEP( DIGEST_F, c, d, a, b, x[14], 17, 0xa679438e );
	DIGEST_STEP( DIGEST_F, b, c, d, a, x[15], 22, 0x49b40821 );

	DIGEST_STEP( DIGEST_G, a, b, c, d, x[1], 5, 0xf61e2562 );
	DIGEST_STEP( DIGEST_G, d, a, b, c, x[6], 9, 0xc040b340 );
	DIGEST_STEP( DIGEST_G, c, d, a, b, x[11], 14, 0x265e5a51 );
	DIGEST_STEP( DIGEST_G, b, c, d, a, x[0], 20, 0xe9b6c7aa );
	DIGEST_STEP( DIGEST_G, a, b, c, d, x[5], 5, 0xd62f105d );
	DIGEST_STEP( DIGEST_G, d, a, b, c, x[10], 9, 0x02441453 );
	DIGEST_STEP( DIGEST_G, c, d, a, b, x[15], 14, 0xd8a1e681 );
	DIGEST_STEP( DIGEST_G, b, c, d, a, x[4], 20, 0xe7d3fbc8 );
	DIGEST_STEP( DIGEST_G, a, b, c, d, x[9], 5, 0x21e1cde6 );
	DIGEST_STEP( DIGEST_G, d, a, b, c, x[14], 9, 0xc33707d6 );
	DIGEST_STEP( DIGEST_G, c, d, a, b, x[3], 14, 0xf4d50d87 );
	DIGEST_STEP( DIGEST_G, b, c, d, a, x[8], 20, 0x455a14ed );
	DIGEST_STEP( DIGEST_G, a, b, c, d, x[13], 5, 0xa9e3e905 );
	DIGEST_STEP( DIGEST_G, d, a, b, c, x[2], 9, 0xfcefa3f8 );
	DIGEST_STEP( DIGEST_G, c, d, a, b, x[7], 14, 0x676f02d9 );
	DIGEST_STEP( DIGEST_G, b, c, d, a, x[12], 20, 0x8d2a4c8a );

	DIGEST_STEP( DIGEST_H, a, b, c, d, x[5], 4, 0xfffa3942 );
	DIGEST_STEP( DIGEST_H, d, a, b, c, x[8], 11, 0x8771f681 );
	DIGEST_STEP( DIGEST_H, c, d, a, b, x[11], 16, 0x6d9d6122 );
	DIGEST_STEP( DIGEST_H, b, c, d, a, x[14], 23, 0xfde5380c );
	DIGEST_STEP( DIGEST_H, a, b, c, d, x[1], 4, 0xa4beea44 );
	DIGEST_STEP( DIGEST_H, d, a, b, c, x[4], 11, 0x4bdecfa9 );
	DIGEST_STEP( DIGEST_H, c, d, a, b, x[7], 16, 0xf6bb4b60 );
	DIGEST_STEP( DIGEST_H, b, c, d, a, x[10], 23, 0xbebfbc70 );
	DIGEST_STEP( DIGEST_H, a, b, c, d, x[13], 4, 0x289b7ec6 );
	DIGEST_STEP( DIGEST_H, d, a, b, c, x[0], 11, 0xeaa127fa );
	DIGEST_STEP( DIGEST_H, c, d, a, b, x[3], 16, 0xd4ef3085 );
	DIGEST_STEP( DIGEST_H, b, c, d, a, x[6], 23, 0x04881d05 );
	DIGEST_STEP( DIGEST_H, a, b, c, d, x[9], 4, 0xd9d4d039 );
	DIGEST_STEP( DIGEST_H, d, a, b, c, x[12], 11, 0xe6db99e5 );
	DIGEST_STEP( DIGEST_H, c, d, a, b, x[15], 16, 0x1fa27cf8 );
	DIGEST_STEP( DIGEST_H, b, c, d, a, x[2], 23, 0xc4ac5665 );

	DIGEST_STEP( DIGEST_I, a, b, c, d, x[0], 6, 0xf4292244 );
	DIGEST_STEP( DIGEST_I, d, a, b, c, x[7], 10, 0x432aff97 );
	DIGEST_STEP( DIGEST_I, c, d, a, b, x[14], 15, 0xab9423a7 );
	DIGEST_STEP( DIGEST_I, b, c, d, a, x[5], 21, 0xfc93a039 );
	DIGEST_STEP( DIGEST_I, a, b, c, d, x[12], 6, 0x655b59c3 );
	DIGEST_STEP( DIGEST_I, d, a, b, c, x[3], 10, 0x8f0ccc92 );
	DIGEST_STEP( DIGEST_I, c, d, a, b, x[10], 15, 0xffeff47d );
	DIGEST_STEP( DIGEST_I, b, c, d, a, x[1], 21, 0x85845dd1 );
	DIGEST_STEP( DIGEST_I, a, b, c, d, x[8], 6, 0x6fa87e4f );
	DIGEST_STEP( DIGEST_I, d, a, b, c, x[15], 10, 0xfe2ce6e0 );
	DIGEST_STEP( DIGEST_I, c, d, a, b, x[6], 15, 0xa3014314 );
	DIGEST_STEP( DIGEST_I, b, c, d, a, x[13], 21, 0x4e0811a1 );
	DIGEST_STEP( DIGEST_I, a, b, c, d, x[4], 6, 0xf7537e82 );
	DIGEST_STEP( DIGEST_I, d, a, b, c, x[11], 10, 0xbd3af235 );
	DIGEST_STEP( DIGEST_I, c, d, a, b, x[2], 15, 0x2ad7d2bb );
	DIGEST_STEP( DIGEST_I, b, c, d, a, x[9], 21, 0xeb86d391 );

	state[0] += a;
	state[1] += b;
	state[2] += c;
	state[3] += d;

	fn_006c1460( (unsigned char*) x, 0, sizeof( x ) );
}
