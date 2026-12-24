// Unit:      Meta/Servers/Ship/MetaSpecLoader.cpp
// Functions: 0x0058b957 to 0x0058be95, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tObject_0042772f.h"

long __fastcall fn_0054b552( char* param_1 );

// HYPOTHESIS: the owner and the parameter types; it checks two names and only reports.
// FUNCTION: STARFLEETOP 0x0058b957
void fn_0058b434_owner::fn_0058b957( const std::string& param_1, const std::string& param_2 )
{
	if( !fn_0058b568( param_1 ) )
	{
#line 432
		validate( 0 );
#line 22 "MetaSpecLoader.cpp"
	}

	if( !param_2.empty() )
	{
		if( !fn_0058b75f( param_2 ) )
		{
#line 442
			validate( 0 );
#line 31 "MetaSpecLoader.cpp"
		}
	}
}

// HYPOTHESIS: the value compared is the entry's field at +0xc, read through a folded getter.
// FUNCTION: STARFLEETOP 0x0058b9d6
int fn_0058b434_owner::fn_0058b9d6( long param_1 )
{
	int index = 0;
	std::vector< tSpecEntry >::iterator i;

	for( i = field_00.begin(); i != field_00.end(); ++i, ++index )
	{
		if( reinterpret_cast<tCurrentTime*>( i )->fn_0055f269() == param_1 )
			break;
	}

	if( i == field_00.end() )
	{
#line 470
		validate( 0 );
#line 53 "MetaSpecLoader.cpp"
		return -1;
	}

	return index;
}

// HYPOTHESIS: the owner and the parameter types. From the entry at param_2 on, it collects the
// indices of the entries that share that entry's +0xc and whose field_0x30 is param_1.
// MATCH-ONLY: the cast names the vector's push_back, claimed as tObject_0042772f's.
// FUNCTION: STARFLEETOP 0x0058ba3c
void fn_0058b434_owner::fn_0058ba3c( int param_1, int param_2, std::vector< long >& param_3 )
{
	long type = reinterpret_cast<tCurrentTime*>( &field_00[param_2] )->fn_0055f269();
	long i = param_2;
	int count = field_00.size();

	for( ; i < count; i++ )
	{
		if( reinterpret_cast<tCurrentTime*>( &field_00[i] )->fn_0055f269() != type )
			break;

		if( field_00[i].fn_00559cb4() == param_1 )
			reinterpret_cast<tObject_0042772f&>( param_3 ).fn_0042772f( i );
	}
}

// HYPOTHESIS: the owner and the parameter types. It keeps the entries whose value at +0x40 the
// flags at +0x1c of the parameters allow. HYPOTHESIS: count, which nothing reads here, is the
// counter of 0x0058bbb7 below; without it the compiler loads the list's begin into one register.
// MATCH-ONLY: the local list is declared as fn_005717f7_vector for the name of its destructor
// (0x00571a7a); the casts name the library vector it stands for.
// FUNCTION: STARFLEETOP 0x0058bacf
void fn_0058b434_owner::fn_0058bacf( std::vector< long >& param_1, const tMetaSpecLoader::tCreateShipParams& param_2 )
{
	fn_005717f7_vector result;
	int count = param_1.size();
	int32u flags = param_2.field_1c;

	for( std::vector< long >::iterator i = param_1.begin(); i != param_1.end(); ++i )
	{
		long type = fn_0054b552( (char*)&field_00[*i] );
		bool skip = false;

		if( type == 3 )
		{
			if( !( flags & 0x1 ) )
				skip = true;
		}
		else if( type == 6 )
		{
			if( !( flags & 0x2 ) )
				skip = true;
		}
		else if( type == 5 )
		{
			if( !( flags & 0x4 ) )
				skip = true;
		}
		else if( type == 9 )
		{
			if( !( flags & 0x10 ) )
				skip = true;
		}
		else if( type == 10 )
		{
			if( !( flags & 0x20 ) )
				skip = true;
		}
		else if( type == 1 )
		{
			if( !( flags & 0x40 ) )
				skip = true;
		}
		else if( type == 4 )
		{
			if( !( flags & 0x100 ) )
				skip = true;
		}
		else if( type == 7 )
		{
			if( !( flags & 0x200 ) )
				skip = true;
		}
		else if( type == 8 )
		{
			if( !( flags & 0x400 ) )
				skip = true;
		}

		--count;

		if( !skip )
			reinterpret_cast<tObject_0042772f&>( result ).fn_0042772f( *(const int*)i );
	}

	param_1 = reinterpret_cast<std::vector< long >&>( result );
}

// HYPOTHESIS: the owner and the parameter types. It keeps the entries whose field_0x34 lies between
// the parameters' two limits (+0xc and +0x10), or the nearest one when none does.
// MATCH-ONLY: the local list and the casts are as in 0x0058bacf above.
// FUNCTION: STARFLEETOP 0x0058bbb7
void fn_0058b434_owner::fn_0058bbb7( std::vector< long >& param_1, const tMetaSpecLoader::tCreateShipParams& param_2 )
{
	fn_005717f7_vector result;
	int count = param_1.size();
	std::vector< long >::iterator nearest = param_1.begin();
	long distance = 999999;

	for( std::vector< long >::iterator i = param_1.begin(); i != param_1.end(); ++i )
	{
		long value = field_00[*i].fn_0054deec();

		long above = 999999;
		if( value > (long)param_2.field_10 )
			above = value - (long)param_2.field_10;

		long below = 999999;
		if( (long)param_2.field_0c > value )
			below = (long)param_2.field_0c - value;

		if( above < distance )
		{
			distance = above;
			nearest = i;
		}
		if( below < distance )
		{
			distance = below;
			nearest = i;
		}

		bool inside = false;
		if( value >= (long)param_2.field_0c && value <= (long)param_2.field_10 )
			inside = true;

		--count;

		if( inside )
			reinterpret_cast<tObject_0042772f&>( result ).fn_0042772f( *(const int*)i );
		else if( count == 0 && reinterpret_cast<std::vector< long >&>( result ).size() == 0 )
			reinterpret_cast<tObject_0042772f&>( result ).fn_0042772f( *(const int*)nearest );
	}

	param_1 = reinterpret_cast<std::vector< long >&>( result );
}

// Included here, not at the top, so that the line numbers above stay as they are.
#include "unsorted/fn_0053434b_object.h"
#include "unsorted/tState_Tactical.h"

long __fastcall fn_005c7f5d( tCurrentTime* param_1 );
long __fastcall fn_005c7f7c( tCurrentTime* param_1 );

// HYPOTHESIS: the owner and the parameter type. It keeps the entries whose first and last year
// (+0x44 and +0x48) enclose the clock's; a last year of 999 has no end.
// MATCH-ONLY: the local list and its casts are as in 0x0058bacf above; the casts of the entry name
// the folded getters of +0x44 and +0x48 by the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x0058bcc5
void fn_0058b434_owner::fn_0058bcc5( std::vector< long >& param_1 )
{
	fn_005717f7_vector result;

	for( std::vector< long >::iterator i = param_1.begin(); i != param_1.end(); ++i )
	{
		long first = reinterpret_cast<fn_0053434b_object*>( &field_00[*i] )->fn_0053434b();
		long last = reinterpret_cast<tState_Namespace_Tactical::tCameraMgrEx*>( &field_00[*i] )->tCameraMgrEx::vfunction9();
		long year = fn_005c7f5d( &field_20 );

		if( year >= first && ( ( year > 999 && last == 999 ) || year <= last ) )
			reinterpret_cast<tObject_0042772f&>( result ).fn_0042772f( *(const int*)i );
	}

	param_1 = reinterpret_cast<std::vector< long >&>( result );
}

// HYPOTHESIS: the owner and the parameter type. As 0x0058bcc5, but it compares what 0x005c7f7c
// gives for the clock with what it gives for the entry's first and last year.
// MATCH-ONLY: the local list and the casts are as in 0x0058bcc5 above.
// FUNCTION: STARFLEETOP 0x0058bd76
void fn_0058b434_owner::fn_0058bd76( std::vector< long >& param_1 )
{
	fn_005717f7_vector result;
	std::vector< long >::iterator i = param_1.begin();

	while( i != param_1.end() )
	{
		long first = reinterpret_cast<fn_0053434b_object*>( &field_00[*i] )->fn_0053434b();
		long last = reinterpret_cast<tState_Namespace_Tactical::tCameraMgrEx*>( &field_00[*i] )->tCameraMgrEx::vfunction9();
		long now = fn_005c7f7c( &field_20 );

		tCurrentTime firstTime( first, 1, 1, 0, 0, 7, 25, 100 );
		tCurrentTime lastTime( last, 1, 1, 0, 0, 7, 25, 100 );
		long from = fn_005c7f7c( &firstTime );
		long to = fn_005c7f7c( &lastTime );

		if( now >= from && now <= to )
			reinterpret_cast<tObject_0042772f&>( result ).fn_0042772f( *(const int*)i );

		++i;
	}

	param_1 = reinterpret_cast<std::vector< long >&>( result );
}
