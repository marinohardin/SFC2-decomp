// Unit:      unsorted/fn_0050A710.cpp
// Functions: 0x0050a710 to 0x0050ad96, 10 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define STREAM_BASE_WRITER
#include "dmp3d/common/stream_basicfile.h"

extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attributes, unsigned long stackSize, unsigned long (__stdcall *start)(void*), void* param, unsigned long flags, unsigned long* threadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);

unsigned long __stdcall fn_0050a745(void* param);

// HYPOTHESIS: the parameter is the thread's start argument; the symbol table's prototype is not trusted.
// FUNCTION: STARFLEETOP 0x0050a710
int fn_0050a710(void* param)
{
	unsigned long threadId;
	void* thread = CreateThread(0, 0, fn_0050a745, param, 0, &threadId);
	if (thread != 0) {
		SetThreadPriority(thread, -1);
	}
	return thread != 0;
}

// HYPOTHESIS: four bytes (a colour, perhaps); the class is not known.
struct fn_0050ad96_Object
{
	unsigned char	m00[4];

	void fn_0050ad96(tStream_Base *stream);
};

// FUNCTION: STARFLEETOP 0x0050ad96
void fn_0050ad96_Object::fn_0050ad96(tStream_Base *stream)
{
	unsigned char a = m00[0];
	stream->mByteOutput(&a, 1);
	unsigned char b = m00[1];
	stream->mByteOutput(&b, 1);
	unsigned char c = m00[2];
	stream->mByteOutput(&c, 1);
	unsigned char d = m00[3];
	stream->mByteOutput(&d, 1);
}
