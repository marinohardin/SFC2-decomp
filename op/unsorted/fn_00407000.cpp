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

void fn_007364c0(char *aDest, const char *aSource) throw();
void fn_007364d0(char *aDest, const char *aSource) throw();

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

// HYPOTHESIS: a global std::string at 0x008931b0; its name is not known.
// FUNCTION: STARFLEETOP 0x00407933
// FUNCTION: STARFLEETOP 0x00407900
std::string g_008931b0 = "Race";

// HYPOTHESIS: a global std::string at 0x00893198; its name is not known.
// FUNCTION: STARFLEETOP 0x00407999
// FUNCTION: STARFLEETOP 0x00407966
std::string g_00893198 = "End";

// HYPOTHESIS: a record of a count, two numbers and a number of shots; its class is unknown.
class fn_004079c2_Obj
{
public:
	long field_00;
	long field_04;
	long field_08;
	char field_0c;
	void fn_004079c2(tSFCStream &s, unsigned char mode);
};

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
// test eax, eax, this build with cmp eax, ebx (ebx is zero).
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
		fn_007364d0(prefix, dirName);
		fn_007364d0(prefix, "/");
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
			fn_007364c0(fullName, prefix);
			fn_007364d0(fullName, name);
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
