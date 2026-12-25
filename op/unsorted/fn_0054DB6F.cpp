// Unit:      unsorted/fn_0054DB6F.cpp
// Functions: 0x0054db6f to 0x0054dca2, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0054dc44_list.h"
// The list is in unsorted/fn_0054dc44_list.h; empty lines keep the line numbers.
#include "unsorted/tDistanceToEmpireBase.h"
#include "Common/DataStore/DataStoreOutput.h"
























void fn_0054dca2( void* where, const fn_0054dc44_element& value );

// HYPOTHESIS: the stream output of that list: the count, then each element.
// FUNCTION: STARFLEETOP 0x0054db6f
nDataStore::tOutput& fn_0054db6f( nDataStore::tOutput& output, const void* list )
{
	const fn_0054dc44_list* items = (const fn_0054dc44_list*)list;
	int32u size = items->size;
	output.Write( (const byte*)&size, sizeof( size ) );

	for( fn_0054dc44_node* node = items->head->next; node != items->head; node = node->next )
	{
		output << *(const nDataStore::tStreamable*)node->value;
	}

	return output;
}

// FUNCTION: STARFLEETOP 0x0054dc44
fn_0054dc44_iterator fn_0054dc44_list::fn_0054dc44( fn_0054dc44_iterator where, const fn_0054dc44_element& value )
{
	fn_0054dc44_node* node = where.ptr;
	node->prev = fn_0054dc7e( node, node->prev );
	node = node->prev;
	node->prev->next = node;
	fn_0054dca2( &node->value, value );
	++size;
	return fn_0054dc44_iterator( node );
}

// FUNCTION: STARFLEETOP 0x0054dc7e
fn_0054dc44_node* fn_0054dc44_list::fn_0054dc7e( fn_0054dc44_node* next, fn_0054dc44_node* prev )
{
	fn_0054dc44_node* node = (fn_0054dc44_node*)operator new( 0x34 );
	node->next = next != 0 ? next : node;
	node->prev = prev != 0 ? prev : node;
	return node;
}

// HYPOTHESIS: the list's construct(); the element is copied by tDistanceToEmpireBase's copy
// constructor (0x005b6376).
// FUNCTION: STARFLEETOP 0x0054dca2
void fn_0054dca2( void* where, const fn_0054dc44_element& value )
{
	new (where) tDistanceToEmpireBase( (const tDistanceToEmpireBase&)value );
}
