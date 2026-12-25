// Unit:      unsorted/fn_00573220.cpp
// Functions: 0x00573220 to 0x0057362c, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0046090a_assign.h"
#include "unsorted/fn_0054695e_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tGetNews.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Settings.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
#include "unsorted/tNewsStory.h"
#include <list>
#include <vector>

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Defined below, and in unsorted/fn_0055CA3E.cpp.
template<> std::vector< tNewsStory >::~vector();
template<> std::list< tNewsStory >::iterator std::list< tNewsStory >::insert( iterator _P, const tNewsStory& _X );
template<> std::vector< tNewsStory >::iterator std::vector< tNewsStory >::erase( iterator _P );
namespace std { template<> void _Construct( tNewsStory* _P, const tNewsStory& _V ); }

// MATCH-ONLY: never called. The first makes this unit use std::string::npos before the second makes
// VC6 emit the assignment (0x0046090a), whose copy would otherwise fold the value.
void fn_0046090a_npos( std::string* to, const std::string* from )
{
	*to = *from;
}
#pragma inline_depth( 0 )
void fn_0046090a_use( std::vector< std::string >* to, const std::vector< std::string >* from )
{
	*to = *from;
}
#pragma inline_depth()

namespace nAsyncDatabaseProcedure
{

// MATCH-ONLY: the linker folded the request's getter of its identifier (+0x18) with
// tGetCharactersRequest's (0x0055e877); the cast reaches it under the name the symbol table has.
#define FN_00573220_ID( request ) \
	( (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() )

// HYPOTHESIS: the callback for the request: reads the story with the identifier asked for, or,
// when that is -1, every story, which 0x005734e1 then takes with a number from the settings.
// MATCH-ONLY: the request's vfunction9 (+0x14, 0x00716950) is folded with tString::mStrLen.
// FUNCTION: STARFLEETOP 0x00573220
void tGetNews::fn_00573220( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetNewsRequest request;
	input >> request;

	fn_00719050();
	std::vector< tNewsStory > stories;
	bool all = FN_00573220_ID( request ) == -1;
	nStoredProcedureArguments::tGetNewsRequest::tGetNewsResponse response;
	fpAsyncDatabase->vfunction22( all ? nDatabase::tID( 0 ) : FN_00573220_ID( request ), &stories );
	if( all )
	{
		response.fn_00716310( 0 );
		long count;
		fn_005d481f()->GetValue( "News/General/MaximumItemsAtOnce", &count );
		fn_005734e1( &stories, &response.field_10, count );
	}
	else if( stories.size() > 0 )
	{
		response.fn_00716310( 0 );
		response.field_10.push_back( stories[0] );
	}
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

// HYPOTHESIS: moves the latest stories into the result, one at a time, until it holds count of
// them or none is left.
// MATCH-ONLY: the casts reach the ordering test of two detail times under its claimed name.
// FUNCTION: STARFLEETOP 0x005734e1
void tGetNews::fn_005734e1( std::vector< tNewsStory >* stories, std::list< tNewsStory >* result, long count )
{
	if( !( count > 0 && stories->size() > 0 && result->size() < count ) )
		return;
	while( stories->size() > 0 && result->size() < count )
	{
		std::vector< tNewsStory >::iterator latest = stories->begin();
		tNewsStory::tDetailTime time = latest->fn_0054745f();
		for( std::vector< tNewsStory >::iterator i = stories->begin(); i != stories->end(); ++i )
		{
			if( ((const fn_0054695e_owner*)&latest->fn_0054745f())->fn_0054695e( (const fn_0054695e_owner*)&i->fn_0054745f() ) )
				latest = i;
		}
		result->push_back( *latest );
		stories->erase( latest );
	}
}

}

// The library's vector destructor for news stories (0x80-byte elements destroyed through their
// virtual destructor); the news procedures fill such vectors.
// FUNCTION: STARFLEETOP 0x005735f4
template<> std::vector< tNewsStory >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; the callers of the instantiation above live in other units, and
// this makes VC6 emit it out of line here.
void fn_005735f4_use( std::vector< tNewsStory >* stories )
{
	stories->~vector();
}

// HYPOTHESIS: the library's single erase for this element, as for 0x0053f546.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0057362c
template<>
std::vector< tNewsStory >::iterator std::vector< tNewsStory >::erase( iterator _P )
{
	tNewsStory *last = _Last;
	tNewsStory *dest = _P;
	for ( tNewsStory *src = _P + 1; src != last; ++dest, ++src )
		*dest = *src;
	tNewsStory *e = _Last;
	for ( tNewsStory *p = e - 1; p != e; ++p )
		p->~tNewsStory();
	--_Last;
	return _P;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0057362c_use( std::vector< tNewsStory >& v )
{
	tNewsStory* (std::vector< tNewsStory >::*single_erase)( tNewsStory* ) = &std::vector< tNewsStory >::erase;
	(v.*single_erase)( v.begin() );
}
