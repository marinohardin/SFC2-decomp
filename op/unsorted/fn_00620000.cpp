//	Functions of the page at 0x00620000 with no unit evidence.

#include "Tiger/tgfsys.h"
#include "Tiger/tFSCookiePart.h"
#include "unsorted/tQueue.h"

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

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instance of tSession's
// copy constructor (0x006202e0), claimed in Tiger/tgfsys.h. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_tSession_copy( tSession &session )
{
	tSession copy( session );
}
#pragma inline_depth()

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

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instances of the
// queues' destructor (0x006200c0, 0x006201c0), claimed in unsorted/tQueue.h. Not a function of the
// original.
#pragma inline_depth( 0 )
void fn_emit_iterator_tQueue_dtors( tQueue<tDirIterator> *q0, tQueue<tPathIterator> *q1 )
{
	q0->tQueue<tDirIterator>::~tQueue();
	q1->tQueue<tPathIterator>::~tQueue();
}
#pragma inline_depth()
