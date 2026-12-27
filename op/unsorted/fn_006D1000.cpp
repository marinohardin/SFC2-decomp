// Unit:      unsorted/fn_006D1000.cpp
// Functions: 0x006d1030 to 0x006d1fa0, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_RECVMSGOP_MEMBERS
#define TREF_006E15B0_EXPANDED
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006d3ad0_Tree.h"
#include "unsorted/fn_006e3730_object.h"
#include "unsorted/fn_006e0520_owner.h"

// Name from the exe's RTTI. HYPOTHESIS: 0x006cde10 is its member (it stands among the class's
// functions and is called on an operation's socket); the parameter's and the result's types.
namespace WONAPI { class AsyncSocket
	{
	public:
		int fn_006cde10( tRef_006e15b0& message );
	};
}

// Keeps the received bytes as the message and passes it to the socket.
// HYPOTHESIS: not exact: the original copies this to ebx after the push of the first call's
// argument, this before it.
// FUNCTION: STARFLEETOP 0x006d1030
int WONAPI::RecvMsgOp::fn_006d1030()
{
	field_9c = fn_006ced70();
	return reinterpret_cast< WONAPI::AsyncSocket* >( field_4c.get() )->fn_006cde10( field_9c );
}

// HYPOTHESIS: an object that runs a thread of its own; the slots' meaning follows from their
// callers here. The second slot is called with 1 and no test for null.
class fn_006d1450_object
{
public:
	virtual void fn_vfunction0();
	virtual void fn_vfunction1( int flag );
	virtual void fn_vfunction2();
	virtual void fn_vfunction3( fn_006e0520_owner* op );

	long field_04;
	long field_08;
	HANDLE field_0c;
	DWORD field_10;
	bool field_14;
};

extern fn_006d1450_object* g_00c7ed84;

unsigned long fn_0073a7ea( void (*entry)( void* ), unsigned stack, void* argument );
void fn_006d1310( void* object );

// Sets the current object and starts its thread when asked to.
// FUNCTION: STARFLEETOP 0x006d12d0
void fn_006d12d0( bool start, fn_006d1450_object* object )
{
	g_00c7ed84 = object;
	if( start && object->field_14 )
	{
		object->field_14 = false;
		object->field_0c = reinterpret_cast< HANDLE >( fn_0073a7ea( fn_006d1310, 0, object ) );
	}
}

// Stops the current object's thread and ends the object.
// FUNCTION: STARFLEETOP 0x006d1450
void fn_006d1450()
{
	fn_006d1450_object* object = g_00c7ed84;
	g_00c7ed84 = 0;
	if( !object->field_14 )
	{
		object->field_14 = true;
		object->fn_vfunction2();
		if( ::GetCurrentThreadId() != object->field_10 )
			::WaitForSingleObject( object->field_0c, INFINITE );
	}
	object->fn_vfunction1( 1 );
}

// FUNCTION: STARFLEETOP 0x006d14c0
void fn_006d14c0( fn_006e0520_owner* op )
{
	if( g_00c7ed84 )
		g_00c7ed84->fn_vfunction3( op );
	else
		op->fn_006e0520();
}

// HYPOTHESIS: an operation derived from the class of 0x006e0520, with two more slots and a flag.
class fn_006d1500_operation : public fn_006e0520_owner
{
public:
	virtual void fn_vfunction3();
	virtual int fn_vfunction4();

	bool field_3c;
};

// Ends the operation's wait; false while it is still pending.
// FUNCTION: STARFLEETOP 0x006d1500
bool fn_006d1500( fn_006d1500_operation* op )
{
	if( op->m30 == 0x186a0 )
	{
		int result = op->fn_vfunction4();
		if( result != 0x186a1 )
		{
			op->field_3c = false;
			op->fn_006e0530( result );
		}
	}
	if( op->m30 != 0x186a0 )
	{
		op->field_3c = false;
		return true;
	}
	return false;
}

// Names from the exe's RTTI. HYPOTHESIS: the members and their names; the thread is the object
// 0x006d12d0 starts and 0x006d1450 stops.
namespace WONAPI { class Event
	{
	public:
		Event() { m_handle = ::CreateEventA( 0, FALSE, FALSE, 0 ); }
		virtual ~Event() { ::CloseHandle( m_handle ); }

		HANDLE m_handle;
	};
}

namespace WONAPI { class Thread
	{
	public:
		Thread();
		virtual ~Thread() {}

		Event m_event;
		HANDLE m_thread;
		DWORD m_threadId;
		bool m_stopped;
	};
}

// HYPOTHESIS: a thread class with a lock of its own.
// MATCH-ONLY: novtable, as the original stores no vftable of this class in its destructor. The
// macro puts it into the class's header line, which tools/manifest.py reads without it.
#define fn_006d16d0_thread __declspec(novtable) fn_006d16d0_thread
class fn_006d16d0_thread : public WONAPI::Thread {
#undef fn_006d16d0_thread
public:
	~fn_006d16d0_thread();

	CRITICAL_SECTION m_section;
};

// FUNCTION: STARFLEETOP 0x006d16d0
fn_006d16d0_thread::~fn_006d16d0_thread()
{
	::DeleteCriticalSection( &m_section );
}

// HYPOTHESIS: a library tree with the erase 0x006d2e00; its _Erase is 0x006d3ad0.
class fn_006d1700_tree : public fn_006d2e00_tree
{
public:
	void	fn_006d1700();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006d3ad0_Tree *)this)->fn_006d3ad0( (fn_006d3ad0_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006e3730_object *)&_Value( root ))->fn_006e3730( 0 );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				((fn_006d2e00_Tree *)this)->fn_006d2e00( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006d1700
void fn_006d1700_tree::fn_006d1700()
{
	destroy();
}

// The event starts unset and the thread stopped.
// FUNCTION: STARFLEETOP 0x006d1e00
WONAPI::Thread::Thread()
{
	m_stopped = true;
}
