//	fn_006d8230_members.h: what WONAPI::ServerRequestOp and GetCertOp hold, with the destructors
//	that 0x006d8230 expands. Read by unsorted/fn_006d4b60_owner.h for unsorted/fn_006D8000.cpp.
// Evidence:  calls (original names and file unknown)

#ifndef fn_006d8230_members_h
#define fn_006d8230_members_h 1

#include <list>
#define WONAPI_SERVEROP_DTOR_DECLARED
#include "unsorted/WONAPI__ServerOp.h"
#include "unsorted/fn_005d6a66_value.h"
#include "unsorted/fn_006dc5c0_tree.h"
#define FN_006D9A90_KEYED_CONSTRUCTOR
#include "unsorted/fn_006d9a90_keyed.h"
#include "unsorted/tElement_006dbc40.h"

// Defined in unsorted/fn_0045092A.cpp (0x00450bff).
template<> std::list<int>::iterator std::list<int>::erase( iterator _F, iterator _L );

// HYPOTHESIS: a list; its element is not known.
// MATCH-ONLY: the library's ~list on the two functions the original shares: the begin() of its trees
// (0x006dc5c0) and the range erase of std::list<int> (0x00450bff), each through a pointer to the
// member, or VC6 expands it.
class fn_006d8230_list
{
public:
	~fn_006d8230_list()
	{
		typedef std::list<int> tList;
		typedef tList::iterator (tList::*iErase)( tList::iterator, tList::iterator );
		typedef fn_006dc5c0_tree::iterator (fn_006dc5c0_tree::*iBegin)();
		iErase erase = &tList::erase;
		iBegin begin = &fn_006dc5c0_tree::begin;
		tList::iterator last( reinterpret_cast< tList::iterator& >( m_04 ) );
		( reinterpret_cast< tList* >( this )->*erase )( reinterpret_cast< const tList::iterator& >(
			( reinterpret_cast< fn_006dc5c0_tree* >( this )->*begin )() ), last );
		operator delete( m_04 );
		m_04 = 0, m_08 = 0;
	}

	long m_00;	// the allocator
	void* m_04;	// the head
	unsigned long m_08;	// the size
};

// HYPOTHESIS: a counted pointer that 0x005d6a66 releases.
class fn_006d8230_value
{
public:
	~fn_006d8230_value() { reinterpret_cast< fn_005d6a66_value* >( this )->fn_005d6a66(); }

	fn_0046de63_Object* m_00;
};

// HYPOTHESIS: the counted pointer of fn_006d4b60_owner.h, whose destructor calls the release
// (0x0046de63) where its assignment expands it.
class fn_006d8230_ref
{
public:
	~fn_006d8230_ref()
	{
		if( m_00 )
			m_00->fn_0046de63();
	}
	void set( fn_0046de63_Object* object )
	{
		reinterpret_cast< fn_006d4b60_ref< fn_0046de63_Object >* >( this )->set( object );
	}

	fn_0046de63_Object* m_00;
};

#endif	// fn_006d8230_members_h
