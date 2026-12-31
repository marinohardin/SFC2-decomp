// Unit:      unsorted/fn_00735CD5.cpp
// Functions: 0x00735cd5 to 0x00735fbb, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

void fn_00735d07();
int fn_0073b1f6();
void fn_0073b1a6();
extern int g_00c7fea8;
typedef int (__cdecl *tExitFunc_00735dbd)(void);
tExitFunc_00735dbd fn_00735d3f(tExitFunc_00735dbd func);

// HYPOTHESIS: the C library's floating point initialisation.
// FUNCTION: STARFLEETOP 0x00735cf0
void fn_00735cf0()
{
	fn_00735d07();
	g_00c7fea8 = fn_0073b1f6();
	fn_0073b1a6();
	__asm fnclex
}

// HYPOTHESIS: the exit table spans these pointers. The helpers take and release lock 13.
extern tExitFunc_00735dbd *g_00c81d5c;
extern tExitFunc_00735dbd *g_00c81d58;
void fn_0073b739();
void fn_0073b742();
unsigned long fn_0072f110(void *memory);
extern "C" void *__cdecl realloc(void *memory, unsigned int bytes);

// HYPOTHESIS: register an exit callback, growing the table by four entries if necessary.
// FUNCTION: STARFLEETOP 0x00735d3f
tExitFunc_00735dbd fn_00735d3f(tExitFunc_00735dbd func)
{
	fn_0073b739();
	tExitFunc_00735dbd result;
	if (fn_0072f110(g_00c81d5c) < (unsigned long)((char *)g_00c81d58 - (char *)g_00c81d5c) + sizeof(func))
	{
		tExitFunc_00735dbd *next = (tExitFunc_00735dbd *)realloc(g_00c81d5c, fn_0072f110(g_00c81d5c) + 4 * sizeof(func));
		if (!next)
		{
			result = 0;
			goto done;
		}
		g_00c81d58 = next + (g_00c81d58 - g_00c81d5c);
		g_00c81d5c = next;
	}
	*g_00c81d58++ = func;
	result = func;
done:
	fn_0073b742();
	return result;
}

// FUNCTION: STARFLEETOP 0x00735dbd
extern "C" int __cdecl atexit(void (__cdecl *func)(void))
{
	return fn_00735d3f((tExitFunc_00735dbd)func) == 0 ? -1 : 0;
}

// MATCH-ONLY: the original has no epilogue after the final jump, and VC6 SP4 writes one for a
// function that is not naked, so the prologue is written out. [ebp+8] is the target, [ebp+0xc]
// the registration record and [ebp-4] the frame pointer to restore. __declspec stands above the
// annotation because the manifest tool cannot read it on the definition's line.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735e7b
void __stdcall fn_00735e7b(void *target, void *registration)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push ecx
		push ebx
		push esi
		push edi
		mov eax, [ebp + 0xc]
		add eax, 0xc
		mov [ebp - 4], eax
		mov ebx, fs:[0]
		mov eax, [ebx]
		mov fs:[0], eax
		mov eax, [ebp + 8]
		mov ebx, [ebp + 0xc]
		mov esp, [ebx - 4]
		mov ebp, [ebp - 4]
		jmp eax
	}
}

// MATCH-ONLY: the two calls of a member function through eax, written in assembly: each takes
// its return address and the object off the stack and jumps to the function.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735eaf
void __stdcall fn_00735eaf(void *object, void *function)
{
	__asm
	{
		pop eax
		pop ecx
		xchg dword ptr [esp], eax
		jmp eax
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735eb6
void __stdcall fn_00735eb6(void *object, void *function)
{
	__asm
	{
		pop eax
		pop ecx
		xchg dword ptr [esp], eax
		jmp eax
	}
}

extern "C" void __stdcall RtlUnwind(void *frame, void *target, void *record, void *value);

// HYPOTHESIS: unwind to the supplied frame, clear the unwinding flag and relink the saved record.
// MATCH-ONLY: written out in assembly. The original reads like C++ compiled without global
// optimisation: from C++ this unit's settings keep record in a register and save only the registers
// used (62%). The unwind target is a label inside this frame.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735ebd
void __stdcall fn_00735ebd(void *frame, void *record)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push ecx
		push ecx
		push ebx
		push esi
		push edi
		mov eax, fs:[0]
		mov [ebp - 8], eax
		mov dword ptr [ebp - 4], offset resume
		push 0
		push record
		push dword ptr [ebp - 4]
		push frame
		call RtlUnwind
	resume:
		mov eax, record
		mov eax, [eax + 4]
		and al, 0fdh
		mov ecx, record
		mov [ecx + 4], eax
		mov eax, fs:[0]
		mov ebx, [ebp - 8]
		mov [ebx], eax
		mov fs:[0], ebx
		pop edi
		pop esi
		pop ebx
		leave
		ret 8
	}
}

// The frame handler's worker.
int fn_0073b765(void *except, void *registration, void *context, void *dispatcher,
	void *funcInfo, int catchDepth, void *marker, int recursive);

extern "C" void *__stdcall _CallSettingFrame(void *handler, void *registration, unsigned long code);

// HYPOTHESIS: the record fn_00735f42 puts on the exception chain around a catch block.
struct tCatchGuard_00735f42
{
	void *next;
	void *handler;
	void *funcInfo;
	void *registration;
	int catchDepth;
};

int fn_00735f96(void *except, tCatchGuard_00735f42 *guard, void *context, void *dispatcher);

// MATCH-ONLY: the function table arrives in eax, so the prologue and epilogue are written out.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735f0c
int fn_00735f0c(void *except, void *registration, void *context, void *dispatcher)
{
	void *funcInfo;

	__asm
	{
		push ebp
		mov ebp, esp
		sub esp, 4
		push ebx
		push esi
		push edi
		cld
		mov funcInfo, eax
	}

	int result;
	result = fn_0073b765(except, registration, context, dispatcher, funcInfo, 0, 0, 0);

	__asm
	{
		pop edi
		pop esi
		pop ebx
		mov eax, result
		mov esp, ebp
		pop ebp
		ret
	}
}

// FUNCTION: STARFLEETOP 0x00735f42
void *fn_00735f42(void *registration, void *funcInfo, void *handler, int catchDepth, unsigned long code)
{
	tCatchGuard_00735f42 guard = { 0, (void *)fn_00735f96, funcInfo, registration, catchDepth + 1 };
	void *continuation;

	__asm
	{
		mov eax, fs:[0]
		mov guard.next, eax
		lea eax, guard
		mov fs:[0], eax
	}
	continuation = _CallSettingFrame(handler, registration, code);
	__asm
	{
		mov eax, guard.next
		mov fs:[0], eax
	}
	return continuation;
}

// FUNCTION: STARFLEETOP 0x00735f96
int fn_00735f96(void *except, tCatchGuard_00735f42 *guard, void *context, void *dispatcher)
{
	__asm cld
	return fn_0073b765(except, guard->registration, context, 0, guard->funcInfo, guard->catchDepth,
		guard, 0);
}
