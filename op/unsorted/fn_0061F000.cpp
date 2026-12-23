//	Functions of the page at 0x0061f000 with no unit evidence.

#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"

// HYPOTHESIS: the original's destructor is the template's, in unsorted/tQueue.h; the volume
// queue's is specialised here as Tiger/twfsys.cpp still carries its own inline copy of the
// template definition.
// HYPOTHESIS: the original also had this definition inline somewhere, as its deleting destructor
// (at 0x006203c0, not claimed) has the body expanded.
// FUNCTION: STARFLEETOP 0x0061fcc0
tQueue<tVolume>::~tQueue()
{
	while ( f_04 )
		pop();
}

// HYPOTHESIS: the original's push is the template's; it is specialised here like the destructor.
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

// HYPOTHESIS: as above, the deleting destructor (at 0x00620440, not claimed) has this body
// expanded in the original.
// FUNCTION: STARFLEETOP 0x0061fdc0
tQueue<tDir>::~tQueue()
{
	while ( f_04 )
		pop();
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

// HYPOTHESIS: as above, the deleting destructor (at 0x006204c0, not claimed) has this body
// expanded in the original.
// FUNCTION: STARFLEETOP 0x0061fec0
tQueue<tPath>::~tQueue()
{
	while ( f_04 )
		pop();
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

// HYPOTHESIS: as above, the deleting destructor (at 0x00620550, not claimed) has this body
// expanded in the original.
// FUNCTION: STARFLEETOP 0x0061ffc0
tQueue<tVolIterator>::~tQueue()
{
	while ( f_04 )
		pop();
}

// HYPOTHESIS: as above, the original's push is the template's. The original expands the
// tVolIterator copy constructor (0x006345b0) here, so it was inline in Tiger/tgfsys.h; it is
// still defined out of line in Tiger/twfsys.cpp, so this build calls it.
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
