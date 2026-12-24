// Unit:      unsorted/fn_00432000.cpp
// Functions: 0x004321e7 to 0x00432e26, 32 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetControl.h"
#include "Common/Thread/Optex.h"
#include <string.h>
#include "unsorted/tMetaClientMapPanel.h"

#include "unsorted/fn_004321ef_owner.h"
// The class is in unsorted/fn_004321ef_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_0045849e_Object.h"







// FUNCTION: STARFLEETOP 0x004321ef
void fn_004321ef_owner::fn_004321ef(char a1)
{
	m_11 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004321f9_owner
{
public:
	char fn_004321f9();

	char	pad00[0x11];
	char	m_11;
};

// FUNCTION: STARFLEETOP 0x004321f9
char fn_004321f9_owner::fn_004321f9()
{
	return m_11;
}

#include "unsorted/fn_00430837_owner.h"
#include "unsorted/fn_004321fd_queue.h"
// The classes are in those headers; empty lines keep the line numbers.











// HYPOTHESIS: the queues of the players, by player number.
extern fn_004321fd_queue g_008f5b40[];
extern int g_008f5b38;
extern int g_008f5b84;

// HYPOTHESIS: the object behind field_8D00; slot 15 gives the sender, slot 31 sends a buffer.
class fn_004321fd_iface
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
	virtual int fn_slot15();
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
	virtual void fn_slot31( int a1, int a2, char * a3, int a4, int a5, int a6, int a7 );
};

// FUNCTION: STARFLEETOP 0x004321fd
void tNetControl::fn_004321fd( int n )
{
	bool done = false;
	do
	{
		int total = 0;
		tMetaClientMapQueue * p;
		int size;
		for( ;; )
		{
			if( (unsigned int)n > 0 )
			{
				p = g_008f5b40[ n ].m_0;
			}
			if( p == 0 )
			{
				done = true;
				break;
			}
			int limit = !fn_00432597() ? field_10 * 0x218 : field_10 * 0x5b4;
			if( total > limit )
			{
				break;
			}
			size = p->fn_005e8efe();
			if( (short)size != 0 )
			{
				char * buffer = (char *)this + 0x5dd2;
				memcpy( buffer + total, &size, 2 );
				total += 2;
				p->fn_0058c2e1();
				memcpy( buffer + total, &p->fn_0058c2e1(), (unsigned short)size );
				total += (unsigned short)size;
				tMetaClientMapQueue * current = p;
				p = *(tMetaClientMapQueue **)p;
				reinterpret_cast< fn_00430837_owner * >( current )->fn_00430837( &g_008f5b40[ n ] );
			}
			else
			{
				p = *(tMetaClientMapQueue **)p;
			}
		}
		int sender = reinterpret_cast< fn_004321fd_iface * >( field_8D00 )->fn_slot15();
		if( total > 0 )
		{
			reinterpret_cast< fn_004321fd_iface * >( field_8D00 )->fn_slot31( n, sender, (char *)this + 0x5dd2, total, 0, 2, g_008f5b38 );
		}
	}
	while( n == g_008f5b84 && !done );
}

extern char g_008f5b88;
extern int g_008fe934;
extern float g_0090bf0c;	// HYPOTHESIS: a time scale; its owner is not known

// HYPOTHESIS: the owner is tNetControl itself: the function reads that class's fields through ecx.
// It is not in tNetControl.h because three units declare 0x00432316 as a free function, and the
// cast of that name in fn_00434289.cpp's 0x00434439 does not compile beside a member.
class fn_00432316_owner : public tNetControl
{
public:
	unsigned long fn_00432316();
};

// HYPOTHESIS: not exact: the original stores the elapsed time for the fild after it stores
// field_8CEC, here the two stores are the other way round.
// FUNCTION: STARFLEETOP 0x00432316
unsigned long fn_00432316_owner::fn_00432316()
{
	if( g_008f5b88 == 1 )
	{
		if( g_0090b670.m00 != 2 )
		{
			if( field_8CD8 == 0 )
			{
				if( g_008fe934 == 0 )
				{
					field_8D00->fn_vtbl_24( g_008f5b38, &g_008fe934 );
				}
				return field_8CD4 - field_8CDC + g_008fe934;
			}
			return field_8CD4 - field_8CDC + field_8CD8;
		}

		unsigned long now;
		if( field_8CD8 == 0 )
		{
			if( g_008fe934 == 0 )
			{
				field_8D00->fn_vtbl_24( g_008f5b38, &g_008fe934 );
			}
			now = field_8CD4 + g_008fe934;
		}
		else
		{
			now = field_8CD4 - field_8CDC + field_8CD8;
		}
		field_8CE0 = now;
		float scale = g_0090bf0c;
		field_8CEC = scale;
		field_8CE8 += (int)( ( now - field_8CE4 ) * scale );
		field_8CE4 = now;
		return field_8CE8;
	}
	return 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043240d_member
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
	virtual void fn_slot10( int * a, int * b );
};

class fn_0043240d_owner
{
public:
	int fn_0043240d();

	char	pad00[0x8d00];
	fn_0043240d_member *	m_8d00;
};

// FUNCTION: STARFLEETOP 0x0043240d
int fn_0043240d_owner::fn_0043240d()
{
	int a = 0;
	int b;
	m_8d00->fn_slot10( &a, &b );
	return a;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043242e_member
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
	virtual void fn_slot10( int * a, int * b );
};

class fn_0043242e_owner
{
public:
	int fn_0043242e();

	char	pad00[0x8d00];
	fn_0043242e_member *	m_8d00;
};

// FUNCTION: STARFLEETOP 0x0043242e
int fn_0043242e_owner::fn_0043242e()
{
	int a;
	int b = 0;
	m_8d00->fn_slot10( &a, &b );
	return b;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043244f_elem
{
public:
	char	pad00[0xde];
	short	m_de;
};

extern int g_008f5b3c;
fn_0043244f_elem * fn_00432cea();

// FUNCTION: STARFLEETOP 0x0043244f
int fn_0043244f()
{
	if ( g_008f5b3c == 8 )
		return 1;
	fn_0043244f_elem * p = fn_00432cea();
	if ( p )
		return p->m_de;
	return 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern tOptex g_008fe8d8;
extern bool g_008f5b89;

// FUNCTION: STARFLEETOP 0x00432470
bool tNetControl::fn_00432470()
{
	g_008fe8d8.Enter();
	bool r = false;
	if ( g_008f5b89 )
	{
		g_008f5b89 = false;
		r = true;
	}
	g_008fe8d8.Leave();
	return r;
}

// The string class 0x0043263d assigns protocol names to: see fn_0060f640_str.h.
#include "unsorted/fn_0060f640_str.h"









// HYPOTHESIS: the object behind field_8D00; slot 1 fills the vector it is given.
class fn_004324db_iface
{
public:
	virtual void fn_slot0();
	virtual void fn_slot1( std::vector< c_004329af_entry > * a1 );
};

// HYPOTHESIS: the vector of ports 0x004329af returns.
extern std::vector< c_004329af_entry > g_008f5af8;

// HYPOTHESIS: the owner is a tNetControl whose member is not in the header; tells whether a number is the player number.
#include "unsorted/fn_0043249c_owner.h"





// FUNCTION: STARFLEETOP 0x0043249c
bool fn_0043249c_owner::fn_0043249c( int a1 )
{
	if( a1 == reinterpret_cast< tNetControl * >( this )->fn_004324ab() )
	{
		return true;
	}
	return false;
}

// HYPOTHESIS: a node of the list at field_8CB8: the next node first, then a value at +0x68 that is returned for the first node whose flag at +0x6d is set.
struct fn_004324ab_node
{
	fn_004324ab_node *	m_0;
	char	pad04[0x64];
	int	m_68;
	char	pad6c;
	char	m_6d;
};

extern int g_008f5b84;

// FUNCTION: STARFLEETOP 0x004324ab
int tNetControl::fn_004324ab()
{
	if ( fn_004317c3() )
		return g_008f5b84;
	fn_004324ab_node * p = (fn_004324ab_node *)field_8CB8;
	while ( p )
	{
		if ( p->m_6d )
			return p->m_68;
		p = p->m_0;
	}
	return 0;
}

// HYPOTHESIS: the owner is a tNetControl whose member is not in the header; it lists the ports into the nodes of field_8CBC.
class fn_004324db_owner
{
public:
	void fn_004324db();
};

// FUNCTION: STARFLEETOP 0x004324db
void fn_004324db_owner::fn_004324db()
{
	tNetControl * self = reinterpret_cast< tNetControl * >( this );
	self->fn_00431227();
	c_0043257a_node * head = 0;
	c_0043257a_node * tail = 0;
	reinterpret_cast< fn_004324db_iface * >( self->field_8D00 )->fn_slot1( &g_008f5af8 );
	int count = (int)g_008f5af8.size();
	for( int i = 0; i < count; i++ )
	{
		c_0043257a_node * node = new c_0043257a_node;
		if( node == 0 )
		{
			return;
		}
		node->name = (char *)g_008f5af8[ i ].fn_0060f6d0();
		node->next = 0;
		if( head == 0 )
		{
			head = node;
		}
		else
		{
			tail->next = node;
		}
		tail = node;
	}
	self->field_8CBC = (int)head;
}

// FUNCTION: STARFLEETOP 0x0043257a
c_0043257a_node * tNetControl::fn_0043257a()
{
	reinterpret_cast< fn_004324db_owner * >( this )->fn_004324db();
	return (c_0043257a_node *)field_8CBC;
}

// HYPOTHESIS: the owner is unknown (this is not used); names the protocol of a number into a string.
class fn_0043263d_owner
{
public:
	void fn_0043263d( int a1, fn_0060f640_str * a2 );
};

// FUNCTION: STARFLEETOP 0x0043258a
void tNetControl::fn_0043258a( int n )
{
	field_8D30 = n;
}

extern int g_008f5b3c;	// HYPOTHESIS: the network mode; 8 forces the flags below on

// FUNCTION: STARFLEETOP 0x00432597
bool tNetControl::fn_00432597()
{
	// MATCH-ONLY: field_8D30 is read as the bool the original kept there (tNetControl.h declares it unsigned char);
	// as an unsigned char it would be turned into 0/1 first.
	return ( g_008f5b3c == 8 ) ? true : *(bool *)&field_8D30;
}

// HYPOTHESIS: the object behind field_8D00; slot 2 takes the string and returns a status.
class fn_004325a9_iface
{
public:
	virtual void fn_slot0();
	virtual void fn_slot1();
	virtual int fn_slot2( fn_0060f640_str * a1 );
};

extern unsigned int g_008f5b80;	// HYPOTHESIS: a set of flags

// FUNCTION: STARFLEETOP 0x004325a9
bool tNetControl::fn_004325a9( int n )
{
	if( fn_0043268d() && g_008f5b3c == n )
	{
		return true;
	}
	*(bool *)&field_8D30 = false;
	fn_0060f640_str name;
	reinterpret_cast< fn_0043263d_owner * >( this )->fn_0043263d( n, &name );
	if( !reinterpret_cast< fn_004325a9_iface * >( field_8D00 )->fn_slot2( &name ) )
	{
		g_008f5b3c = n;
		g_008f5b80 = 2;
	}
	return fn_0043268d();
}

// FUNCTION: STARFLEETOP 0x0043263d
void fn_0043263d_owner::fn_0043263d( int a1, fn_0060f640_str * a2 )
{
	switch( a1 )
	{
	case 1:
		a2->fn_0060f810( "IPX" );
		break;
	case 2:
	case 5:
		a2->fn_0060f810( "IP" );
		break;
	case 3:
		a2->fn_0060f810( "Modem" );
		break;
	case 4:
		a2->fn_0060f810( "Serial" );
		break;
	case 6:
		a2->fn_0060f810( "DPSim" );
		break;
	case 8:
		a2->fn_0060f810( "Null" );
		break;
	}
}

extern unsigned int g_008f5b80;	// HYPOTHESIS: a set of flags

// FUNCTION: STARFLEETOP 0x0043268d
bool tNetControl::fn_0043268d()
{
	return ( g_008f5b80 >> 1 ) & 1;
}

// HYPOTHESIS: the owner is unknown; the function reads a global only.
// FUNCTION: STARFLEETOP 0x00432698
bool fn_00432698()
{
	return ( g_008f5b80 >> 2 ) & 1;
}

// FUNCTION: STARFLEETOP 0x004326a4
int tNetControl::fn_004326a4()
{
	return g_008f5b3c;
}

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the object behind field_8D00; slot 35 takes two of those strings and a flag, and returns a status.
class fn_004326aa_iface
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
	virtual void fn_slot32();
	virtual void fn_slot33();
	virtual void fn_slot34();
	virtual int fn_slot35( fn_0060f640_str * a, fn_0060f640_str * b, int c );
};

// FUNCTION: STARFLEETOP 0x004326aa
bool tNetControl::fn_004326aa( const tString & s, const tString * t )
{
	if ( !fn_0043268d() )
		fn_004325a9( 3 );
	char * p = ( (tString &)s ).mCharStr( 0 );
	int r;
	if ( t )
	{
		fn_0060f640_str a( ( (tString *)t )->mCharStr( 0 ) );
		fn_0060f640_str b( p );
		r = ( (fn_004326aa_iface *)field_8D00 )->fn_slot35( &b, &a, 0 );
	}
	else
	{
		fn_0060f640_str a( "HOST" );
		fn_0060f640_str b( p );
		r = ( (fn_004326aa_iface *)field_8D00 )->fn_slot35( &b, &a, 0 );
	}
	if ( r == 0 || r == 6 )
	{
		g_008f5b80 |= 4;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0043289d
bool tNetControl::fn_0043289d()
{
	{
		fn_0060f640_str a( 0 );
		fn_0060f640_str b( 0 );
		( (fn_004326aa_iface *)field_8D00 )->fn_slot35( &b, &a, 0 );
	}
	g_008f5b80 |= 4;
	return true;
}

// HYPOTHESIS: the owner is unknown; the member at +0x8d00 is an object of unknown class whose virtual function at slot 36 is forwarded.
class fn_004329a1_member
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
};

class fn_004329a1_owner
{
public:
	void fn_004329a1();

	char	pad00[0x8d00];
	fn_004329a1_member	*m_8d00;
};

// FUNCTION: STARFLEETOP 0x004329a1
void fn_004329a1_owner::fn_004329a1()
{
	m_8d00->vfunction36();
}

extern const GUID g_007bb028;	// HYPOTHESIS: the null GUID

// HYPOTHESIS: a GUID whose first four bytes can also hold a number; the class and its name are
// not known.
class fn_00432c88_Object
{
public:
	fn_00432c88_Object( GUID aGuid = g_007bb028, unsigned long aNumber = 0 );

	GUID	m_0;
};

// FUNCTION: STARFLEETOP 0x00432c88
inline fn_00432c88_Object::fn_00432c88_Object( GUID aGuid, unsigned long aNumber )
	: m_0( g_007bb028 )
{
	m_0.Data1 = 0;
	if( memcmp( &aGuid, &g_007bb028, sizeof( GUID ) ) )
	{
		m_0 = aGuid;
	}
	if( aNumber )
	{
		m_0.Data1 = aNumber;
	}
}

// MATCH-ONLY: 0x00432dca has the constructor at 0x00432c88 expanded in it, so it is inline;
// this emits the out-of-line copy. It has no address in the original and is never called.
#pragma inline_depth( 0 )
void fn_emit_fn_00432c88_Object()
{ fn_00432c88_Object object; }
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00432cce
int tNetControl::fn_00432cce( bool *ready, int n )
{
	*ready = fn_00432a9e( n );
	return field_8CC0;
}

#include "unsorted/fn_004309ad_Object.h"

// HYPOTHESIS: the record 0x00432cea returns; only the two members its constructor builds are known.
class fn_00432dca_Object
{
public:
	fn_00432dca_Object();

	char					pad00[0xcc];
	fn_00432c88_Object		m_cc;
	char					pad_dc[0x4];
	fn_004309ad_Object		m_e0;
};

// FUNCTION: STARFLEETOP 0x00432dca
fn_00432dca_Object::fn_00432dca_Object()
{
}
