// Unit:      unsorted/fn_0050A710.cpp
// Functions: 0x0050a710 to 0x0050ad96, 10 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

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

// HYPOTHESIS: this address is the shared exit of a function with a try/catch (restores the handler list, pops registers, ret 4), not a function of its own; the body is the simplest that compiles.
// FUNCTION: STARFLEETOP 0x0050ab99
int fn_0050ab99()
{
	return 0;
}
