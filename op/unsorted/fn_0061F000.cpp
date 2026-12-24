//	Functions of the page at 0x0061f000 with no unit evidence.

#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"

// HYPOTHESIS: the original's push is the template's; it is specialised here.
// FUNCTION: STARFLEETOP 0x0061fcf0
void tQueue<tVolume>::push( tVolume &item )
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

// HYPOTHESIS: as above, the original's push is the template's.
// FUNCTION: STARFLEETOP 0x0061fdf0
void tQueue<tDir>::push( tDir &item )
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

// HYPOTHESIS: as above, the original's push is the template's.
// FUNCTION: STARFLEETOP 0x0061fef0
void tQueue<tPath>::push( tPath &item )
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

// HYPOTHESIS: as above, the original's push is the template's.
// FUNCTION: STARFLEETOP 0x0061fff0
void tQueue<tVolIterator>::push( tVolIterator &item )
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

// MATCH-ONLY: with inline expansion off, makes this unit emit the original's instances of the
// queues' destructor (0x0061fcc0, 0x0061fdc0, 0x0061fec0, 0x0061ffc0), claimed in unsorted/tQueue.h. Not a function of the
// original.
#pragma inline_depth( 0 )
void fn_emit_cookie_tQueue_dtors( tQueue<tVolume> *q0, tQueue<tDir> *q1, tQueue<tPath> *q2, tQueue<tVolIterator> *q3 )
{
	q0->tQueue<tVolume>::~tQueue();
	q1->tQueue<tDir>::~tQueue();
	q2->tQueue<tPath>::~tQueue();
	q3->tQueue<tVolIterator>::~tQueue();
}
#pragma inline_depth()
