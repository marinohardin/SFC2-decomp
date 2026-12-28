// Unit:      unsorted/fn_00735CD5.cpp
// Functions: 0x00735cd5 to 0x00735fbb, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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
