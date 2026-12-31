//	WONAPI__TimerThread.h: the timer thread and its timer tables, shared by fn_006E2000.cpp and
//	fn_006E0000.cpp.
// Evidence:  rtti (TimerThread; the names of the helper classes are not known)

#ifndef WONAPI__TimerThread_h
#define WONAPI__TimerThread_h 1

#include <functional>
#include <memory>
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_005d9200_object.h"
#include "unsorted/fn_0060ac82_tree.h"
#include "unsorted/tObject_006e36a0.h"
#include "unsorted/WONAPI__Thread.h"

// HYPOTHESIS: the library's tree (<xtree>), as far as the timer table's constructor and destructor
// expand it; the two trees share one copy of _Init, 0x006e4800.
class fn_006e4800_tree
{
public:
	explicit fn_006e4800_tree( const std::less<unsigned long>& compare, bool multi,
		const std::allocator<long>& allocator = std::allocator<long>() )
		: mAllocator( allocator ), mCompare( compare ), mMulti( multi )
	{
		fn_006e4800();
	}
	void fn_006e4800();
	void _Freenode( void* node ) { mAllocator.deallocate( node, 1 ); }
	void freeNodes()
	{
		_Freenode( mHead );
		mHead = 0, mSize = 0;
		_Freenode( mNil );
		mNil = 0;
	}

	std::allocator<long> mAllocator;
	std::less<unsigned long> mCompare;
	void* mHead;
	void* mNil;
	bool mMulti;
	unsigned int mSize;
};

// HYPOTHESIS: the timer table's first tree: the timers by time, several of them under one time. Its
// range erase is 0x005d9329, claimed on this layout's other declaration.
class fn_006e28e0_timers : public fn_006e4800_tree
{
public:
	fn_006e28e0_timers() : fn_006e4800_tree( std::less<unsigned long>(), true ) {}
	~fn_006e28e0_timers()
	{
		fn_005d9281_tree* tree = (fn_005d9281_tree*)this;
		tree->fn_005d9329( tree->begin(), tree->end() );
		freeNodes();
	}
	fn_0060ac82_tree::iterator begin() { return ( (fn_0060ac82_tree*)this )->begin(); }
	fn_0060ac82_tree::iterator end() { return ( (fn_0060ac82_tree*)this )->end(); }
};

// HYPOTHESIS: its second tree: the timers by object. Its range erase is 0x005d939d.
class fn_006e28e0_objects : public fn_006e4800_tree
{
public:
	fn_006e28e0_objects() : fn_006e4800_tree( std::less<unsigned long>(), false ) {}
	~fn_006e28e0_objects()
	{
		fn_005d92b9_object* tree = (fn_005d92b9_object*)this;
		tree->fn_005d939d( tree->begin(), tree->end() );
		freeNodes();
	}
	fn_0060ac82_tree::iterator end() { return ( (fn_0060ac82_tree*)this )->end(); }
};

// HYPOTHESIS: the timer table (0x006e3830 copies one into another): the two trees, and whether one
// time may have several timers.
class fn_006e28e0_object
{
public:
	fn_006e28e0_object() { m28 = true; }
	~fn_006e28e0_object();

	// HYPOTHESIS: takes an object's timer out of both trees; inline, 0x006e2e90 expands it.
	bool fn_remove( const fn_006e0700_ref& object )
	{
		fn_0060ac82_tree::iterator it = ( (fn_0060ac82_tree*)&m14 )->FUN_006d3a60( (const unsigned long&)object );
		if ( it == m14.end() )
			return false;
		( (tObject_006e36a0*)this )->FUN_006e36a0( ( (fn_005d9441_tree::node*)it._Mynode() )->_Value.second );
		return true;
	}

	// Put an object's timer into both trees; inline, defined in fn_006E0000.cpp, where 0x006e2bd0
	// expands them.
	void fn_insert( const unsigned long& time, const fn_006e0700_ref& object );
	void fn_insert_value( unsigned long time, const fn_006e0700_ref& object );

	fn_006e28e0_timers m00;
	fn_006e28e0_objects m14;
	bool m28;
};

#ifdef WONAPI_TIMERTHREAD_DESTRUCTOR	// MATCH-ONLY: for the unit of 0x006e2a10
// MATCH-ONLY: the timer thread's two tables are fn_006e28e0_object too; its destructor is written
// apart for them, because 0x006e2a10 expands it with the library's functions called, where 0x006e28e0
// has those expanded.
class fn_006e2a10_timers : public fn_006e4800_tree
{
public:
	fn_006e2a10_timers() : fn_006e4800_tree( std::less<unsigned long>(), true ) {}
	~fn_006e2a10_timers() { ( (fn_005d9281_tree*)this )->fn_005d9281_tree::~fn_005d9281_tree(); }
	fn_0060ac82_tree::iterator begin() { return ( (fn_0060ac82_tree*)this )->begin(); }
	fn_0060ac82_tree::iterator end() { return ( (fn_0060ac82_tree*)this )->end(); }
};

class fn_006e2a10_objects : public fn_006e4800_tree
{
public:
	fn_006e2a10_objects() : fn_006e4800_tree( std::less<unsigned long>(), false ) {}
	~fn_006e2a10_objects() { ( (fn_005d92b9_object*)this )->fn_005d92b9_object::~fn_005d92b9_object(); }
};

class fn_006e2a10_table
{
public:
	fn_006e2a10_table() { m28 = true; }
	~fn_006e2a10_table();

	bool fn_remove( const fn_006e0700_ref& object ) { return ( (fn_006e28e0_object*)this )->fn_remove( object ); }

	fn_006e2a10_timers m00;
	fn_006e2a10_objects m14;
	bool m28;
};
#endif

// HYPOTHESIS: a critical section that sets itself up and deletes itself; its name is not known.
class fn_006e27b0_section
{
public:
	fn_006e27b0_section() { ::InitializeCriticalSection( &m00 ); }
	~fn_006e27b0_section() { ::DeleteCriticalSection( &m00 ); }

	CRITICAL_SECTION m00;
};

// The name is the executable's (RTTI); its members' are not known.
namespace WONAPI { class TimerThread : public WONAPI::Thread
	{
	public:
		TimerThread();
		virtual void fn_vfunction0();
		virtual ~TimerThread();
		virtual void fn_vfunction2();
		void fn_006e2bd0( fn_006e0520_owner* owner, DWORD time );
		void fn_006e2e90( fn_006e0520_owner* owner );

		fn_006e27b0_section m18;
#ifdef WONAPI_TIMERTHREAD_DESTRUCTOR
		fn_006e2a10_table m30;
		fn_006e2a10_table m5c;
#else
		fn_006e28e0_object m30;
		fn_006e28e0_object m5c;
#endif
		DWORD m88;
	};
}

// The name the functions below use for it.
typedef WONAPI::TimerThread fn_006e27b0_object;

#endif	// WONAPI__TimerThread_h
