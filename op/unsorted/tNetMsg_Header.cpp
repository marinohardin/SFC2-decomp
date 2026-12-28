// Unit:      unsorted/tNetMsg_Header.cpp
// Functions: 0x00431ea9 to 0x00431ee0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/tNetMsg_Header.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/c_004308b2.h"
#include "unsorted/fn_00432316_owner.h"
#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tNetMsg_kCueRecording.h"

// MATCH-ONLY: an inline reader, so the data is fetched before the header is built.
inline bool fn_00431ea9_is12(const unsigned char *aData)
{
	tNetMsg_Header header;
	header.mStreamFrom(aData);
	bool result = header.field_10 == 0x12;
	return result;
}

// HYPOTHESIS: whether the queued message's header has 0x12 at +0x10. The argument's class is
// not known; its getter is reached under the name 0x0058c2e1 has.
// FUNCTION: STARFLEETOP 0x00431ea9
bool __stdcall fn_00431ea9(void *aMessage)
{
	if (aMessage != 0)
	{
		return fn_00431ea9_is12((const unsigned char *)((nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse *)aMessage)->fn_0058c2e1());
	}
	return false;
}

// HYPOTHESIS: the map's entries (the table at 0x0083edd8) are the three fields in order.
// FUNCTION: STARFLEETOP 0x00431eda
const tNetMsg::tMapItem *tNetMsg_Header::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_Header, field_8),
		MAKE_NMMI(tNetMsg_Header, field_10),
		MAKE_NMMI(tNetMsg_Header, field_14),
		{	0, 0	}	// Terminator
	};
	return(map);
}

// HYPOTHESIS: the object behind field_8D00; slot 32 receives a packet, and the arguments' meaning
// is from the pushes only.
class fn_00431ee0_iface
{
public:
	virtual void fn_slot0();
	virtual void fn_slot1();
	virtual void fn_slot2();
	virtual void fn_slot3();
	virtual void fn_slot4();
	virtual void fn_slot5();
	virtual void fn_slot6();
	virtual void fn_slot7();
	virtual void fn_slot8();
	virtual void fn_slot9();
	virtual void fn_slot10();
	virtual void fn_slot11();
	virtual void fn_slot12();
	virtual void fn_slot13();
	virtual void fn_slot14();
	virtual void fn_slot15();
	virtual void fn_slot16();
	virtual void fn_slot17();
	virtual void fn_slot18();
	virtual void fn_slot19();
	virtual void fn_slot20();
	virtual void fn_slot21();
	virtual void fn_slot22();
	virtual void fn_slot23();
	virtual void fn_slot24();
	virtual void fn_slot25();
	virtual void fn_slot26();
	virtual void fn_slot27();
	virtual void fn_slot28();
	virtual void fn_slot29();
	virtual void fn_slot30();
	virtual void fn_slot31();
	virtual int fn_slot32( int *a, int b, int *aTo, int *aFrom, unsigned char *aBuffer, int aSize, unsigned long *aReceived );
};

// HYPOTHESIS: tNetControl's own vtable: slot 4 is 0x00433f49, which its header declares plain.
class fn_00431ee0_virtuals
{
public:
	virtual void fn_slot0();
	virtual void fn_slot1();
	virtual void fn_slot2();
	virtual void fn_slot3();
	virtual void fn_slot4( unsigned int n );
};

extern tEntityMgr g_008e1060;
extern int g_008fe934;
extern int g_008f5b38;
extern int g_008f5b84;
extern int g_008f59bc;

// MATCH-ONLY: 0x00431ea9 is claimed as a free __stdcall function, but the original loads this into
// ecx before it calls it. VC6 passes a structure on the stack to a __fastcall function.
struct fn_00431ea9_argument
{
	void *fMessage;
};
typedef bool ( __fastcall *fn_00431ea9_call )( tNetControl *self, fn_00431ea9_argument aMessage );

// HYPOTHESIS: receives every packet that has arrived, splits it into its messages (each after its
// size in two bytes) and queues them; then queues the messages of a recording that is played.
// FUNCTION: STARFLEETOP 0x00431ee0
void tNetControl::fn_00431ee0()
{
	unsigned long received = 1;
	int from;
	int to;
	int kind;
	int result = ( (fn_00431ee0_iface *)field_8D00 )->fn_slot32( &kind, g_008f5b38, &to, &from, field_12, 0x2ee0, &received );
	field_8CB4 += received;
	while( result == 0 && received != 0 )
	{
		unsigned long pos = 0;
		while( pos < received )
		{
			const unsigned short *head = (unsigned short *)&field_12[ pos ];
			pos += 2;
			unsigned short size = *head;
			unsigned char *buffer = &field_12[ pos ];
			c_004308b2 *block = fn_004308b2( size, buffer );
			bool keep = false;
			if( g_0090b670.m00 == 2 )
			{
				fn_00431ea9_argument message;
				message.fMessage = block;
				if( ( (fn_00431ea9_call)fn_00431ea9 )( this, message ) )
					keep = true;
			}
			if( g_0090b670.m00 == 2 && keep != true )
			{
				if( block )
					delete block;
			}
			else
			{
				block->fn_0043080d( &g_008f5b40[ 0 ] );
				if( from != g_008f5b84 )
				{
					( (tMetaClientMapQueue *)block )->fn_005e8efe();
					const unsigned char *data = (const unsigned char *)&( (tMetaClientMapQueue *)block )->fn_0058c2e1();
					// The message's time, copied byte by byte: VC6 turns the loop into two movsd.
					double time;
					for( int i = 0; i < sizeof( time ); i++ )
						( (unsigned char *)&time )[ i ] = data[ i ];
					double now = ( (fn_00432316_owner *)this )->fn_00432316();
					if( time > now )
					{
						tNetMsg_Header header;
						header.mStreamFrom( data );
						if( header.field_10 != 4 )
						{
							if( header.field_10 == 0x2f && field_8D38 + 7000.0 < now )
							{
								field_8D38 = now;
								gNetControl.fn_00433f3e();
							}
						}
						else if( g_008e1060.fn_00423735( header.field_14 ) || g_008e1060.fn_0042370f( header.field_14 ) == fn_004324ab() )
						{
							int early = (int)( time - (unsigned long)g_008fe934 );
							( (fn_00431ee0_virtuals *)this )->fn_slot4( early );
						}
					}
				}
				if( g_0090b670.m00 == 1 )
				{
					unsigned long length = size;
					g_0090b670.fn_00458687( &length, (char *)buffer );
				}
				if( block )
				{
					tNetMsg_Header header;
					const unsigned char *data = (const unsigned char *)&( (tMetaClientMapQueue *)block )->fn_0058c2e1();
					data += header.mStreamFrom( data );
					if( header.field_10 == 0x6c )
					{
						tNetMsg_kCueRecording msg;
						msg.mStreamFrom( data );
						gNetControl.fn_004343b4( msg.fField8.mCharStr( 0 ), "DefaultMap", msg.fField4 );
					}
				}
			}
			pos += size;
		}
		received = 1;
		result = ( (fn_00431ee0_iface *)field_8D00 )->fn_slot32( &kind, g_008f5b38, &to, &from, field_12, 0x2ee0, &received );
		field_8CB4 += received;
	}
	if( g_0090b670.m00 == 2 )
	{
		while( (unsigned int)g_008f59bc < 20 && !g_0090b670.fn_004586b6() )
		{
			unsigned long size = 1;
			unsigned char *buffer = &field_12[ 0x2ee0 ];
			g_0090b670.fn_00458648( &size, (char *)buffer );
			c_004308b2 *block = fn_004308b2( size, buffer );
			block->fn_0043080d( &g_008f5b40[ 0 ] );
		}
	}
}
