// Unit:      unsorted/fn_0054DB6F.cpp
// Functions: 0x0054db6f to 0x0054dca2, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is called out of line (0x00428313)
#include "unsorted/fn_0054dc44_list.h"
// The list is in unsorted/fn_0054dc44_list.h; empty lines keep the line numbers.
#include "unsorted/tDistanceToEmpireBase.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// Defined in unsorted/fn_0055CA3E.cpp.
template<> void std::list< tNewsStory >::clear();



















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

// HYPOTHESIS: the stream input of that list, under the signature its caller declares.
// FUNCTION: STARFLEETOP 0x0054dbba
nDataStore::tInput& fn_0054dbba( nDataStore::tInput& input, void* list )
{
	fn_0054dc44_list* items = (fn_0054dc44_list*)list;
	// MATCH-ONLY: the linker kept the news story list's copy of clear().
	((std::list< tNewsStory >*)items)->clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	for( int32u i = 0; i < size; i++ )
	{
		tDistanceToEmpireBase type;
		input >> type;
		items->fn_0054dc44( fn_0054dc44_iterator( items->head ), *(const fn_0054dc44_element*)&type );
	}

	return input;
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
