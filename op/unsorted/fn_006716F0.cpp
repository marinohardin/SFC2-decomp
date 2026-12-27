// Unit:      unsorted/fn_006716F0.cpp
// Functions: 0x006716f0 to 0x00671880, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tConnector.h"
#include "unsorted/fn_004d35bf_object.h"
#include "unsorted/fn_004bf7d9_tree.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tFleetEntry.h"
#define TRECONNECTOR_DESTRUCTOR_IN_UNIT 1	// MATCH-ONLY: the destructor is claimed elsewhere
#include "unsorted/tReconnector.h"
#include "unsorted/tListIterator_004cf9b3.h"

// HYPOTHESIS: a notifier that holds a long at +0x24; its class is not known.
class fn_006716f0_object : public tNotifier
{
public:
	void fn_006716f0( long value );

	char m18[0x24 - 0x18];
	long m24;
};

// FUNCTION: STARFLEETOP 0x006716f0
void fn_006716f0_object::fn_006716f0( long value )
{
	if( value != m24 )
	{
		m24 = value;
		fn_006712c0( 3, 0 );
	}
}

// The deleting destructor (0x0047f8ea) is game code (/O1), in another unit.
// FUNCTION: STARFLEETOP 0x00671710
tConnector::~tConnector()
{
	for( std::vector<fn_004d35bf_object *>::iterator it = m18.begin(); it != m18.end(); it++ )
		delete *it;
}

// Adds the notifiee to the value the name stands for; tScrollBox's override (0x00688cf0) does so too.
// FUNCTION: STARFLEETOP 0x00671820
void tConnector::fn_00671820( tNotifiee *notifiee, tString &name )
{
	// MATCH-ONLY: the map is read through its view in fn_004bf7d9_tree.h.

	fn_004bf7d9_tree::iterator it = ( (const fn_004bf7d9_tree *)&m04 )->find( name );
	if ( !( it == ( (const fn_004bf7d9_tree *)&m04 )->end() ) )
		it.fNode->value->fn_00671300( notifiee );
}

// HYPOTHESIS: the object is a tReconnector (the members at +0x28 and +0x2c are its), though the
// callers' symbol names tConnector. Stores the object connected and has each of the set's
// tVisNotifiees join the notifier its name stands for again.
// FUNCTION: STARFLEETOP 0x00671880
void tConnector::fn_00671880( void *object )
{
	tReconnector *self = (tReconnector *)this;
	if( self->m28 != object )
	{
		self->m28 = (tConnector *)object;
		// MATCH-ONLY: the set's elements are read as the tNotifiees they are, and its iterator
		// is advanced by the copy at 0x00450ce5.
		std::set<tNotifiee *> &notifiees = *(std::set<tNotifiee *> *)&self->m2c;
		for( std::set<tNotifiee *>::iterator it = notifiees.begin(); it != notifiees.end();
			( (tListIterator_004cf9b3 *)&it )->fn_00450ce5() )
		{
			tVisNotifiee *notifiee = dynamic_cast<tVisNotifiee *>( *it );
			if( notifiee )
			{
				if( notifiee->field_0x4 )
					notifiee->field_0x4->fn_00671410( notifiee );
				notifiee->field_0x4 = 0;
				notifiee->fn_00684920( notifiee->m08 );
			}
		}
	}
}
