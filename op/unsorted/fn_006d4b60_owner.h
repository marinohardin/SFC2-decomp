//	fn_006d4b60_owner.h: the class of fn_006D4000.cpp and fn_006D5000.cpp that keeps a lobby
//	connection, and what it holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d4b60_owner_h
#define fn_006d4b60_owner_h 1

#include "unsorted/fn_006dc5d0_Tree.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e0530_lock.h"
#include "unsorted/fn_0046de63_Object.h"

class fn_006d4b60_owner;

// HYPOTHESIS: a counted pointer, the count at +4 of the object; the original expands its release.
template< class T > class fn_006d4b60_ref
{
public:
	static T* addref( T* object )
	{
		return object ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 ), object ) : 0;
	}
	fn_006d4b60_ref() : m_00( 0 ) {}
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

// HYPOTHESIS: the operation that makes the connection; its result is the object at +0x119c.
class fn_006d4b60_operation : public fn_006e0520_owner
{
public:
	fn_006d4b60_operation( fn_006d4b60_owner* owner );	// 0x006d8110
	const fn_006d4b60_ref< fn_0046de63_Object >& object() const { return field_119c; }
	int result() const { return m30; }

	char m_3c[ 0x119c - 0x3c ];
	fn_006d4b60_ref< fn_0046de63_Object > field_119c;
	char m_11a0[ 0x11c8 - 0x11a0 ];
};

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
};

#endif	// fn_006d4b60_owner_h
