//	fn_006e51b0_tracker.h: the critical section and the trees WONAPI::AsyncOpWithTracker holds, as
//	WONAPI::GetMOTDOp's destructor (0x006e51b0) destroys them.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e51b0_tracker_h
#define fn_006e51b0_tracker_h 1

#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006e4af0_object.h"

// HYPOTHESIS: the first tree of fn_005d9200_object.
// MATCH-ONLY: with its destructor (0x005d9281) inline, on the begin() the original's trees share
// (0x006dc5c0); fn_006e4af0_tree is the same with begin() expanded.
struct fn_006e51b0_tree
{
	typedef fn_0052e144_Node* iNode;

	// MATCH-ONLY: the shared begin() through a pointer to the member, or VC6 expands it; the place for
	// the iterator it returns is written as the argument it is in the code, or VC6 adds a copy.
	iNode* begin( iNode* result )
	{
		typedef fn_006dc5c0_tree::iterator (fn_006dc5c0_tree::*iBegin)();
		typedef iNode* (fn_006dc5c0_tree::*iBeginAt)( iNode* );
		iBeginAt first = reinterpret_cast< iBeginAt >( static_cast< iBegin >( &fn_006dc5c0_tree::begin ) );
		return ( reinterpret_cast< fn_006dc5c0_tree* >( this )->*first )( result );
	}
	fn_0052e144_Iterator end() { return fn_0052e144_Iterator( m_head ); }

	~fn_006e51b0_tree()
	{
		// The range erase (0x005d9329), given the nodes of its two iterators.
		typedef fn_005d9281_tree::iterator (fn_005d9281_tree::*iErase)( iNode, iNode );
		iErase erase = reinterpret_cast< iErase >( &fn_005d9281_tree::fn_005d9329 );
		iNode last = m_head;
		iNode place;
		iNode first = *begin( &place );
		( reinterpret_cast< fn_005d9281_tree* >( this )->*erase )( first, last );
		operator delete( m_head );
		m_head = 0, m_size = 0;
		operator delete( m_nil );
		m_nil = 0;
	}

	char m_00[ 0x04 ];
	fn_0052e144_Node* m_head;
	fn_0052e144_Node* m_nil;
	char m_0c[ 0x04 ];
	long m_size;
};

// HYPOTHESIS: fn_005d9200_object.
// MATCH-ONLY: with its destructor (0x005d9200) inline, which the original expanded here.
class fn_006e51b0_trees
{
public:
	~fn_006e51b0_trees()
	{
		fn_0052e144_Node* it;
		for ( m00.begin( &it ); it != m00.end().ptr; reinterpret_cast< fn_0052e144_Iterator& >( it ).fn_0052e144() )
			delete (fn_006e4af0_value*)it->value.m_04;
	}

	fn_006e51b0_tree m00;
	fn_005d92b9_object m14;
};

// HYPOTHESIS: the section and the trees it guards; the original name is not known.
class fn_006e51b0_tracker
{
public:
	fn_005d90f6_section field_00;
	fn_006e51b0_trees field_18;
};

#endif	// fn_006e51b0_tracker_h
