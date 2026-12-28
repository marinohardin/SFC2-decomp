// Unit:      unsorted/fn_00680270.cpp
// Functions: 0x00680270 to 0x00680650, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0067b9f0_tree.h"
#include "unsorted/tInterpreter.h"
#include "Tiger/tstring.h"
#include "Tiger/tsay.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980).
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message, ... );

// MATCH-ONLY: the map's insert (0x006782d0) by its address: under its own name this unit emits a copy.
struct fn_006782d0_access : public fn_006782d0_tree { _Pairib fn_006782d0( const value_type& _V ); };
struct fn_006782d0_map : public fn_00675ec0_map
{
	int&	operator[]( const key_type& _Kv )
	{
		iterator _P = insertOne( value_type( _Kv, int() ) ).first;
		return ( (*_P).second );
	}
	_Pairib	insertOne( const value_type& _X )
	{
		_Imp::_Pairib _Ans = ( (fn_006782d0_access *)this )->fn_006782d0( _X );
		return ( _Pairib( _Ans.first, _Ans.second ) );
	}
};

extern std::map<char, long> g_00c692d8;

// HYPOTHESIS: a variable's storage: its kind at +0x28, its value at +0x2c, or at +0x30 for
// kind 7.
struct fn_00680420_value
{
	char	pad_00[ 0x28 ];
	int	field_28;
	int	field_2c;
	int	field_30;
};

// HYPOTHESIS: a 0x30-byte entry, its kind at +0x28; +0x2c keeps what 0x00680270 found for it.
struct fn_00680420_entry
{
	char	pad_00[ 0x28 ];
	int	field_28;
	fn_00680420_value	*field_2c;
};

// HYPOTHESIS: what holds the entries, counted from 1.
struct fn_00680420_table
{
	char	pad_0[ 4 ];
	fn_00680420_entry	*field_4;
};

// HYPOTHESIS: the object that runs a machine's code: the bytes at +8, the table at +0xc, the
// position in the bytes at +0xfe4.
class fn_00680420_owner
{
public:
	fn_00680420_value *fn_00680420( short index );
	int *fn_00680460( short index );
	int fn_00680480();

	char	pad_000[ 8 ];
	unsigned char	*field_008;
	fn_00680420_table	*field_00c;
	char	pad_010[ 0xfe4 - 0x10 ];
	int	field_fe4;
};

#include "unsorted/fn_00680270_value.h"










// The variable of an entry's name, made when there is none; warns when its kind is another.
// HYPOTHESIS: the entry starts with its name. The map at 0x00c692d8 holds each variable under a
// pointer to a name; it is defined under the type of the constructor its own is folded with.
// FUNCTION: STARFLEETOP 0x00680270
fn_00680420_value *fn_00680270( fn_00680420_entry *entry, int kind )
{
	fn_00675ec0_map &variables = (fn_00675ec0_map &)g_00c692d8;
	if ( kind != 7 )
		kind = 1;
	fn_00675ec0_map::iterator it = variables.find( (const tString *)entry );
	if ( it == variables.end() )
	{
		fn_00680270_value *made = new fn_00680270_value;
		made->field_00 = *(const tString *)entry;
		made->field_28 = kind;
		made->field_2c = 0;
		( (fn_006782d0_map &)variables )[ &made->field_00 ] = (int)made;
		it = variables.find( (const tString *)entry );
	}
	fn_00680270_value *value = (fn_00680270_value *)(*it).second;
	if ( kind != value->field_28 && !g_00c69414 )
	{
		const char *message = "variable '%s' has type %d not %d!\n";
		( (fn_006c9980_Message)LogThreadEvent )( message, value->field_00.mCharStr(), value->field_28, kind );
		g_00c693a0.mSay( message, value->field_00.mCharStr(), value->field_28, kind );
	}
	return (fn_00680420_value *)value;
}

// FUNCTION: STARFLEETOP 0x00680420
fn_00680420_value *fn_00680420_owner::fn_00680420( short index )
{
	fn_00680420_entry *entry = &field_00c->field_4[ index - 1 ];
	if ( !entry->field_2c )
		entry->field_2c = fn_00680270( entry, entry->field_28 );
	return entry->field_2c;
}

// FUNCTION: STARFLEETOP 0x00680460
int *fn_00680420_owner::fn_00680460( short index )
{
	fn_00680420_value *value = fn_00680420( index );
	if ( value->field_28 == 7 )
		return &value->field_30;
	return &value->field_2c;
}

// FUNCTION: STARFLEETOP 0x00680480
int fn_00680420_owner::fn_00680480()
{
	return field_008[ field_fe4++ ];
}

// FUNCTION: STARFLEETOP 0x006804a0
unsigned short tInterpreter::fn_006804a0()
{
	unsigned short high = field_08[ field_FE4++ ];
	return (unsigned short)( ( high << 8 ) + field_08[ field_FE4++ ] );
}

// FUNCTION: STARFLEETOP 0x006804d0
int tInterpreter::fn_006804d0()
{
	int value = field_08[ field_FE4++ ] << 24;
	value |= field_08[ field_FE4++ ] << 16;
	value |= field_08[ field_FE4++ ] << 8;
	value |= field_08[ field_FE4++ ];
	return value;
}

// FUNCTION: STARFLEETOP 0x00680520
char *tInterpreter::fn_00680520()
{
	char *text = (char *)field_08 + field_FE4;
	field_FE4 += strlen( text ) + 1;
	return text;
}

// FUNCTION: STARFLEETOP 0x00680550
void tInterpreter::fn_00680550( int value ) throw()
{
	field_1C[ field_FC0 ] = value;
	field_FC0++;
}

// FUNCTION: STARFLEETOP 0x00680570
int tInterpreter::fn_00680570()
{
	return field_1C[ --field_FC0 ];
}

// FUNCTION: STARFLEETOP 0x00680590
tInterpreter_Result tInterpreter::fn_00680590()
{
	field_18 = field_FE4;
	field_14 = 1;
	field_FCC.field_04 = 4;
	return field_FCC;
}

// FUNCTION: STARFLEETOP 0x006805d0
tInterpreter_Result tInterpreter::fn_006805d0()
{
	if ( !field_14 )
	{
		if ( !g_00c69414 )
		{
			const char *message = "BAD RESUME\n";
			( (fn_006c9980_Message)LogThreadEvent )( message );
			g_00c693a0.mSay( message );
		}
		tInterpreter_Result &result = field_FCC;
		result.field_00 = 0;
		result.field_04 = 0;
		result.field_14 = 0;
		result.field_08[0] = 0;
		return result;
	}
	int start = field_18;
	field_14 = 0;
	field_18 = 0;
	field_FE8 = 0;
	return fn_00680710( start, 0 );
}

// Takes the type on top of the stack and, when it is not the wanted one, warns, drops the value
// under it and puts an empty value of the wanted type in its place.
// FUNCTION: STARFLEETOP 0x00680650
void tInterpreter::fn_00680650( int wanted )
{
	int type = fn_00680570();
	if ( type != wanted )
	{
		if ( !g_00c69414 )
		{
			const char *message = "ForceMatch: type mismatch!\n";
			( (fn_006c9980_Message)LogThreadEvent )( message );
			g_00c693a0.mSay( message );
		}
		if ( type == 7 )
			delete (tString *)fn_00680570();
		else
			fn_00680570();
		if ( wanted == 7 )
			fn_00680550( (int)new tString );
		else
			fn_00680550( 0 );
	}
}
