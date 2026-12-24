#include <memory>
#include "unsorted/tCommonSettings.h"

// HYPOTHESIS: a global at 0x00898c40, a byte and a dword cleared by its constructor.
class fn_0040c832_Object
{
public:
	fn_0040c832_Object();
	bool field_0;
	long field_4;
};

inline fn_0040c832_Object::fn_0040c832_Object()
{
	field_0 = 0;
	field_4 = 0;
}

// FUNCTION: STARFLEETOP 0x0040c832
fn_0040c832_Object g_00898c40;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0040c84d is not defined in a unit yet.
void fn_0040c84d();

// FUNCTION: STARFLEETOP 0x0040c841
void fn_0040c841()
{
	atexit(fn_0040c84d);
}

// HYPOTHESIS: the global at 0x00898c40 is the std::auto_ptr that owns the common settings.
// FUNCTION: STARFLEETOP 0x0040c868
tSettings *fn_0040c868()
{
	if ( reinterpret_cast<std::auto_ptr<tCommonSettings> &>( g_00898c40 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<tCommonSettings> &>( g_00898c40 ) = std::auto_ptr<tCommonSettings>( new tCommonSettings );
	return reinterpret_cast<std::auto_ptr<tCommonSettings> &>( g_00898c40 ).get();
}
