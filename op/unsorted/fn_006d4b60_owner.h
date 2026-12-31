//	fn_006d4b60_owner.h: the class of fn_006D4000.cpp and fn_006D5000.cpp that keeps a lobby
//	connection, and what it holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d4b60_owner_h
#define fn_006d4b60_owner_h 1

#include "unsorted/fn_006dc5d0_Tree.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e0530_lock.h"
#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_006ed560_object.h"

class fn_006d4b60_owner;
class fn_006e19b0_object;

// HYPOTHESIS: a counted pointer, the count at +4 of the object; the original expands its release.
template< class T > class fn_006d4b60_ref
{
public:
	static T* addref( T* object )
	{
		return object ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 ), object ) : 0;
	}
	fn_006d4b60_ref() : m_00( 0 ) {}
	explicit fn_006d4b60_ref( T* object ) : m_00( addref( object ) ) {}
	fn_006d4b60_ref( const fn_006d4b60_ref& other ) :
		m_00( addref( other.m_00 ) )
	{
	}
	~fn_006d4b60_ref()
	{
		if( m_00 )
			release( m_00 );
	}
	T* get() const { return m_00; }
	void clear()
	{
		if( m_00 != 0 )
		{
			if( m_00 )
				release( m_00 );
			m_00 = 0;
		}
	}
	// MATCH-ONLY: the assignment where the original calls the release (0x0046de63).
	void assign( T* object )
	{
		if( m_00 != object )
		{
			if( m_00 )
				reinterpret_cast< fn_0046de63_Object* >( m_00 )->fn_0046de63();
			m_00 = object ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 ), object ) : 0;
		}
	}
	// The assignment where the original expands the release.
	void set( T* object )
	{
		if( m_00 != object )
		{
			if( m_00 )
				release( m_00 );
			m_00 = addref( object );
		}
	}
	static void release( T* object )
	{
		if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
			delete object;
	}

	T* m_00;
};

// HYPOTHESIS: an operation that waits for the connection; it is given the connection's object.
class fn_006d4b60_waiter : public fn_006e0520_owner
{
public:
	fn_006d4b60_ref< fn_0046de63_Object > field_3c;
};

// HYPOTHESIS: a counted pointer at +0xd8, read under the lock at +8; the class is not known.
class fn_006d58c0_owner
{
public:
	fn_006d4b60_ref< fn_0046de63_Object > fn_006d58c0();

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0xd8 - 0x20 ];
	fn_006d4b60_ref< fn_0046de63_Object > field_d8;
};

// Name from the exe's RTTI, which gives it the bases WONAPI::ServerOp, AsyncOpWithTracker and
// AsyncOp. HYPOTHESIS: fn_006e0520_owner stands for the last of them, whose members are claimed
// there; and the constructor takes the counted object as a plain pointer.
#ifdef WONAPI_SERVERREQUESTOP_MEMBERS	// MATCH-ONLY: for the unit of 0x006e8fb0, which expands the destructor
#define WONAPI_SERVEROP_DTOR_DECLARED
#include "unsorted/WONAPI__ServerOp.h"
#include "unsorted/fn_005d6a66_value.h"
#include "unsorted/tElement_006dbc40.h"
#include <list>

// HYPOTHESIS: a counted pointer that is released through 0x005d6a66.
class fn_006e8fb0_ref
{
public:
	~fn_006e8fb0_ref() { m_00.fn_005d6a66(); }

	fn_005d6a66_value m_00;
};
#define WONAPI_SERVERREQUESTOP_BASE WONAPI::ServerOp
#else
#define WONAPI_SERVERREQUESTOP_BASE fn_006e0520_owner
#endif

namespace WONAPI { class ServerRequestOp : public WONAPI_SERVERREQUESTOP_BASE
	{
	public:
		ServerRequestOp( fn_0046de63_Object* param_1 );	// 0x006dea40
#ifdef WONAPI_SERVERREQUESTOP_MEMBERS
		virtual ~ServerRequestOp() {}	// 0x005d8ff5

	protected:
		// HYPOTHESIS: the types of the members, from the calls that destroy them.
		char field_88[ 0x9c - 0x88 ];
		std::list< unsigned long > field_9c;	// HYPOTHESIS: the element is one word without a destructor
		char field_a8[ 0xac - 0xa8 ];
		tElement_006dbc40 field_ac;
		char field_b0[ 0xd0 - 0xb0 ];
		fn_006e8fb0_ref field_d0;
		SmartPtr< fn_0046de63_Object > field_d4;	// HYPOTHESIS: the request, a byte block
		SmartPtr< fn_0046de63_Object > field_d8;	// HYPOTHESIS: the reply, a byte block
#else
		virtual ~ServerRequestOp();

	protected:
		char field_3c[ 0xd4 - 0x3c ];
		fn_006d4b60_ref< fn_0046de63_Object > field_d4;	// HYPOTHESIS: the request, a byte block
		char field_d8[ 0xdc - 0xd8 ];
#endif
	};
}

// The operation that makes the connection; name from the exe's RTTI, by the vftable its constructor
// stores. HYPOTHESIS: the types of the members; its result is the object at +0x119c.
namespace WONAPI { class GetCertOp : public WONAPI::ServerRequestOp
	{
	public:
		GetCertOp( fn_006d4b60_owner* owner );
		virtual ~GetCertOp();	// 0x006d8230
		int fn_006d85d0();
		int fn_006d86d0();
		int fn_006d89e0();
		int fn_006d9740( fn_006e19b0_object& reader );
		const fn_006d4b60_ref< fn_0046de63_Object >& object() const { return field_119c; }
#ifndef WONAPI_SERVERREQUESTOP_MEMBERS
		int result() const { return m30; }
#endif

	private:
		fn_006d4b60_ref< fn_0046de63_Object > field_dc;	// the owner
		fn_006ed560_object field_e0;
		fn_006d4b60_ref< fn_0046de63_Object > field_1194;
		long field_1198;
		fn_006d4b60_ref< fn_0046de63_Object > field_119c;
		std::string field_11a0;
		std::wstring field_11b0;
		bool field_11c0;
		int field_11c4;	// the step the operation is at
	};
}

typedef WONAPI::GetCertOp fn_006d4b60_operation;

// MATCH-ONLY: the library's clear, over the range erase the original calls (0x006dc5d0).
class fn_006d4b60_tree : public fn_006dc5d0_Tree
{
public:
	void clear() { fn_006dc5d0( begin(), end() ); }
};

// HYPOTHESIS: the class of 0x006d4b60 to 0x006d4ee0, 0x006d5090 and 0x006d5240: a lock, a set of
// waiting operations and the two operations that run. Its name and first members are not known.
class fn_006d4b60_owner
{
public:
	void fn_006d4b60( fn_006e0520_owner* ended );
	void fn_006d4d60( fn_006e0520_owner* op );
	void fn_006d4e50();
	void fn_006d4ee0();
	void fn_006d5090( int a1, int a2 );
	int fn_006d5240( int a1 );

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	fn_006d4b60_tree field_20;
	fn_006d4b60_ref< fn_006e0520_owner > field_34;
	fn_006d4b60_ref< fn_006e0520_owner > field_38;
	int field_3c;
	bool field_40;
	char m_41[ 0x5c - 0x41 ];
	class fn_006d7360_owner* field_5c;	// HYPOTHESIS: the certificates the second operation is timed by
};

#endif	// fn_006d4b60_owner_h
