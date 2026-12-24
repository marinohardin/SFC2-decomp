// Unit:      unsorted/fn_0040CE21.cpp
// Functions: 0x0040ce21 to 0x0040ce21, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tsay.h"
#include "unsorted/tObject_0040ce21.h"

extern const char *g_0083ba80;	// "QAReport.txt"
extern bool g_008cc578;		// set once the log file target has been asked for
extern int32u g_008cc57c;	// the log file target

// FUNCTION: STARFLEETOP 0x0040ce21
tObject_0040ce21::tObject_0040ce21(const char *aText)
{
	tDebugPart *debugPart = tDebugPart::mGet();
	if (debugPart)
	{
		if (!g_008cc578)
		{
			g_008cc578 = true;
			g_008cc57c = debugPart->mCreateLogFileTarget(g_0083ba80, kTrue, kFalse);
		}
		if (g_008cc57c)
		{
			debugPart->mSendLine(aText, g_008cc57c);
			debugPart->mSendLine("\n", g_008cc57c);
		}
	}
}
