//	tQueue.h: the Tiger queue template, named by the exe's vtables (tQueue<tVolume>,
//	tQueue<twIORequest> and others).

#ifndef tQueue_h
#define tQueue_h

#pragma once

// HYPOTHESIS: a queue of 12 bytes, a vtable pointer and two words cleared by the constructor, as
// tFSSession::tFSSession stores them; the class is named by the exe, its members are not.
// HYPOTHESIS: the queue links nodes of 12 bytes, a vtable pointer, the queued item's address and
// the next node, as tQueue::pop (STARFLEETOP 0x006202c0) and tFSSession::~tFSSession read them;
// the node class and its members are not named by the exe.
template <class tType>
class tQueue
{
public:
	class fn_QueueNode
	{
	public:
		// HYPOTHESIS: the node copies the item, as twIORequestQueue::mAdd (STARFLEETOP 0x00634810)
		// allocates the copy after storing the node's vtable.
		fn_QueueNode( tType &item ) { fItem = new tType( item ); fNext = 0; }
		virtual ~fn_QueueNode();

		tType			*fItem;		// +0x04
		fn_QueueNode	*fNext;		// +0x08
	};

	tQueue() { f_04 = 0; f_08 = 0; }
	virtual ~tQueue();

	// HYPOTHESIS: out of line in the exe, as tSession::mAddCookie calls it.
	void push( tType &item );

	void pop();

	fn_QueueNode	*f_04;	// head
	fn_QueueNode	*f_08;	// tail

	// The node under the name the exe's vtables give it (tQueue<tVolume>::tQueueObj and others).
	// HYPOTHESIS: the same class as fn_QueueNode above, which the matched code still uses; the
	// original has one class, so the two are to be merged under this name.
	class tQueueObj
	{
	public:
		tQueueObj( tType &item ) { fItem = new tType( item ); fNext = 0; }
		// Inline, as the deleting destructors (STARFLEETOP 0x00620410 and others) have it expanded.
		virtual ~tQueueObj() { delete fItem; }

		tType		*fItem;		// +0x04
		tQueueObj	*fNext;		// +0x08
	};
};

// Inline, as the deleting destructors (STARFLEETOP 0x006203c0 and others) have it expanded; the
// exe's out-of-line copies are the cookie and iterator queues', which unsorted/fn_0061F000.cpp and
// unsorted/fn_00620000.cpp emit.
// FUNCTION: STARFLEETOP 0x0061fcc0
// FUNCTION: STARFLEETOP 0x0061fdc0
// FUNCTION: STARFLEETOP 0x0061fec0
// FUNCTION: STARFLEETOP 0x0061ffc0
// FUNCTION: STARFLEETOP 0x006200c0
// FUNCTION: STARFLEETOP 0x006201c0
// HYPOTHESIS: the loop's form. Written as a plain while, VC6 expands the destructor in
// tFSSession::~tFSSession (STARFLEETOP 0x0061c540), which in the original calls all six.
template <class tType>
inline tQueue<tType>::~tQueue()
{
	if ( f_04 )
	{
		do
			pop();
		while ( f_04 );
	}
}

// The original's out-of-line copy is tQueue<tDirIterator>'s; unsorted/fn_00620000.cpp emits it.
// FUNCTION: STARFLEETOP 0x006202c0
template <class tType>
inline void tQueue<tType>::pop()
{
	fn_QueueNode	*node = f_04;

	f_04 = node->fNext;
	if ( f_04 == 0 )
		f_08 = 0;
	delete node;
}

// The list an iterator parent holds, named by the exe's vtables (tQueueList<tDir> and others) and
// its node tQueueListObj: 16 bytes, as the next member of tDirIterParent is at +0x10.
// HYPOTHESIS: the member names are not recovered. tDirIterParent::tDirIterParent (STARFLEETOP
// 0x0061ba80) clears the words at +0x04 and +0x0c and leaves the one at +0x08.
template <class tType>
class tQueueList
{
public:
	class tQueueListObj
	{
	public:
		// HYPOTHESIS: the node copies the item and clears the link first, as
		// tQueueList<tPath>::add (STARFLEETOP 0x00620be0) has it expanded inline.
		tQueueListObj( tType &item ) { fNext = 0; fItem = new tType( item ); }
		virtual ~tQueueListObj();

		tType			*fItem;		// +0x04
		tQueueListObj	*fNext;		// +0x08
	};

#ifdef TQUEUELIST_CLEAR_IN_BODY
	// MATCH-ONLY: tCountMap<tVolIterator,tVolIterParent>::operator[] (STARFLEETOP 0x00621ce0) stores
	// the vtable before it clears both words; only unsorted/twPath.cpp sets the switch.
	tQueueList() { fCurrent = 0; fHead = 0; }
#else
	tQueueList(): fCurrent( 0 ) { fHead = 0; }
#endif
	virtual ~tQueueList();
	tQueueList &operator=( const tQueueList &other );
	// HYPOTHESIS: takes the item by value, as tVolIterParent::mAdd (STARFLEETOP 0x006205a0)
	// copies its argument onto the stack for the call (0x006205e0).
	void add( tType item );
	// HYPOTHESIS: out of line, as tPathIterParent::mFirst (STARFLEETOP 0x00620cf0) calls it
	// (0x00620d10).
	tType first( void );
	// Returns the item after the given one, an empty one at the end of the list; throws when the
	// list does not hold the item (STARFLEETOP 0x00620dd0).
	tType next( tType &item );

	tQueueListObj	*fHead;		// +0x04
	tQueueListObj	*fTail;		// +0x08
	tQueueListObj	*fCurrent;	// +0x0c
};

// Inline, as twDir::mGetDirIterator (STARFLEETOP 0x00632040) and the lists' deleting destructors have
// it expanded; the exe's out-of-line copies are the volume, directory and path lists', which
// unsorted/fn_00634000.cpp emits.
// FUNCTION: STARFLEETOP 0x00634ef0
// FUNCTION: STARFLEETOP 0x00634f20
// FUNCTION: STARFLEETOP 0x00634f50
template <class tType>
inline tQueueList<tType>::~tQueueList()
{
	while ( fHead )
	{
		tQueueListObj	*node = fHead;

		fHead = node->fNext;
		delete node;
	}
}

// The original's out-of-line copy is tQueueList<tDir>'s; unsorted/fn_00636000.cpp emits it.
// HYPOTHESIS: the original's is the compiler's implicit assignment; written memberwise as the
// compiler generates it.
// FUNCTION: STARFLEETOP 0x00636b60
template <class tType>
tQueueList<tType> &tQueueList<tType>::operator=( const tQueueList<tType> &other )
{
	fHead = other.fHead;
	fTail = other.fTail;
	fCurrent = other.fCurrent;
	return *this;
}

// The template's next is defined in unsorted/tVolume.cpp, its one user, and the path list's is
// specialised in unsorted/fn_00620DD0.cpp. A definition here is instantiated by every other caller,
// which VC6 does despite a declaration of the specialisation.

#endif
