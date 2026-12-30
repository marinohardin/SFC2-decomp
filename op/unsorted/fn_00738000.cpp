// Unit:      unsorted/fn_00738000.cpp
// Functions: 0x00738040 to 0x00738dcf, 38 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
#include <stdarg.h>

int fn_0073e253(FILE* stream);
void fn_0073e2e0(int temporary, FILE* stream);
int fn_0073d60c(FILE* stream, const char* format, va_list args);

// The runtime library's own assembly: it stores st0 on the stack and calls two helpers.
void fn_0073e0f8();
void fn_0073808d();

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00738070
void fn_00738070()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		call fn_0073e0f8
		call fn_0073808d
		add esp, 8
		ret
	}
}

extern int g_00c7fea4;
extern char g_007bbec8[];
extern char g_007bbeca[];
extern char g_0088eb40[];
extern char g_0088eb50[];
extern char g_0088f170[];
void fn_0073e085(unsigned int control);
void fn_0073e09c();
extern "C" void _math_exit();
extern "C" void _startOneArgErrorHandling();

// The runtime library's own assembly: the square root of st0.
// MATCH-ONLY: the emitted bytes are a jne to 0x0073e10e, inside the runtime's math exit code.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073808d
void fn_0073808d()
{
	__asm
	{
		push edx
		fstcw word ptr [esp]
		mov eax, dword ptr [esp + 0Ch]
		je special
		cmp word ptr [esp], 27Fh
		je masked
		call fn_0073e085
	masked:
		test eax, 80000000h
		jne negative
		fsqrt
	leaving:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 53h
		_emit 60h
		_emit 00h
		_emit 00h
		mov edx, 5
		lea ecx, [g_0088eb40]
		jmp _math_exit
	negative:
		test eax, 7FF00000h
		jne invalid
		test eax, 0FFFFFh
		jne invalid
		cmp dword ptr [esp + 8], 0
		jne invalid
		jmp leaving
	other:
		call fn_0073e09c
		jmp failed
	special:
		test eax, 0FFFFFh
		jne other
		cmp dword ptr [esp + 8], 0
		jne other
		and eax, 80000000h
		je leaving
	invalid:
		fstp st(0)
		fld tbyte ptr [g_0088f170]
		mov eax, 1
	failed:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 0F6h
		_emit 5Fh
		_emit 00h
		_emit 00h
		mov edx, 5
		lea ecx, [g_0088eb40]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

// FUNCTION: STARFLEETOP 0x0073812a
extern "C" int __cdecl fprintf(FILE* stream, const char* format, ...)
{
	fn_0073a9ef(stream);
	int temporary = fn_0073e253(stream);
	va_list args;
	va_start(args, format);
	int result = fn_0073d60c(stream, format, args);
	va_end(args);
	fn_0073e2e0(temporary, stream);
	fn_0073aa41(stream);
	return result;
}

FILE* fn_0073e47a();
FILE* fn_0073e30a(const char* path, const char* mode, int sharing, FILE* stream);

// HYPOTHESIS: 0x0073e47a reserves a locked stream before the open.
// FUNCTION: STARFLEETOP 0x00738166
FILE* fn_00738166(const char* path, const char* mode, int sharing)
{
	FILE* stream = fn_0073e47a();
	if (!stream)
		return 0;
	FILE* result = fn_0073e30a(path, mode, sharing, stream);
	fn_0073aa41(stream);
	return result;
}

// FUNCTION: STARFLEETOP 0x00738197
extern "C" FILE* __cdecl fopen(const char* path, const char* mode)
{
	return fn_00738166(path, mode, 0x40);
}

// The same assembly stub as 0x00738070.
void fn_007381cd();

__declspec(naked)
// FUNCTION: STARFLEETOP 0x007381b0
void fn_007381b0()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		call fn_0073e0f8
		call fn_007381cd
		add esp, 8
		ret
	}
}

// The runtime library's own assembly: the cosine of st0, reduced first when it is out of range.
// MATCH-ONLY: the emitted bytes are a jne to 0x0073e10e, as in 0x0073808d.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007381cd
void fn_007381cd()
{
	__asm
	{
		push edx
		fstcw word ptr [esp]
		je special
		cmp word ptr [esp], 27Fh
		je masked
		fldcw word ptr [g_007bbec8]
	masked:
		fcos
		fstsw ax
		sahf
		jp reduce
	leaving:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 17h
		_emit 5Fh
		_emit 00h
		_emit 00h
		mov edx, 12h
		lea ecx, [g_0088eb50]
		jmp _math_exit
	reduce:
		fld tbyte ptr [g_007bbeca]
		fxch st(1)
	again:
		fprem1
		fstsw ax
		sahf
		jp again
		fstp st(1)
		fcos
		jmp leaving
	other:
		call fn_0073e09c
		jmp failed
	special:
		test eax, 0FFFFFh
		jne other
		cmp dword ptr [esp + 8], 0
		jne other
		fstp st(0)
		fld tbyte ptr [g_0088f170]
		mov eax, 1
	failed:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 0C2h
		_emit 5Eh
		_emit 00h
		_emit 00h
		mov edx, 12h
		lea ecx, [g_0088eb50]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

#include <windows.h>

extern long g_00c81d4c;
extern int g_00c81d48;
void fn_0073b130(int index);
void fn_0073b191(int index);
extern unsigned long g_00c7ffdc;
int fn_007382cd(int value);

// FUNCTION: STARFLEETOP 0x0073825e
extern "C" int __cdecl tolower(int value)
{
	if (!g_00c7ffdc)
	{
		if (value >= 'A' && value <= 'Z')
			value += 'a' - 'A';
		return value;
	}
	int locked = 0;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	value = fn_007382cd(value);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return value;
}

extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
extern "C" int __cdecl _isctype(int, int);
int fn_0073ebbb(unsigned long locale, unsigned long flags, const char* src,
	int size, char* dest, int capacity, int page, int check);

// HYPOTHESIS: the caller already holds the locale lock. The high byte
// starts a double-byte character only when its classification has bit 15.
// FUNCTION: STARFLEETOP 0x007382cd
int fn_007382cd(int value)
{
	if (!g_00c7ffdc)
		return value >= 'A' && value <= 'Z' ? value + 32 : value;
	if (value < 256)
	{
		if (!(g_0088eddc > 1 ? _isctype(value, 1) : g_0088ebd0[value] & 1))
			return value;
	}
	char input[3];
	unsigned char output[3];
	int size;
	if (g_0088ebd0[(unsigned char)(value >> 8)] & 0x8000)
	{
		input[0] = (char)(value >> 8);
		input[1] = (char)value;
		input[2] = 0;
		size = 2;
	}
	else
	{
		input[0] = (char)value;
		input[1] = 0;
		size = 1;
	}
	int n = fn_0073ebbb(g_00c7ffdc, 0x100, input, size, (char*)output, 3, 0, 1);
	if (!n)
		return value;
	else
		return n == 1 ? output[0] : ((output[1] << 8) | output[0]);
}

extern unsigned long g_00c7ffd4[];

// The runtime library's own assembly: ASCII only without a locale, else 0x007382cd under the
// locale lock.
// MATCH-ONLY: the emitted bytes are compares of two byte registers in the encoding (opcode 38)
// that the inline assembler does not choose.
extern "C" {
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007383a0
int __cdecl stricmp(const char*, const char*)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		push ebx
		mov esi, dword ptr [ebp + 0Ch]
		mov edi, dword ptr [ebp + 8]
		lea eax, [g_00c7ffd4]
		cmp dword ptr [eax + 8], 0
		jne locale
		mov al, 0FFh
		align 4
	next:
		or al, al
		je finished
		mov al, byte ptr [esi]
		inc esi
		mov ah, byte ptr [edi]
		inc edi
		_emit 38h	// cmp ah, al
		_emit 0C4h
		je next
		sub al, 41h
		cmp al, 1Ah
		sbb cl, cl
		and cl, 20h
		add al, cl
		add al, 41h
		xchg ah, al
		sub al, 41h
		cmp al, 1Ah
		sbb cl, cl
		and cl, 20h
		add al, cl
		add al, 41h
		_emit 38h	// cmp al, ah
		_emit 0E0h
		je next
		sbb al, al
		sbb al, 0FFh
	finished:
		movsx eax, al
		jmp leaving
	locale:
		lock inc dword ptr [g_00c81d4c]
		cmp dword ptr [g_00c81d48], 0
		jg contended
		push 0
		jmp entered
	contended:
		lock dec dword ptr [g_00c81d4c]
		push 13h
		call fn_0073b130
		mov dword ptr [esp], 1
	entered:
		mov eax, 0FFh
		xor ebx, ebx
		align 4
	localeNext:
		or al, al
		je compared
		mov al, byte ptr [esi]
		inc esi
		mov bl, byte ptr [edi]
		inc edi
		_emit 38h	// cmp al, bl
		_emit 0D8h
		je localeNext
		push eax
		push ebx
		call fn_007382cd
		mov ebx, eax
		add esp, 4
		call fn_007382cd
		add esp, 4
		_emit 38h	// cmp bl, al
		_emit 0C3h
		je localeNext
		sbb eax, eax
		sbb eax, 0FFFFFFFFh
	compared:
		mov ebx, eax
		pop eax
		or eax, eax
		jne unlock
		lock dec dword ptr [g_00c81d4c]
		jmp unlocked
	unlock:
		push 13h
		call fn_0073b191
		add esp, 4
	unlocked:
		mov eax, ebx
	leaving:
		pop ebx
		pop esi
		pop edi
		leave
		ret
	}
}
}

// The runtime library's own assembly: a 256-bit set of the reject characters on the stack.
extern "C" {
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007384e0
size_t __cdecl strcspn(const char*, const char*)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push esi
		xor eax, eax
		push eax
		push eax
		push eax
		push eax
		push eax
		push eax
		push eax
		push eax
		mov edx, dword ptr [ebp + 0Ch]
		align 4
	collect:
		mov al, byte ptr [edx]
		or al, al
		je collected
		inc edx
		bts dword ptr [esp], eax
		jmp collect
	collected:
		mov esi, dword ptr [ebp + 8]
		or ecx, 0FFFFFFFFh
		align 4
	scan:
		inc ecx
		mov al, byte ptr [esi]
		or al, al
		je done
		inc esi
		bt dword ptr [esp], eax
		jae scan
	done:
		mov eax, ecx
		add esp, 20h
		pop esi
		leave
		ret
	}
}
}

#include <math.h>

unsigned int fn_0073f623(unsigned int control, unsigned int mask);
int fn_0073f4eb(double value);
double fn_0073ee0a(int operation, double value, unsigned int control);
double fn_0073ee5e(int flags, int operation, double value, double result, unsigned int control);

// HYPOTHESIS: operation 21 distinguishes fabs in the error handler.
// Non-finite inputs use the classifier at 0x0073f4eb.
// FUNCTION: STARFLEETOP 0x0073851e
extern "C" double __cdecl fabs(double value)
{
	unsigned int control = fn_0073f623(0x133f, 0xffff);
	if ((((unsigned short*)&value)[3] & 0x7ff0) == 0x7ff0)
	{
		switch (fn_0073f4eb(value))
		{
		case 1:
			fn_0073f623(control, 0xffff);
			return value;
		case 2:
			return (fn_0073f623(control, 0xffff), -value);
		case 3:
			return fn_0073ee0a(21, value, control);
		default:
			return fn_0073ee5e(8, 21, value, value + 1.0, control);
		}
	}
	double result;
	((unsigned long*)&result)[1] = ((unsigned long*)&value)[1] & 0x7fffffff;
	((unsigned long*)&result)[0] = ((unsigned long*)&value)[0];
	fn_0073f623(control, 0xffff);
	return result;
}

#include <stdlib.h>

// FUNCTION: STARFLEETOP 0x007385d3
extern "C" int __cdecl abs(int value)
{
	return value < 0 ? -value : value;
}

// HYPOTHESIS: the shared per-thread object is viewed as bytes here.
unsigned char* fn_0073c023();

// FUNCTION: STARFLEETOP 0x007385de
extern "C" void __cdecl srand(unsigned int seed)
{
	*(unsigned int*)(fn_0073c023() + 0x14) = seed;
}

int fn_0073867c(int value);

// FUNCTION: STARFLEETOP 0x0073860d
extern "C" int __cdecl toupper(int value)
{
	if (!g_00c7ffdc)
	{
		if (value >= 'a' && value <= 'z')
			value -= 'a' - 'A';
		return value;
	}
	int locked = 0;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	value = fn_0073867c(value);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return value;
}

int fn_0073ebbb(unsigned long locale, unsigned long flags, const char* src,
	int size, char* dest, int capacity, int page, int check);

// HYPOTHESIS: the caller already holds the locale lock. The high byte
// starts a double-byte character only when its classification has bit 15.
// FUNCTION: STARFLEETOP 0x0073867c
int fn_0073867c(int value)
{
	if (!g_00c7ffdc)
	{
		if (value >= 'a' && value <= 'z')
			value -= 'a' - 'A';
		return value;
	}
	if (value < 256)
	{
		int lower = g_0088eddc > 1 ? _isctype(value, 2) : g_0088ebd0[value] & 2;
		if (!lower)
			return value;
	}
	char input[3];
	unsigned char output[3];
	int size;
	if (g_0088ebd0[(unsigned char)(value >> 8)] & 0x8000)
	{
		input[0] = (char)(value >> 8);
		input[1] = (char)value;
		input[2] = 0;
		size = 2;
	}
	else
	{
		input[0] = (char)value;
		input[1] = 0;
		size = 1;
	}
	int n = fn_0073ebbb(g_00c7ffdc, 0x200, input, size, (char*)output, 3, 0, 1);
	if (!n)
		return value;
	else
		return n == 1 ? output[0] : ((output[1] << 8) | output[0]);
}

void fn_007376e6(unsigned long error);

// FUNCTION: STARFLEETOP 0x00738748
int fn_00738748(const char* path)
{
	DWORD error;
	if (!DeleteFileA(path))
		error = GetLastError();
	else
		error = 0;
	if (error)
	{
		fn_007376e6(error);
		return -1;
	}
	return 0;
}

int fn_0073c52d(FILE* stream);

// FUNCTION: STARFLEETOP 0x00738772
extern "C" char* __cdecl fgets(char* dest, int count, FILE* stream)
{
	char* next = dest;
	char* result = dest;
	if (count <= 0)
		return 0;
	fn_0073a9ef(stream);
	while (--count)
	{
		int ch = --stream->_cnt >= 0 ? (unsigned char)*stream->_ptr++ : fn_0073c52d(stream);
		if (ch == EOF)
		{
			if (next == dest)
			{
				result = 0;
				goto unlock;
			}
			break;
		}
		*next++ = (char)ch;
		if ((char)ch == '\n')
			break;
	}
	*next = 0;
unlock:
	fn_0073aa41(stream);
	return result;
}

// MATCH-ONLY: the unaligned path of strcmp at 0x007387e0. The emitted bytes are short jumps
// into 0x007387e0: 0x007387f0, 0x00738820 and 0x00738824.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073882a
void fn_0073882a()
{
	__asm
	{
		mov edi, edi
		test edx, 1
		je words
		mov al, byte ptr [edx]
		inc edx
		cmp al, byte ptr [ecx]
		_emit 75h
		_emit 0E9h
		inc ecx
		or al, al
		_emit 74h
		_emit 0E0h
		test edx, 2
		_emit 74h
		_emit 0A8h
	words:
		mov ax, word ptr [edx]
		add edx, 2
		cmp al, byte ptr [ecx]
		_emit 75h
		_emit 0D2h
		or al, al
		_emit 74h
		_emit 0CAh
		cmp ah, byte ptr [ecx + 1]
		_emit 75h
		_emit 0C9h
		or ah, ah
		_emit 74h
		_emit 0C1h
		add ecx, 2
		_emit 0EBh
		_emit 8Ch
	}
}

// The runtime library's own assembly, as 0x007383a0 with a limit on the length.
// MATCH-ONLY: the emitted bytes are byte compares, as in 0x007383a0.
extern "C" {
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007388f0
int __cdecl strnicmp(const char*, const char*, size_t)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		push ebx
		mov ecx, dword ptr [ebp + 10h]
		or ecx, ecx
		je leaving
		mov esi, dword ptr [ebp + 8]
		mov edi, dword ptr [ebp + 0Ch]
		lea eax, [g_00c7ffd4]
		cmp dword ptr [eax + 8], 0
		jne locale
		mov bh, 41h
		mov bl, 5Ah
		mov dh, 20h
		align 4
	next:
		mov ah, byte ptr [esi]
		or ah, ah
		mov al, byte ptr [edi]
		je ended
		or al, al
		je ended
		inc esi
		inc edi
		_emit 38h	// cmp ah, bh
		_emit 0FCh
		jb firstLower
		_emit 38h	// cmp ah, bl
		_emit 0DCh
		ja firstLower
		add ah, dh
	firstLower:
		_emit 38h	// cmp al, bh
		_emit 0F8h
		jb secondLower
		_emit 38h	// cmp al, bl
		_emit 0D8h
		ja secondLower
		add al, dh
	secondLower:
		_emit 38h	// cmp ah, al
		_emit 0C4h
		jne different
		dec ecx
		jne next
	ended:
		xor ecx, ecx
		_emit 38h	// cmp ah, al
		_emit 0C4h
		je leaving
	different:
		mov ecx, 0FFFFFFFFh
		jb leaving
		neg ecx
		jmp leaving
	locale:
		lock inc dword ptr [g_00c81d4c]
		cmp dword ptr [g_00c81d48], 0
		jg contended
		push 0
		jmp entered
	contended:
		lock dec dword ptr [g_00c81d4c]
		mov ebx, ecx
		push 13h
		call fn_0073b130
		mov dword ptr [esp], 1
		mov ecx, ebx
	entered:
		xor eax, eax
		xor ebx, ebx
		align 4
	localeNext:
		mov al, byte ptr [esi]
		or eax, eax
		mov bl, byte ptr [edi]
		je localeEnded
		or ebx, ebx
		je localeEnded
		inc esi
		inc edi
		push ecx
		push eax
		push ebx
		call fn_007382cd
		mov ebx, eax
		add esp, 4
		call fn_007382cd
		add esp, 4
		pop ecx
		cmp eax, ebx
		jne localeDifferent
		dec ecx
		jne localeNext
	localeEnded:
		xor ecx, ecx
		cmp eax, ebx
		je compared
	localeDifferent:
		mov ecx, 0FFFFFFFFh
		jb compared
		neg ecx
	compared:
		pop eax
		or eax, eax
		jne unlock
		lock dec dword ptr [g_00c81d4c]
		jmp leaving
	unlock:
		mov ebx, ecx
		push 13h
		call fn_0073b191
		add esp, 4
		mov ecx, ebx
	leaving:
		mov eax, ecx
		pop ebx
		pop esi
		pop edi
		leave
		ret
	}
}
}

// FUNCTION: STARFLEETOP 0x007389f1
extern "C" int __cdecl isdigit(int value)
{
	return g_0088eddc > 1 ? _isctype(value, 4) : g_0088ebd0[value] & 4;
}

// FUNCTION: STARFLEETOP 0x00738a19
extern "C" int __cdecl isspace(int value)
{
	return g_0088eddc > 1 ? _isctype(value, 8) : g_0088ebd0[value] & 8;
}

// FUNCTION: STARFLEETOP 0x00738a41
extern "C" int __cdecl isalnum(int value)
{
	return g_0088eddc > 1 ? _isctype(value, 0x107) : g_0088ebd0[value] & 0x107;
}

#include <string.h>

extern unsigned char g_00c81c41[];
char* fn_0073faa0(char* dest, const char* src, size_t n);

// HYPOTHESIS: split a path at its last separator and its final extension.
// 0x00537bc2 declares the C linkage. A lead byte consumes the next byte.
// FUNCTION: STARFLEETOP 0x00738a6f
extern "C" void fn_00738a6f(const char* path, char* drive, char* dir, char* name, char* extension)
{
	const char* dot = 0;
	if (strlen(path) >= 1 && path[1] == ':')
	{
		if (drive)
		{
			fn_0073faa0(drive, path, 2);
			drive[2] = 0;
		}
		path += 2;
	}
	else if (drive)
		*drive = 0;
	const char* leaf = 0;
	const char* p = path;
	const size_t maximum = 255;
	for (; *p; ++p)
	{
		if (g_00c81c41[(unsigned char)*p] & 4)
			++p;
		else if (*p == '/' || *p == '\\')
			leaf = p + 1;
		else if (*p == '.')
			dot = p;
	}
	if (leaf)
	{
		if (dir)
		{
			size_t n = (size_t)(leaf - path) < maximum ? leaf - path : maximum;
			fn_0073faa0(dir, path, n);
			dir[n] = 0;
		}
		path = leaf;
	}
	else if (dir)
		*dir = 0;
	if (dot && dot >= path)
	{
		if (name)
		{
			size_t n = (size_t)(dot - path) < maximum ? dot - path : maximum;
			fn_0073faa0(name, path, n);
			name[n] = 0;
		}
		if (extension)
		{
			size_t n = (size_t)(p - dot) < maximum ? p - dot : maximum;
			fn_0073faa0(extension, dot, n);
			extension[n] = 0;
		}
	}
	else
	{
		if (name)
		{
			size_t n = (size_t)(p - path) < maximum ? p - path : maximum;
			fn_0073faa0(name, path, n);
			name[n] = 0;
		}
		if (extension)
			*extension = 0;
	}
}

void fn_0073b130(int lock);
void fn_0073b191(int lock);
char* fn_00738bdd(int drive, char* buffer, int length);

// FUNCTION: STARFLEETOP 0x00738bb6
extern "C" char* __cdecl getcwd(char* buffer, int length)
{
	fn_0073b130(12);
	char* result = fn_00738bdd(0, buffer, length);
	fn_0073b191(12);
	return result;
}

#include <errno.h>

int fn_00738cb2(int drive);
unsigned long* fn_00737762();

// HYPOTHESIS: 0x00738bb6 requests the current directory with drive zero.
// Without a destination, length is the minimum allocation.
// FUNCTION: STARFLEETOP 0x00738bdd
char* fn_00738bdd(int drive, char* buffer, int length)
{
	char path[MAX_PATH];
	char* tail;
	unsigned int size;
	if (drive)
	{
		if (!fn_00738cb2(drive))
		{
			*fn_00737762() = ERROR_INVALID_DRIVE;
			errno = EACCES;
			return 0;
		}
		char name[4];
		name[0] = (char)(drive + '@');
		name[1] = ':';
		name[2] = '.';
		name[3] = 0;
		size = GetFullPathNameA(name, MAX_PATH, path, &tail);
	}
	else
		size = GetCurrentDirectoryA(MAX_PATH, path);
	if (!size || ++size > MAX_PATH)
		return 0;
	if (!buffer)
	{
		buffer = (char*)malloc((int)size > length ? (int)size : length);
		if (!buffer)
		{
			errno = ENOMEM;
			return 0;
		}
	}
	else if ((int)size > length)
	{
		errno = ERANGE;
		return 0;
	}
	return strcpy(buffer, path);
}

// HYPOTHESIS: drive zero means the current drive. Other drives start at one.
// FUNCTION: STARFLEETOP 0x00738cb2
int fn_00738cb2(int drive)
{
	if (!drive)
		return 1;
	char root[4];
	root[0] = (char)('@' + drive);
	root[1] = ':';
	root[2] = '\\';
	root[3] = 0;
	UINT type = GetDriveTypeA(root);
	return type != DRIVE_UNKNOWN && type != DRIVE_NO_ROOT_DIR;
}

// FUNCTION: STARFLEETOP 0x00738ce9
int fn_00738ce9(const char* from, const char* to)
{
	DWORD error;
	if (!MoveFileA(from, to))
		error = GetLastError();
	else
		error = 0;
	if (error)
	{
		fn_007376e6(error);
		return -1;
	}
	return 0;
}

#include <mbstring.h>
#include <sys/stat.h>

// HYPOTHESIS: 0x00738dcf maps file attributes and a path to the mode
// reported by stat. A drive root must be marked as a directory.
// FUNCTION: STARFLEETOP 0x00738d17
int fn_00738d17(unsigned int attributes, const char* path)
{
	attributes &= 0xff;
	const char* name = path;
	if (name[1] == ':')
		name += 2;
	unsigned int mode = ((*name == '\\' || *name == '/') && !name[1]) ||
		(attributes & 0x10) || !*name ? _S_IFDIR | _S_IEXEC : _S_IFREG;
	mode |= (((unsigned char)~attributes & 1) | 2) << 7;
	const unsigned char* ext = _mbsrchr((const unsigned char*)path, '.');
	if (ext && (!_mbsicmp(ext, (const unsigned char*)".exe") ||
		!_mbsicmp(ext, (const unsigned char*)".cmd") ||
		!_mbsicmp(ext, (const unsigned char*)".bat") ||
		!_mbsicmp(ext, (const unsigned char*)".com")))
		mode |= _S_IEXEC;
	mode |= (mode >> 3) & 070;
	mode |= (mode >> 6) & 07;
	return mode;
}

#include <time.h>

char* fn_0073fef4(const char* text, const char* chars);
int fn_0073fe79(int ch);
int fn_0073fe36();
char* fn_0073fd91(char* dest, const char* path, size_t capacity);
int fn_0073908a(const char* path);
time_t fn_0073fccf(int year, int month, int day, int hour, int minute, int second, int dst);

// HYPOTHESIS: a drive or share root can succeed when FindFirstFile fails.
// Its three timestamps all use midnight on 1 January 1980.
// FUNCTION: STARFLEETOP 0x00738dcf
int fn_00738dcf(const char* path, struct _stat* info)
{
	int drive;
	if (fn_0073fef4(path, "?*"))
	{
		errno = ENOENT;
		*fn_00737762() = ERROR_FILE_NOT_FOUND;
		return -1;
	}
	if (path[1] == ':')
	{
		if (path[0] && !path[2])
		{
			errno = ENOENT;
			*fn_00737762() = ERROR_FILE_NOT_FOUND;
			return -1;
		}
		drive = fn_0073fe79(path[0]) - 'a' + 1;
	}
	else
		drive = fn_0073fe36();
	WIN32_FIND_DATAA data;
	HANDLE handle = FindFirstFileA(path, &data);
	SYSTEMTIME parts;
	FILETIME local;
	if (handle == INVALID_HANDLE_VALUE)
	{
		char buffer[MAX_PATH];
		char* full;
		if (fn_0073fef4(path, "./\\") &&
			(full = fn_0073fd91(buffer, path, MAX_PATH)) &&
			(strlen(full) == 3 || fn_0073908a(full)) && GetDriveTypeA(full) > 1)
		{
			data.dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;
			data.nFileSizeLow = data.nFileSizeHigh = 0;
			data.cFileName[0] = 0;
			info->st_ctime = info->st_atime = info->st_mtime = fn_0073fccf(1980, 1, 1, 0, 0, 0, -1);
		}
		else
		{
			errno = ENOENT;
			*fn_00737762() = ERROR_FILE_NOT_FOUND;
			return -1;
		}
	}
	else
	{
		if (!FileTimeToLocalFileTime(&data.ftLastWriteTime, &local) || !FileTimeToSystemTime(&local, &parts))
		{
			fn_007376e6(GetLastError());
			FindClose(handle);
			return -1;
		}
		info->st_mtime = fn_0073fccf(parts.wYear, parts.wMonth, parts.wDay, parts.wHour, parts.wMinute, parts.wSecond, -1);
		if (data.ftLastAccessTime.dwLowDateTime || data.ftLastAccessTime.dwHighDateTime)
		{
			if (!FileTimeToLocalFileTime(&data.ftLastAccessTime, &local) || !FileTimeToSystemTime(&local, &parts))
			{
				fn_007376e6(GetLastError());
				FindClose(handle);
				return -1;
			}
			info->st_atime = fn_0073fccf(parts.wYear, parts.wMonth, parts.wDay, parts.wHour, parts.wMinute, parts.wSecond, -1);
		}
		else
			info->st_atime = info->st_mtime;
		if (data.ftCreationTime.dwLowDateTime || data.ftCreationTime.dwHighDateTime)
		{
			if (!FileTimeToLocalFileTime(&data.ftCreationTime, &local) || !FileTimeToSystemTime(&local, &parts))
			{
				fn_007376e6(GetLastError());
				FindClose(handle);
				return -1;
			}
			info->st_ctime = fn_0073fccf(parts.wYear, parts.wMonth, parts.wDay, parts.wHour, parts.wMinute, parts.wSecond, -1);
		}
		else
			info->st_ctime = info->st_mtime;
		FindClose(handle);
	}
	info->st_mode = (unsigned short)fn_00738d17(data.dwFileAttributes, path);
	info->st_size = data.nFileSizeLow;
	info->st_rdev = info->st_dev = drive - 1;
	info->st_nlink = 1;
	info->st_uid = info->st_gid = info->st_ino = 0;
	return 0;
}
