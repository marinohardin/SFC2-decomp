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

// MATCH-ONLY: unsorted/fn_006D8000.cpp sets the switch to see the real base and the members, from
// which the compiler makes GetCertOp's destructor; the other units only call it.
#ifdef WONAPI_GETCERTOP_MEMBERS
#include "unsorted/fn_006d8230_members.h"
#define WONAPI_SERVERREQUESTOP_BASE WONAPI::ServerOp
// MATCH-ONLY: unsorted/fn_006E4000.cpp sets this one: DetectFirewallOp's destructor expands those of
// the pointers and the list, where GetCertOp's calls them.
#elif defined( WONAPI_SERVERREQUESTOP_EXPANDED )
#include <list>
#include "unsorted/WONAPI__ServerOp.h"
#define WONAPI_SERVERREQUESTOP_BASE WONAPI::ServerOp
class tThread;
// The list's step (0x006e3ce0) and its erase of one element (0x006dd880), which the original shares
// between its lists.
typedef std::list< tThread* > fn_006e3ce0_list;
template<> fn_006e3ce0_list::iterator fn_006e3ce0_list::iterator::operator++( int );
template<> std::list< tThread* >::iterator std::list< tThread* >::erase( iterator _P );
// MATCH-ONLY: the library's range erase, its step _F++ through a pointer to the member, or VC6
// expands it.
template<> inline std::list< tThread* >::iterator std::list< tThread* >::erase( iterator _F, iterator _L )
{
	typedef fn_006e3ce0_list::iterator tIterator;
	typedef tIterator (tIterator::*iStep)( int );
	iStep step = &tIterator::operator++;
	while ( _F != _L )
		erase( ( _F.*step )( 0 ) );
	return ( _F );
}
#else
#define WONAPI_SERVERREQUESTOP_BASE fn_006e0520_owner
#endif

// Name from the exe's RTTI, which gives it the bases WONAPI::ServerOp, AsyncOpWithTracker and
// AsyncOp. HYPOTHESIS: fn_006e0520_owner stands for the last of them, whose members are claimed
// there; and the constructor takes the counted object as a plain pointer.
namespace WONAPI { class ServerRequestOp : public WONAPI_SERVERREQUESTOP_BASE
	{
	public:
		ServerRequestOp( fn_0046de63_Object* param_1 );	// 0x006dea40
#ifdef WONAPI_GETCERTOP_MEMBERS
		virtual ~ServerRequestOp() {}
		void fn_006df6d0();	// a slot of the vftable, called directly

	protected:
		char field_88[ 0x9c - 0x88 ];
		fn_006d8230_list field_9c;
		char field_a8[ 0xac - 0xa8 ];
		tElement_006dbc40 field_ac;
		char field_b0[ 0xd0 - 0xb0 ];
		fn_006d8230_value field_d0;
		fn_006d8230_ref field_d4;	// HYPOTHESIS: the request, a byte block
		fn_006d8230_ref field_d8;	// HYPOTHESIS: the reply, a byte block
#elif defined( WONAPI_SERVERREQUESTOP_EXPANDED )
		virtual ~ServerRequestOp() {}
		void fn_006df6d0();	// a slot of the vftable, called directly

	protected:
		char field_88[ 0x9c - 0x88 ];
		std::list< tThread* > field_9c;	// HYPOTHESIS: a list; its element is not known
		char field_a8[ 0xac - 0xa8 ];
		fn_006d4b60_ref< fn_0046de63_Object > field_ac;
		char field_b0[ 0xd0 - 0xb0 ];
		fn_006d4b60_ref< fn_0046de63_Object > field_d0;
		fn_006d4b60_ref< fn_0046de63_Object > field_d4;	// HYPOTHESIS: the request, a byte block
		// MATCH-ONLY: the reply read as bytes, the name the other units' layout has for it.
		__declspec( property( get = fn_reply ) ) char* field_d8;
		char* fn_reply() { return reinterpret_cast< char* >( &m_reply ); }
		fn_006d4b60_ref< fn_0046de63_Object > m_reply;	// HYPOTHESIS: the reply, a byte block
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
#ifndef WONAPI_GETCERTOP_MEMBERS
		virtual ~GetCertOp();	// 0x006d8230, the compiler's own
#endif
		void fn_006d8410();
		void fn_006d84e0();
		int fn_006d85d0();
		int fn_006d86d0();
		int fn_006d89e0();
		int fn_006d9740( fn_006e19b0_object& reader );
		int fn_006d8b90();
		int fn_006d8bc0( fn_006e19b0_object& reader );
		int fn_006d9870();
		const fn_006d4b60_ref< fn_0046de63_Object >& object() const { return field_119c; }
#if !defined( WONAPI_GETCERTOP_MEMBERS ) && !defined( WONAPI_SERVERREQUESTOP_EXPANDED )
		int result() const { return m30; }
#endif

	private:
		fn_006d4b60_ref< fn_0046de63_Object > field_dc;	// the owner
#ifdef WONAPI_GETCERTOP_MEMBERS
		__declspec( property( get = fn_keyed ) ) fn_006ed560_object& field_e0;
		fn_006ed560_object& fn_keyed() { return reinterpret_cast< fn_006ed560_object& >( m_keyed ); }
		fn_006d9a90_keyed m_keyed;
#else
		fn_006ed560_object field_e0;
#endif
		fn_006d4b60_ref< fn_0046de63_Object > field_1194;
		long field_1198;
		fn_006d4b60_ref< fn_0046de63_Object > field_119c;
#ifdef WONAPI_GETCERTOP_MEMBERS
		std::basic_string<unsigned char> field_11a0;
#else
		std::string field_11a0;
#endif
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
