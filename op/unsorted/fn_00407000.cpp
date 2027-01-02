// Unit:      unsorted/fn_00407000.cpp
// Functions: 0x004078c6 to 0x00407c12, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include <string.h>

#include "Tiger/tgfsys.h"
#include "Tiger/tFileSession.h"
#include "unsorted/fn_00534950_object.h"
#include "unsorted/tShipSpecManager.h"

class tSFCStream;

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );

void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit call for a global; neither the global nor its class is identified.
void fn_004078d2();

// FUNCTION: STARFLEETOP 0x004078c6
void fn_004078c6()
{
	atexit(fn_004078d2);
}

#include "unsorted/g_008931b0_Owner.h"
// FUNCTION: STARFLEETOP 0x0040793f
// FUNCTION: STARFLEETOP 0x00407933
// FUNCTION: STARFLEETOP 0x00407900
std::string g_008931b0_Owner::g_008931b0 = "Race";

#include "unsorted/g_00893198_Owner.h"
// FUNCTION: STARFLEETOP 0x004079a5
// FUNCTION: STARFLEETOP 0x00407999
// FUNCTION: STARFLEETOP 0x00407966
std::string g_00893198_Owner::g_00893198 = "End";

#include "unsorted/fn_004079c2_Obj.h"










// FUNCTION: STARFLEETOP 0x004079c2
void fn_004079c2_Obj::fn_004079c2(tSFCStream &s, unsigned char mode)
{
	fn_0040e9df(&field_00, s, mode, "fNumber");
	if (field_00 > 0)
	{
		fn_0040ec85(4, &field_04, s, mode, "fNumber");
		fn_0040ec85(4, &field_08, s, mode, "fNumber");
		fn_0040ec85(1, &field_0c, s, mode, "fNumberOfShots");
	}
	else if ((mode & 1) > 0)
	{
		field_04 = -1;
		field_08 = -1;
		field_0c = -1;
	}
}

// Finds a file by name in a directory next to the program's and loads the specifications from it.
// HYPOTHESIS: one instruction differs: the original tests the comparison's result with
// test eax, eax, this build with cmp eax, ebx (ebx is zero). Tried: the assignment inside the
// condition (same score); the call straight in the condition, also with name declared before the
// loop, with an inline comparison, or with a local for the checksum. Each of those four gives
// test eax, eax but leaves edi unused and name on the stack, as do a reference to path and a second
// local for name or fileName. Closest: a local for mGetName's result (a reference, or a pointer set
// inside the call) gives test eax, eax and keeps name in edi, but calls mGetName before mCharStr's
// argument is pushed; the original pushes the zero first.
// FUNCTION: STARFLEETOP 0x00407a31
void tShipSpecManager::fn_00407a31( char *dirName, char *fileName )
{
	tFileSession session;
	tDir appDir = session.mGetAppPath().mGetParentDir();
	char prefix[256];
	prefix[0] = 0;
	tDir dir;
	if (strlen(dirName) > 0)
	{
		tString name(dirName);
		dir = appDir.mGetNamedDir(name);
		strcat(prefix, dirName);
		strcat(prefix, "/");
	}
	else
		dir = appDir;

	tPathIterator iterator = dir.mGetPathIterator();
	tPath path;
	for (path = iterator.mFirst(); path.mValid(); path = iterator.mNext(path))
	{
		char *name = path.mGetName().mCharStr(0);
		// MATCH-ONLY: without a local for the result, name is kept on the stack instead of in edi.
		int order = stricmp(name, fileName);
		if (order == 0)
		{
			char fullName[256];
			strcpy(fullName, prefix);
			strcat(fullName, name);
			field_0x14 = fn_004085c2(fullName);
			g_p0096edb0->fn_00534ad0();
			g_p0096edb0->fn_00534b64();
			break;
		}
	}
}

// HYPOTHESIS: the session overrides the second virtual with an out-of-line copy, as it does the first.
// FUNCTION: STARFLEETOP 0x00407c12
void tSession::mInvalidate( void )
{
	fCookie = kInvalidCookie;
}
