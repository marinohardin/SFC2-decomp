// Unit:      Source/app/shellApp.cpp
// Functions: 0x0040c3ba to 0x0040c56e, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <windows.h>

#include "Tiger/tpart.h"
#include "Tiger/tsay.h"
#include "Tiger/tbasicfile.h"
#include "dmp3d/common/stream_basicfile.h"
#include "unsorted/tMyApp.h"

void fn_00435c0f();
void fn_004014e1( HWND window, const char *text );

// HYPOTHESIS: differs only past the compared range: 0x0040c5d5 (xor al, al and the epilogue, 17
// bytes), where the four handlers resume, is this function's tail but is listed as a function.
// FUNCTION: STARFLEETOP 0x0040c3ba
bool tMyApp::vfunction2()
{
	try
	{
		m_8 = false;
		fn_0069aa30(false);
		fn_00435c0f();
		tPart::mValidateParts();
		tPart::mActivateParts();
		if (!tBasicFile::mInit(true))
		{
#line 149
			throw tErrInfo(__FILE__, __LINE__, "Could not initialize file system");
		}
		fn_0069a9a0("Starfleet Command");
		// HYPOTHESIS: fn_0069aa00 returns the window handle.
		SetFocus((HWND)fn_0069aa00());
		fn_004014e1((HWND)fn_0069aa00(), "");
		if (!m_4->vfunction21(this))
		{
#line 177
			throw tErrInfo(__FILE__, __LINE__, "fTest3D.mInit() failed");
		}
		return true;
	}
	catch (tPart::tPartBindingException)
	{
		tDebugPart::mSendLineAlways("Tiger bind part exception was thrown\n", -1);
		tDebugPart::mSendLineAlways("A needed part was probably not instantiated\n", -1);
		vfunction3();
	}
	catch (tPart::tPartStartupException)
	{
		tDebugPart::mSendLineAlways("Tiger part startup exception was thrown\n", -1);
		vfunction3();
	}
	catch (char *string)
	{
		tDebugPart::mSendLineAlways("Someone threw the following string: ", -1);
		tDebugPart::mSendLineAlways(string, -1);
		tDebugPart::mSendLineAlways("\n", -1);
		vfunction3();
	}
	catch (tErrInfo error)
	{
		tDebugPart::mSendLineAlways(error.location, -1);
		tDebugPart::mSendLineAlways("\n", -1);
		tDebugPart::mSendLineAlways(error.message, -1);
		tDebugPart::mSendLineAlways("\n", -1);
		vfunction3();
	}
	return false;
}
#line 74 "shellApp.cpp"
