//	Functions of the page at 0x00620000 with no unit evidence.

#include "Tiger/tgfsys.h"
#include "Tiger/tFSCookiePart.h"
#include "unsorted/tQueue.h"

// HYPOTHESIS: the original's destructor is the template's, in unsorted/tQueue.h; this one is
// specialised like the other cookie queues' in unsorted/fn_0061F000.cpp.
// HYPOTHESIS: the original's deleting destructor at 0x006206d0 has this body expanded, so the
// definition was also open to inlining there; here it calls the destructor instead.
// FUNCTION: STARFLEETOP 0x006206d0
// FUNCTION: STARFLEETOP 0x006200c0
tQueue<tDirIterator>::~tQueue()
{
	while ( f_04 )
		pop();
}

// HYPOTHESIS: the original's push is the template's; it is specialised here like the other cookie
// queues' in unsorted/fn_0061F000.cpp.
// FUNCTION: STARFLEETOP 0x006200f0
void tQueue<tDirIterator>::push( tDirIterator &item )
{
	fn_QueueNode	*node = new fn_QueueNode( item );

	if ( f_04 )
	{
		f_08->fNext = node;
		f_08 = node;
	}
	else
		f_04 = f_08 = node;
}

// HYPOTHESIS: specialised like tQueue<tDirIterator>'s above; as there, the original's deleting
// destructor has this body expanded and the rebuilt one calls it.
// FUNCTION: STARFLEETOP 0x00620810
// FUNCTION: STARFLEETOP 0x006201c0
tQueue<tPathIterator>::~tQueue()
{
	while ( f_04 )
		pop();
}

// MATCH-ONLY: the node's constructor with the path iterator's second copy form (Tiger/tgfsys.h).
template <>
inline tQueue<tPathIterator>::fn_QueueNode::fn_QueueNode( tPathIterator &item )
{
	fItem = new tPathIterator( item, 0 );
	fNext = 0;
}

// HYPOTHESIS: specialised like tQueue<tDirIterator>'s above.
// FUNCTION: STARFLEETOP 0x006201f0
void tQueue<tPathIterator>::push( tPathIterator &item )
{
	fn_QueueNode	*node = new fn_QueueNode( item );

	if ( f_04 )
	{
		f_08->fNext = node;
		f_08 = node;
	}
	else
		f_04 = f_08 = node;
}

// MATCH-ONLY: instantiated by name, as the call that made the original's copy (0x006202c0, claimed
// on the template's definition in unsorted/tQueue.h) is not recovered.
template class tQueue<tDirIterator>;

// FUNCTION: STARFLEETOP 0x00620300
iTruth tCookie::mValid( void )
{
	return fCookie != kInvalidCookie;
}

// FUNCTION: STARFLEETOP 0x00620310
void tCookie::mInvalidate( void )
{
	fCookie = kInvalidCookie;
}

// FUNCTION: STARFLEETOP 0x00620320
tFSSession *tFileSystemCookieManager<twVolume,twDir,twPath>::mResolve( tSession &session )
{
	return &fSessionCookies.fn_00620320_mResolve( session );
}
