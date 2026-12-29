// Unit:      unsorted/tMessageDialog.cpp
// Functions: 0x006005aa to 0x00600a4c, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the "General_Error" string defined in unsorted/fn_00600208.cpp.
extern std::string g_00c39ea0;

#include "unsorted/tMessageDialog.h"

void fn_006006b3();

// FUNCTION: STARFLEETOP 0x006005aa
tMessageDialog::tMessageDialog()
{
	// MATCH-ONLY: 0x006006b3 is claimed as a free function; the original passes it this in ecx.
	((void (__fastcall*)( tMessageDialog* ))fn_006006b3)( this );
}

// FUNCTION: STARFLEETOP 0x00600620
tMessageDialog::tMessageDialog( const std::string &aFirst, const std::string &aSecond )
	: field_04( aFirst ), field_14( aSecond )
{
	fn_006006b3();
	fn_0060072f( 5, 1 );
}

// FUNCTION: STARFLEETOP 0x006006b3
void fn_006006b3()
{
	fn_004d31ed( g_00c39ea0.c_str(), 1, 0, 0x280, 0x1e0 );
	fn_004d3340( g_00c39ea0.c_str() );
}

// HYPOTHESIS: the objects 0x00607d61 and 0x004bcfd3 return are unnamed; the methods are named
// by address.
class tMessageDialog;

#include "unsorted/fn_00607d61_class.h"
// The declaration that stood here is in fn_00607d61_class.h, shared with the unit that
// defines its function; the blank lines keep this unit's line numbers.





#include "unsorted/fn_004bcfd3_class.h"






fn_00607d61_class* fn_00607d61();
fn_004bcfd3_class* fn_004bcfd3();
bool fn_004d31b2( long param_1, long param_2 );

// MATCH-ONLY: empty body; the bytes are only the implicit member and base destruction.
// FUNCTION: STARFLEETOP 0x00600604
// FUNCTION: STARFLEETOP 0x006006ef
tMessageDialog::~tMessageDialog()
{
	// Evidence: the original's 64 bytes are exactly the implicit destruction of
	// field_14, field_04 and the tTopmostWindow base; the body has no statement of its own.
}









// FUNCTION: STARFLEETOP 0x0060072f
void tMessageDialog::fn_0060072f( int param_1, char param_2 )
{
	if ( fn_00607d61()->fn_0060a66b() == 0 )
	{
		field_28 = param_2;
		if ( param_2 != 0 )
			field_24 = fn_00607d61()->fn_0060a617();
		fn_00607d61()->fn_00609e57( param_1 );
		fn_006009ed();
		fn_004d31b2( (long) g_00c39ea0.c_str(), 0 );
		fn_004d3340( g_00c39ea0.c_str() );
		fn_004d3331( g_00c39ea0.c_str() );
		fn_006007f9( 1 );
		fn_00600857( &field_04 );
		fn_00600922( &field_14 );
		fn_004bcfd3()->fn_004bd0e5( this );
		fn_004d3331( g_00c39ea0.c_str() );
	}
}

#include "Tiger/tstring.h"
#include "unsorted/tVisStateObject.h"

// HYPOTHESIS: the "ErrorMessage" and "ErrorTitle" strings defined in unsorted/fn_00600208.cpp.
extern std::string g_00c39e78;
extern std::string g_00c39e68;
// HYPOTHESIS: the "ErrorOk" string defined there too.
extern std::string g_00c39e88;

void fn_004d353e( long arg1, long arg2 );

// MATCH-ONLY: 0x004d353e is claimed as void; the cast reads its result, the control found.
typedef tVisObject* (*fn_004d353e_function)( long, long );
// MATCH-ONLY: 0x006006b3 is claimed as a free function; the original passes it the dialog in ecx,
// as a member, so the cast does.
typedef void (__fastcall *fn_006006b3_function)( tMessageDialog* );

// Switches the "ErrorOk" control: slot 14 with 0 when the flag is set, else slots 12 and 14 with 1.
// HYPOTHESIS: only the low byte of the parameter is read; the callers' header declares it int.
// FUNCTION: STARFLEETOP 0x006007f9
void tMessageDialog::fn_006007f9( int param_1 )
{
	tVisStateObject* button = dynamic_cast<tVisStateObject*>( ( (fn_004d353e_function) fn_004d353e )( (long) g_00c39ea0.c_str(), (long) g_00c39e88.c_str() ) );
	if ( (char) param_1 != 0 )
	{
		button->vfunction15( 0 );
	}
	else
	{
		button->vfunction13();
		button->vfunction15( 1 );
	}
}

// Sets the message and shows it in its control.
// HYPOTHESIS: the parameter is a const std::string&; the callers' header declares it void*.
// FUNCTION: STARFLEETOP 0x00600857
void tMessageDialog::fn_00600857( void* param_1 )
{
	if ( fn_00607d61()->fn_0060a66b() == 0 )
	{
		field_04 = *(const std::string*) param_1;
		tVisObject* object = ( (fn_004d353e_function) fn_004d353e )( (long) g_00c39ea0.c_str(), (long) g_00c39e78.c_str() );
		if ( object == 0 )
		{
			( (fn_006006b3_function) fn_006006b3 )( this );
			object = ( (fn_004d353e_function) fn_004d353e )( (long) g_00c39ea0.c_str(), (long) g_00c39e78.c_str() );
		}
		object->vfunction24( tString( ( (const std::string*) param_1 )->c_str() ) );
	}
}

// Sets the title. The second lookup asks for the message's control, as the original does.
// HYPOTHESIS: the parameter is a const std::string&, as above.
// FUNCTION: STARFLEETOP 0x00600922
void tMessageDialog::fn_00600922( void* param_1 )
{
	if ( fn_00607d61()->fn_0060a66b() == 0 )
	{
		field_14 = *(const std::string*) param_1;
		tVisObject* object = ( (fn_004d353e_function) fn_004d353e )( (long) g_00c39ea0.c_str(), (long) g_00c39e68.c_str() );
		if ( object == 0 )
		{
			( (fn_006006b3_function) fn_006006b3 )( this );
			object = ( (fn_004d353e_function) fn_004d353e )( (long) g_00c39ea0.c_str(), (long) g_00c39e78.c_str() );
		}
		object->vfunction24( tString( ( (const std::string*) param_1 )->c_str() ) );
	}
}

// FUNCTION: STARFLEETOP 0x006009ed
void tMessageDialog::fn_006009ed()
{
	fn_004bcfd3()->fn_004bd135( this );
	fn_004d3340( g_00c39ea0.c_str() );
	fn_004bcfd3()->fn_004bd135( this );
	if ( field_28 != 0 )
		fn_00607d61()->fn_00609e57( field_24 );
	fn_004d32c4( g_00c39ea0.c_str() );
}

void fn_004d335e( long arg1 );

// FUNCTION: STARFLEETOP 0x00600a4c
void tMessageDialog::vfunction1()
{
	fn_004d335e( (long) g_00c39ea0.c_str() );
	fn_004d3331( g_00c39ea0.c_str() );
}
