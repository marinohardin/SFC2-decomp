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
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0090bed8_type.h"

// HYPOTHESIS: the owner is tNetControl itself: the function reads that class's fields through ecx.
// It is not in tNetControl.h because three units declare 0x00432316 as a free function, and the
// cast of that name in fn_00434289.cpp's 0x00434439 does not compile beside a member.
class fn_00432316_owner : public tNetControl
{
public:
	unsigned long fn_00432316();
};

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
		field_8CEC = fn_0045d3ad_Object_m34( (fn_0045d3ad_Object *)&g_0090bed8 );
		field_8CE8 += (unsigned long)( ( now - field_8CE4 ) * field_8CEC );
		field_8CE4 = now;
		return field_8CE8;
	}
	return 0;
}

#include "unsorted/fn_0043240d_owner.h"
// The class is in unsorted/fn_0043240d_owner.h; empty lines keep the line numbers.
























// FUNCTION: STARFLEETOP 0x0043240d
int fn_0043240d_owner::fn_0043240d()
{
	int a = 0;
	int b;
	m_8d00->fn_slot10( &a, &b );
	return a;
}

#include "unsorted/fn_0043242e_owner.h"
// The class is in unsorted/fn_0043242e_owner.h; empty lines keep the line numbers.
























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

// FUNCTION: STARFLEETOP 0x004327a7
bool tNetControl::fn_004327a7( const char *name, const tString &a, const tString &b, const tString &c, const tString &d )
{
	tString s( "baud=" );
	bool r = false;
	s += a;
	s += " parity=";
	s += c;
	s += " data=";
	s += b;
	s += " stop=";
	s += d;
	int status;
	{
		fn_0060f640_str x( s.mCharStr( 0 ) );
		fn_0060f640_str y( name );
		status = ( (fn_004326aa_iface *)field_8D00 )->fn_slot35( &y, &x, 0 );
	}
	if ( status == 0 )
	{
		g_008f5b80 |= 4;
		r = true;
	}
	return r;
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

// FUNCTION: STARFLEETOP 0x0043290e
bool tNetControl::fn_0043290e( const tString &s )
{
	if ( !fn_0043268d() )
		return false;
	int r;
	{
		fn_0060f640_str a( ( (tString &)s ).mCharStr( 0 ) );
		fn_0060f640_str b( "DIRECTIP" );
		r = ( (fn_004326aa_iface *)field_8D00 )->fn_slot35( &b, &a, 0 );
	}
	if ( r != 0 )
		return false;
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

#include "unsorted/c_tNetControl_8CC4_entry.h"
#include "unsorted/fn_004345bf_elem.h"
#include "unsorted/tObject_0092deb4.h"

extern fn_0060f640_str g_008f5b08;	// HYPOTHESIS: the player's name

// MATCH-ONLY: the casts name the element of the vector whose range erase the linker kept (0x004345bf).
// FUNCTION: STARFLEETOP 0x004329af
std::vector< c_004329af_entry > *tNetControl::fn_004329af()
{
	if( field_8CC4.size() )
	{
		( (std::vector< fn_004345bf_elem > *)&field_8CC4 )->erase( (fn_004345bf_elem *)field_8CC4.begin(), (fn_004345bf_elem *)field_8CC4.end() );
	}
	g_008f5b08.fn_0060f810( ( (tString *)gObject_0092deb4->vfunction5() )->mCharStr( 0 ) );
	{
		fn_0060f640_str empty( 0 );
		field_8D00->fn_vtbl_78( &g_008f5b08, &empty );
	}
	{
		fn_0060f640_str name( "" );
		field_8D00->fn_vtbl_88( &field_8CC4, &name );
	}
	if( field_8CC4.size() )
	{
		return (std::vector< c_004329af_entry > *)&field_8CC4;
	}
	return 0;
}

extern const GUID g_007bb028;	// HYPOTHESIS: the null GUID

// HYPOTHESIS: a GUID whose first four bytes can also hold a number; the class and its name are
// not known.
class fn_00432c88_Object
{
public:
	fn_00432c88_Object( GUID aGuid = g_007bb028, unsigned long aNumber = 0 );
	// MATCH-ONLY: the original expands the constructor in 0x00432dca and calls its out-of-line copy
	// (0x00432c88) from 0x00432a9e; this build cannot do both with one constructor.
	inline fn_00432c88_Object( fn_eInlineTwin, GUID aGuid = g_007bb028, unsigned long aNumber = 0 );

	GUID	m_0;
};

#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/c_00432e26.h"
#include "unsorted/tObject_0040ce21.h"

void fn_007364c0( char *aDest, const char *aSource );

// HYPOTHESIS: a node of the list of sessions at field_8CC0, and the record 0x00432cea returns: the
// next node, the session's name, its id, two numbers and its settings.
class fn_00432dca_Object
{
public:
	fn_00432dca_Object();
	// MATCH-ONLY: the same twin for this constructor, which 0x00432a9e expands and 0x00432cea calls.
	fn_00432dca_Object( fn_eInlineTwin ) {}
	~fn_00432dca_Object() {}

	fn_00432dca_Object *	m_0;
	char					m_4[0xc8];
	fn_00432c88_Object		m_cc;
	short					m_dc;
	short					m_de;
	fn_004309ad_Object		m_e0;
};

// HYPOTHESIS: lists the sessions into the nodes of field_8CC0; false when slot 4 of field_8D00
// gives 0x16.
// FUNCTION: STARFLEETOP 0x00432a9e
bool tNetControl::fn_00432a9e( int n )
{
	static tObject_0040ce21 marker( "no pain, no gain" );

	fn_0043124e();
	fn_00432dca_Object *head = 0;
	fn_00432dca_Object *tail = 0;
	fn_005717f7_vector list;
	int result = field_8D00->fn_vtbl_10( 0x20000000, &list, n );
	if( result )
	{
		if( result == 0x16 )
			return false;
		else
			return true;
	}
	// The list is declared as fn_005717f7_vector for the name of its destructor.
	std::vector< c_00432e26 * > &records = *(std::vector< c_00432e26 * > *)&list;
	int count = records.size();
	std::vector< c_00432e26 * >::iterator it = records.begin();
	for( int i = 0; i < count; i++ )
	{
		fn_00432dca_Object *node = new fn_00432dca_Object( fn_kInlineTwin );
		if( !node )
			return true;
		c_00432e26 *record = *it;
		fn_007364c0( node->m_4, record->field_4.fn_0060f6d0() );
		node->m_cc.m_0 = record->field_10;
		it++;
		node->m_dc = record->field_24;
		node->m_de = record->field_26;
		node->m_e0 = *(fn_004309ad_Object *)record->field_28;
		node->m_0 = 0;
		if( head == 0 )
			head = node;
		else
			tail->m_0 = node;
		tail = node;
	}
	field_8CC0 = (int)head;
	while( !records.empty() )
	{
		delete records.back();
		// MATCH-ONLY: pop_back through the vector of pointers whose erase the linker kept (0x00603dee).
		( (std::vector< void * > *)&list )->pop_back();
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x00432c88
fn_00432c88_Object::fn_00432c88_Object( GUID aGuid, unsigned long aNumber )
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

// MATCH-ONLY: the inline twin of the constructor above, for 0x00432dca.
inline fn_00432c88_Object::fn_00432c88_Object( fn_eInlineTwin, GUID aGuid, unsigned long aNumber )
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

// FUNCTION: STARFLEETOP 0x00432cce
int tNetControl::fn_00432cce( bool *ready, int n )
{
	*ready = fn_00432a9e( n );
	return field_8CC0;
}

// FUNCTION: STARFLEETOP 0x00432cea
char *tNetControl::fn_00432cea()
{
	static fn_00432dca_Object session;

	c_00432e26 record;
	if( !field_8D00->fn_vtbl_30( g_008f5b38, &record ) )
	{
		fn_007364c0( session.m_4, record.field_4.fn_0060f6d0() );
		session.m_cc.m_0 = record.field_10;
		session.m_dc = record.field_24;
		session.m_de = record.field_26;
		session.m_e0 = *(fn_004309ad_Object *)record.field_28;
	}
	return (char *)&session;
}

// FUNCTION: STARFLEETOP 0x00432dca
fn_00432dca_Object::fn_00432dca_Object()
	: m_cc( fn_kInlineTwin )
{
}
