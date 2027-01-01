// Unit:      unsorted/tEvtMgr.cpp
// Functions: 0x006930d0 to 0x006933d0, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisObject.h"
#include "unsorted/tEvtMgr.h"
#include "unsorted/c_00692f60_Error.h"

// HYPOTHESIS: a ring of 32 events at 0x00c69420, with its write and read positions and its count.
extern c_tListBox_Base_Event g_00c69420[32];
extern unsigned int g_00c69418;
extern unsigned int g_00c69820;
extern unsigned int g_00c69824;

// HYPOTHESIS: the class of the objects an event of type 0x15 owns is not recovered; only its
// virtual destructor in slot 0 is used.
class fn_006933d0_object
{
public:
	virtual ~fn_006933d0_object();
};

// The event manager.
// FUNCTION: STARFLEETOP 0x00693100
// FUNCTION: STARFLEETOP 0x006930f0
// FUNCTION: STARFLEETOP 0x006930d0
tEvtMgr g_00c69828;

// FUNCTION: STARFLEETOP 0x00693120
bool tEvtMgr::vfunction1()
{
	field_04 = true;
	field_08 = 0;
	g_00c69824 = 0;
	g_00c69418 = 0;
	g_00c69820 = 0;
	return true;
}

void fn_004d3dc2(char* aDest);
void fn_00692ff0( tString &a, tString &b, int c );

// HYPOTHESIS: an inline helper: the text of a name, or an empty one without a string table. Both
// uses below share one static, so the original has it in one function.
inline const tString &fn_00693150_Text( const char *name )
{
	int id = fn_006741e0( name );
	static tString sEmpty( g_0083b344 );
	return g_00c690d0 ? g_00c690d0->fn_006740f0( id ) : sEmpty;
}

// FUNCTION: STARFLEETOP 0x00693140
bool tEvtMgr::vfunction2()
{
	return vfunction1();
}

// FUNCTION: STARFLEETOP 0x00693150
bool tEvtMgr::fn_00693150(int arg1, bool arg2)
{
	if ( arg2 )
	{
		char path[256];
		fn_004d3dc2( path );
		tString text( fn_00693150_Text( "tConfirmExit" ) );
		tString title( fn_00693150_Text( "tConfirmExitTitle" ) );
		// MATCH-ONLY: 0x00692ff0 is claimed as returning nothing, but its caller here compares what
		// it leaves in eax; the cast reads that.
		if ( ( (int (*)( tString &, tString &, int ))fn_00692ff0 )( title, text, 2 ) == 2 )
		{
			field_08 = arg1;
			field_04 = false;
			return true;
		}
		return false;
	}
	field_04 = false;
	field_08 = arg1;
	return true;
}

// FUNCTION: STARFLEETOP 0x006932f0
bool tEvtMgr::fn_006932f0(fn_006932f0_Event *event)
{
	if ( g_00c69824 < 31 )
	{
		g_00c69824++;
		g_00c69420[g_00c69418] = *(c_tListBox_Base_Event *)event;
		if ( ++g_00c69418 >= 32 )
			g_00c69418 = 0;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00693350
bool tEvtMgr::fn_00693350(fn_006932f0_Event *event)
{
	c_tListBox_Base_Event *record = (c_tListBox_Base_Event *)event;
	if ( !field_04 )
	{
		record->field_00 = 0;
		return false;
	}
	if ( g_00c69824 != 0 )
	{
		g_00c69824--;
		*record = g_00c69420[g_00c69820];
		if ( ++g_00c69820 >= 32 )
			g_00c69820 = 0;
		return true;
	}
	record->field_00 = 0;
	return false;
}

// FUNCTION: STARFLEETOP 0x006933d0
void tEvtMgr::vfunction4(fn_006932f0_Event *event)
{
	// HYPOTHESIS: the event is the record the visual objects take.
	c_tListBox_Base_Event *record = (c_tListBox_Base_Event *)event;
	if ( record->field_00 == 0x15 )
	{
		delete (fn_006933d0_object *)record->field_04;
		if ( record->field_08 == 7 )
			delete (fn_006933d0_object *)record->field_0C;
	}
}
