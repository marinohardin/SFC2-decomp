// Unit:      unsorted/fn_00604930.cpp
// Functions: 0x00604930 to 0x00604e08, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/fn_00604930_object.h; empty lines keep the line numbers.
#include "unsorted/fn_00604930_object.h"











// FUNCTION: STARFLEETOP 0x00604930
fn_00604930_object::~fn_00604930_object()
{
}

#define THELPTOPIC_EXPANDED_CONSTRUCTOR	// MATCH-ONLY: see unsorted/tHelpTopic.h
#include "unsorted/tLiveHelpTopic.h"
#include "unsorted/tHelpSettings.h"

#include "unsorted/fn_00402fe2_sstream.h"
#include <vector>

#define SETTINGS_GET_SECTION_LIST
#include "unsorted/tClientSettings.h"
#include "unsorted/fn_00404044_Vector.h"
#include "unsorted/fn_0060504a_vector.h"

// Defined in unsorted/fn_0060726B.cpp.
tClientSettings* fn_006072a1();

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Claimed in unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// Claimed in unsorted/fn_00402000.cpp (0x00402d42 and 0x00402987).
template<> std::vector<std::string>::~vector();
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::basic_string<char, std::char_traits<char>, std::allocator<char> >& _X );

void fn_005d80e0( void * );

// FUNCTION: STARFLEETOP 0x0060496a
void tHelpSettings::fn_0060496a()
{
	fn_0060497b();
	// MATCH-ONLY: the empty body at 0x005d80e0, called as a member (the object in ecx) under its
	// table name; a __fastcall cast makes the build jump to it.
	typedef void (tHelpSettings::*fn_005d80e0_Call)();
	union
	{
		void (*function)( void * );
		fn_005d80e0_Call member;
	} callee;
	callee.function = fn_005d80e0;
	(this->*callee.member)();
}

// MATCH-ONLY: the vector's end and push_back, through the insert claimed at 0x0060504a.
inline fn_0060504a_elem* fn_0060497b_end( fn_0060504a_vector* items )
{
	return items->_Last;
}

inline void fn_0060497b_push_back( fn_005717f7_vector& topics, tHelpItem* const& topic )
{
	fn_0060504a_vector* items = (fn_0060504a_vector*)&topics;
	items->fn_0060504a( fn_0060497b_end( items ), (const fn_0060504a_elem&)topic );
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// streams' `vbase destructor' (0x00401fd2) and the string's copy constructor (0x00402987) stay
// calls, as in the original; what used that budget is not recovered.
inline int fn_0060497b_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// Reads the help topics of the client settings into the two lists.
// FUNCTION: STARFLEETOP 0x0060497b
void tHelpSettings::fn_0060497b()
{
	std::vector<std::string> sections;
	std::string raceHelp = "Help/Race";
	std::string generalHelp = "Help/General";
	std::string text;

	fn_006072a1()->GetSectionList( raceHelp, &sections );

	std::vector<std::string>::iterator it;
	for( it = sections.begin(); it != sections.end(); ++it )
	{
		std::stringstream textName;
		fn_00404e8a( fn_00404e8a( textName, raceHelp ) << "/", *it ) << "/Text";
		fn_006072a1()->GetValue( textName.str(), &text );

		std::stringstream valueName;
		fn_00404e8a( fn_00404e8a( valueName, raceHelp ) << "/", *it ) << "/UpdateData";
		if( fn_006072a1()->CheckSectionName( valueName.str() ) )
		{
			long value;
			fn_006072a1()->GetValue( valueName.str(), &value );
			fn_0060497b_push_back( field_04, new tLiveHelpTopic( *it, text, 0, value ) );
		}
		else
		{
			fn_0060497b_push_back( field_04, new tHelpTopic( *it, text, 0 ) );
		}
	}

	((fn_00404044_Vector*)&sections)->fn_00404044( sections.begin(), sections.end() );
	fn_006072a1()->GetSectionList( generalHelp, &sections );

	for( it = sections.begin(); it != sections.end(); ++it )
	{
		std::stringstream textName;
		fn_00404e8a( fn_00404e8a( textName, generalHelp ) << "/", *it ) << "/Text";
		fn_006072a1()->GetValue( textName.str(), &text );
		fn_0060497b_push_back( field_14, new tHelpTopic( *it, text, 0 ) );
	}
	fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this );
	fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this );
	fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this );
	fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this );
	fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this );
	fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this ); fn_0060497b_budget( (const int*)this );
}

// FUNCTION: STARFLEETOP 0x00604e08
tLiveHelpTopic::tLiveHelpTopic( std::string param_1, std::string param_2, tCallback<long>* callback,
	long param_4 ) :
	tHelpTopic( param_1, param_2 ),
	m24( callback ),
	m28( param_4 )
{
}
