// Unit:      unsorted/fn_00739000.cpp
// Functions: 0x0073908a to 0x00739f4d, 40 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

// HYPOTHESIS: 0x00738dcf accepts a network share root with one optional trailing separator.
// FUNCTION: STARFLEETOP 0x0073908a
int fn_0073908a(const char* path)
{
	if (strlen(path) < 5 || (path[0] != '\\' && path[0] != '/') ||
		(path[1] != '\\' && path[1] != '/'))
		return 0;
	const char* p = path + 3;
	while (*p && *p != '\\' && *p != '/')
		++p;
	if (!*p || !p[1])
		return 0;
	++p;
	while (*p && *p != '\\' && *p != '/')
		++p;
	if (*p && p[1])
		return 0;
	return 1;
}

#include <windows.h>
#include <time.h>

extern SYSTEMTIME g_00c7feb8;
extern int g_00c7feb0;
time_t fn_0073fccf(int year, int month, int day, int hour, int minute, int second, int dst);

// HYPOTHESIS: the cached daylight-saving flag is valid within one UTC minute.
// FUNCTION: STARFLEETOP 0x007390fa
extern "C" time_t __cdecl time(time_t* out)
{
	SYSTEMTIME local;
	SYSTEMTIME utc;
	TIME_ZONE_INFORMATION zone;
	GetLocalTime(&local);
	GetSystemTime(&utc);
	int dst;
	if (utc.wMinute == g_00c7feb8.wMinute && utc.wHour == g_00c7feb8.wHour &&
		utc.wDay == g_00c7feb8.wDay && utc.wMonth == g_00c7feb8.wMonth &&
		utc.wYear == g_00c7feb8.wYear)
		dst = g_00c7feb0;
	else
	{
		DWORD state = GetTimeZoneInformation(&zone);
		if (state != TIME_ZONE_ID_INVALID)
		{
			if (state == TIME_ZONE_ID_DAYLIGHT && zone.DaylightDate.wMonth && zone.DaylightBias)
				dst = 1;
			else
				dst = 0;
		}
		else
			dst = -1;
		g_00c7feb8 = utc;
		g_00c7feb0 = dst;
	}
	time_t result = fn_0073fccf(local.wYear, local.wMonth, local.wDay, local.wHour, local.wMinute, local.wSecond, dst);
	if (out)
		*out = result;
	return result;
}

// FUNCTION: STARFLEETOP 0x007391d6
extern "C" double __cdecl difftime(time_t time1, time_t time0)
{
	return (double)(time1 - time0);
}

#include <stddef.h>

// FUNCTION: STARFLEETOP 0x007391e7
extern "C" size_t __cdecl wcslen(const wchar_t* text)
{
	const wchar_t* end = text;
	while (*end++)
		;
	return end - text - 1;
}

void fn_00739231(unsigned long value, char* text, unsigned int radix, int negative);

// FUNCTION: STARFLEETOP 0x00739204
extern "C" char* __cdecl _itoa(int value, char* text, int radix)
{
	if (radix == 10 && value < 0)
		fn_00739231(value, text, 10, 1);
	else
		fn_00739231(value, text, radix, 0);
	return text;
}

// FUNCTION: STARFLEETOP 0x00739231
void fn_00739231(unsigned long value, char* text, unsigned int radix, int negative)
{
	if (negative)
	{
		*text++ = '-';
		value = -value;
	}
	char* first = text;
	do
	{
		unsigned int digit = (unsigned int)(value % radix);
		value /= radix;
		if (digit > 9)
			*text++ = (char)('a' + digit - 10);
		else
			*text++ = (char)('0' + digit);
	} while (value > 0);
	*text = 0;
	--text;
	do
	{
		char temp = *text;
		*text = *first;
		*first = temp;
		--text;
		++first;
	} while (first < text);
}

// The runtime library's own assembly: it stores st0 on the stack and calls two helpers.
void fn_0073e0f8();
void fn_007392ad();

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739290
void fn_00739290()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		call fn_0073e0f8
		call fn_007392ad
		add esp, 8
		ret
	}
}

extern int g_00c7fea4;
extern char g_0088eb60[];
extern char g_0088f170[];
extern char g_0088f17a[];
void fn_0073e085(unsigned int control);
void fn_0073e09c();
extern "C" void _math_exit();
extern "C" void _startOneArgErrorHandling();

// The runtime library's own assembly: the arc sine of st0.
// MATCH-ONLY: the emitted bytes are a jne to 0x0073e10e, inside the runtime's math exit code.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007392ad
void fn_007392ad()
{
	__asm
	{
		push edx
		fstcw word ptr [esp]
		je special
		cmp word ptr [esp], 27Fh
		je masked
		call fn_0073e085
	masked:
		cmp eax, 3FF00000h
		jae large
		fld1
		fadd st(0), st(1)
		fld1
		fsub st(0), st(2)
		fmulp st(1), st(0)
		fsqrt
		fpatan
	leaving:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 2Bh
		_emit 4Eh
		_emit 00h
		_emit 00h
		mov edx, 0Eh
		lea ecx, [g_0088eb60]
		jmp _math_exit
	large:
		ja invalid
		mov eax, dword ptr [esp + 0Ch]
		mov ecx, eax
		and eax, 0FFFFFh
		or eax, dword ptr [esp + 8]
		jne invalid
		and ecx, 80000000h
		fstp st(0)
		fld tbyte ptr [g_0088f17a]
		je leaving
		fchs
		jmp leaving
	other:
		call fn_0073e09c
		jmp failed
	special:
		test eax, 0FFFFFh
		jne other
		cmp dword ptr [esp + 8], 0
		jne other
	invalid:
		fstp st(0)
		fld tbyte ptr [g_0088f170]
		mov eax, 1
	failed:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 0C5h
		_emit 4Dh
		_emit 00h
		_emit 00h
		mov edx, 0Eh
		lea ecx, [g_0088eb60]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

// The 9-byte entries in this file load their argument and run on into the next function.
void fn_0073937d();
extern "C" void _fload_withFB();

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739360
void fn_00739360()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		call fn_0073e0f8
		call fn_0073937d
		add esp, 8
		ret
	}
}

extern "C" {
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739374
double __cdecl tan(double)
{
	__asm
	{
		lea edx, [esp + 4]
		call _fload_withFB
	}
}
}

extern char g_007bbec8[];
extern char g_007bbeca[];
extern char g_0088eb70[];

// The runtime library's own assembly: the tangent of st0.
// MATCH-ONLY: the emitted bytes are a jne to 0x0073e10e, inside the runtime's math exit code.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073937d
void fn_0073937d()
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
		fptan
		fstsw ax
		sahf
		jp reduce
		fstp st(0)
	leaving:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 65h
		_emit 4Dh
		_emit 00h
		_emit 00h
		mov edx, 20h
		lea ecx, [g_0088eb70]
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
		fptan
		fstp st(0)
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
		_emit 0Eh
		_emit 4Dh
		_emit 00h
		_emit 00h
		mov edx, 20h
		lea ecx, [g_0088eb70]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

#include <stdlib.h>

void fn_007395b4(char* first, char* second, unsigned int width);
void fn_00739566(char* low, char* high, unsigned int width,
	int (__cdecl *compare)(const void*, const void*));

// The 0x78 bytes between the stack bases allow 30 pending ranges.
// Each high pointer denotes the last element of its range.
// FUNCTION: STARFLEETOP 0x00739412
extern "C" void __cdecl qsort(void* base, size_t count, size_t width,
	int (__cdecl *compare)(const void*, const void*))
{
	char* lows[30];
	char* highs[30];
	if (count < 2 || !width)
		return;
	int level = 0;
	char* low = (char*)base;
	char* high = low + (count - 1) * width;
	for (;;)
	{
		size_t n = (high - low) / width + 1;
		if (n <= 8)
			fn_00739566(low, high, width, compare);
		else
		{
			fn_007395b4(low + (n / 2) * width, low, width);
			char* left = low;
			char* right = high + width;
			for (;;)
			{
				do
					left += width;
				while (left <= high && compare(left, low) <= 0);
				do
					right -= width;
				while (right > low && compare(right, low) >= 0);
				if (right < left)
					break;
				fn_007395b4(left, right, width);
			}
			fn_007395b4(low, right, width);
			if (right - low - 1 >= high - left)
			{
				if (low + width < right)
				{
					lows[level] = low;
					highs[level] = right - width;
					++level;
				}
				if (left < high)
				{
					low = left;
					continue;
				}
			}
			else
			{
				if (left < high)
				{
					lows[level] = left;
					highs[level] = high;
					++level;
				}
				if (low + width < right)
				{
					high = right - width;
					continue;
				}
			}
		}
		if (--level < 0)
			return;
		low = lows[level];
		high = highs[level];
	}
}

// The high argument addresses the last element, not the end of the array.
// FUNCTION: STARFLEETOP 0x00739566
void fn_00739566(char* low, char* high, unsigned int width, int (__cdecl *compare)(const void*, const void*))
{
	while (high > low)
	{
		char* best = low;
		for (char* p = low + width; p <= high; p += width)
			if (compare(p, best) > 0)
				best = p;
		fn_007395b4(best, high, width);
		high -= width;
	}
}

// 0x00739412 passes two element addresses and the element width.
// FUNCTION: STARFLEETOP 0x007395b4
void fn_007395b4(char* first, char* second, unsigned int width)
{
	if (first != second)
		while (width--)
		{
			char saved = *first;
			*first++ = *second;
			*second++ = saved;
		}
}

void fn_007395fd();

__declspec(naked)
// FUNCTION: STARFLEETOP 0x007395e0
void fn_007395e0()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		call fn_0073e0f8
		call fn_007395fd
		add esp, 8
		ret
	}
}

extern "C" {
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007395f4
double __cdecl fn_007395f4(double)
{
	__asm
	{
		lea edx, [esp + 4]
		call _fload_withFB
	}
}
}

extern char g_0088eb80[];

// MATCH-ONLY: the emitted bytes are a jne to 0x0073e10e, inside the runtime's math exit code,
// and a short jump to 0x00739660, inside 0x0073965b.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007395fd
void fn_007395fd()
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
		fld1
		fpatan
	leaving:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 0EBh
		_emit 4Ah
		_emit 00h
		_emit 00h
		mov edx, 0Fh
		lea ecx, [g_0088eb80]
		jmp _math_exit
	other:
		call fn_0073e09c
		_emit 0EBh
		_emit 26h
	special:
		test eax, 0FFFFFh
		jne other
		cmp dword ptr [esp + 8], 0
		jne other
		fstp st(0)
		fld tbyte ptr [g_0088f17a]
		test eax, 80000000h
		je leaving
		fchs
		jmp leaving
	}
}

// MATCH-ONLY: the emitted bytes are a jne to 0x0073e10e, as in 0x007395fd.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073965b
void fn_0073965b()
{
	__asm
	{
		mov eax, 1
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 0A1h
		_emit 4Ah
		_emit 00h
		_emit 00h
		mov edx, 0Fh
		lea ecx, [g_0088eb80]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

void fn_00739772();

extern "C" {
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739750
void __cdecl _CIpow()
{
	__asm
	{
		sub esp, 10h
		fxch st(1)
		fstp qword ptr [esp]
		fst qword ptr [esp + 8]
		mov eax, dword ptr [esp + 0Ch]
		call fn_00739772
		add esp, 10h
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739769
double __cdecl fn_00739769(double, double)
{
	__asm
	{
		lea edx, [esp + 0x0c]
		call _fload_withFB
	}
}
}

// HYPOTHESIS: the routine runs on past the 78 bytes scored here; their last byte is the first of
// the fyl2x at 0x007397bf, which is left out.
// MATCH-ONLY: the emitted bytes are jumps to 0x00739839, 0x00739835, 0x007398a8 and 0x00739920.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739772
void fn_00739772()
{
	__asm
	{
		mov ecx, eax
		push eax
		fstcw word ptr [esp]
		cmp word ptr [esp], 27Fh
		je masked
		call fn_0073e085
	masked:
		and ecx, 7FF00000h
		lea edx, [esp + 8]
		cmp ecx, 7FF00000h
		_emit 0Fh
		_emit 84h
		_emit 9Dh
		_emit 00h
		_emit 00h
		_emit 00h
		call _fload_withFB
		_emit 0Fh
		_emit 84h
		_emit 8Eh
		_emit 00h
		_emit 00h
		_emit 00h
		test eax, 7FF00000h
		_emit 0Fh
		_emit 84h
		_emit 0F6h
		_emit 00h
		_emit 00h
		_emit 00h
		mov cl, byte ptr [esp + 0Fh]
		and cl, 80h
		_emit 0Fh
		_emit 85h
		_emit 61h
		_emit 01h
		_emit 00h
		_emit 00h
	}
}

int fn_00740227(double x, double y, double* result);
extern double g_0088eb90;

// MATCH-ONLY: the emitted bytes are jumps to 0x007397ea and 0x00739809, before this address.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739812
void fn_00739812()
{
	__asm
	{
		test byte ptr [esp + 16h], 8
		jne one
		inc ecx
		jmp classify
	one:
		faddp st(1), st(0)
		mov eax, 1
		_emit 0EBh
		_emit 0C5h
	second:
		test byte ptr [esp + 0Eh], 8
		jne one
	seven:
		faddp st(1), st(0)
		mov eax, 7
		_emit 0EBh
		_emit 0B5h
		xor ecx, ecx
		jmp classify
		xor ecx, ecx
		and eax, 0FFFFFh
		or eax, dword ptr [esp + 10h]
		_emit 75h
		_emit 0C3h
		lea edx, [esp + 8]
		call _fload_withFB
	classify:
		mov eax, dword ptr [esp + 0Ch]
		mov edx, eax
		and eax, 7FF00000h
		and edx, 0FFFFFh
		cmp eax, 7FF00000h
		jne finite
		or edx, dword ptr [esp + 8]
		jne second
	finite:
		test ecx, ecx
		jne seven
		sub esp, 74h
		mov ecx, esp
		push ecx
		sub esp, 10h
		fstp qword ptr [esp]
		fstp qword ptr [esp + 8]
		fsave [ecx + 8]
		call fn_00740227
		add esp, 10h
		pop ecx
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739945
void fn_00739945()
{
	__asm
	{
		fld st(0)
		frndint
		fcomp st(1)
		mov cl, 0
		fstsw ax
		sahf
		jne fraction
		fmul qword ptr [g_0088eb90]
		inc cl
		fld st(0)
		frndint
		fcompp
		fstsw ax
		sahf
		jne done
		inc cl
	done:
		ret
	fraction:
		fstp st(0)
		ret
	}
}

extern long g_00c81d4c;
extern int g_00c81d48;
void fn_0073b130(int index);
void fn_0073b191(int index);
extern unsigned long g_00c7ffdc;
unsigned short fn_007399e7(unsigned short wc);

// HYPOTHESIS: the same locale lock as 0x0073825e, with wide-character input.
// FUNCTION: STARFLEETOP 0x0073996d
unsigned short fn_0073996d(unsigned short wc)
{
	if (wc == 0xffff)
		return 0xffff;
	if (!g_00c7ffdc)
	{
		if (wc >= 'A' && wc <= 'Z')
			wc += 'a' - 'A';
		return wc;
	}
	int locked = 0;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	wc = fn_007399e7(wc);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return wc;
}

int fn_007405f5(unsigned short wc, int mask);
int fn_007403bc(unsigned long locale, unsigned long flags, const unsigned short* src,
	int length, unsigned short* dest, int capacity, int page);

// HYPOTHESIS: unlocked lowercase conversion. A failed locale mapping leaves wc unchanged.
// FUNCTION: STARFLEETOP 0x007399e7
unsigned short fn_007399e7(unsigned short wc)
{
	if (wc == 0xffff)
		return wc;
	if (!g_00c7ffdc)
	{
		if (wc >= 'A' && wc <= 'Z')
			wc += 'a' - 'A';
		return wc;
	}
	if (wc < 256 && !fn_007405f5(wc, 1))
		return wc;
	unsigned short result[1];
	if (!fn_007403bc(g_00c7ffdc, 0x100, &wc, 1, result, 1, 0))
		result[0] = wc;
	return result[0];
}

extern char g_0088f570[];
extern "C" void _ctrandisp2();
extern "C" void _cintrindisp2();

extern "C" {
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739a60
double __cdecl atan2(double, double)
{
	__asm
	{
		mov edx, offset g_0088f570
		jmp _ctrandisp2
	}
}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739a6a
void fn_00739a6a()
{
	__asm
	{
		mov edx, offset g_0088f570
		jmp _cintrindisp2
	}
}

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
size_t fn_00739aa3(void* buffer, size_t size, size_t count, FILE* stream);

// FUNCTION: STARFLEETOP 0x00739a74
extern "C" size_t __cdecl fread(void* buffer, size_t size, size_t count, FILE* stream)
{
	fn_0073a9ef(stream);
	size_t n = fn_00739aa3(buffer, size, count, stream);
	fn_0073aa41(stream);
	return n;
}

int fn_0074096a(int fd, void* dest, unsigned int size);
int fn_0073c52d(FILE* stream);

// HYPOTHESIS: this is the unlocked helper called by fread. Read whole
// buffers directly and fall back to the byte refill for a short tail.
// FUNCTION: STARFLEETOP 0x00739aa3
size_t fn_00739aa3(void* buffer, size_t size, size_t count, FILE* stream)
{
	char* dest = (char*)buffer;
	size_t total = size * count;
	size_t remaining = total;
	if (!remaining)
		return 0;
	size_t block = (stream->_flag & 0x10c) ? stream->_bufsiz : 4096;
	while (remaining)
	{
		if ((stream->_flag & 0x10c) && stream->_cnt)
		{
			size_t n = remaining < (size_t)stream->_cnt ? remaining : stream->_cnt;
			memcpy(dest, stream->_ptr, n);
			remaining -= n;
			stream->_cnt -= n;
			stream->_ptr += n;
			dest += n;
		}
		else if (remaining >= block)
		{
			size_t n = block ? remaining - remaining % block : remaining;
			int read = fn_0074096a(stream->_file, dest, n);
			if (!read)
			{
				stream->_flag |= 0x10;
				return (total - remaining) / size;
			}
			if (read == -1)
			{
				stream->_flag |= 0x20;
				return (total - remaining) / size;
			}
			remaining -= read;
			dest += read;
		}
		else
		{
			int ch = fn_0073c52d(stream);
			if (ch == EOF)
				return (total - remaining) / size;
			*dest++ = (char)ch;
			--remaining;
			block = stream->_bufsiz;
		}
	}
	return count;
}

long fn_00739bad(FILE* stream);

// FUNCTION: STARFLEETOP 0x00739b8b
extern "C" long __cdecl ftell(FILE* stream)
{
	fn_0073a9ef(stream);
	long offset = fn_00739bad(stream);
	fn_0073aa41(stream);
	return offset;
}

#include <errno.h>

extern unsigned char* g_00c81a20[];
long fn_0073c7c1(int fd, long offset, int origin);

// HYPOTHESIS: 0x00739b8b reports a byte offset in the file. Count the
// removed carriage returns on text streams, including a partial last block.
// FUNCTION: STARFLEETOP 0x00739bad
long fn_00739bad(FILE* stream)
{
	int fd = stream->_file;
	if (stream->_cnt < 0)
		stream->_cnt = 0;
	long pos = fn_0073c7c1(fd, 0, SEEK_CUR);
	if (pos < 0)
		return -1;
	if (!(stream->_flag & 0x108))
		return pos - stream->_cnt;
	long offset = stream->_ptr - stream->_base;
	if (stream->_flag & 3)
	{
		if (g_00c81a20[fd >> 5][(fd & 31) * 36 + 4] & 0x80)
			for (char* p = stream->_base; p < stream->_ptr; ++p)
				if (*p == '\n')
					++offset;
	}
	else if (!(stream->_flag & 0x80))
	{
		errno = EINVAL;
		return -1;
	}
	if (!pos)
		return offset;
	if (stream->_flag & 1)
	{
		if (!stream->_cnt)
			offset = 0;
		else
		{
			unsigned int buffered = stream->_ptr - stream->_base + stream->_cnt;
			if (g_00c81a20[fd >> 5][(fd & 31) * 36 + 4] & 0x80)
			{
				if (fn_0073c7c1(fd, 0, SEEK_END) == pos)
				{
					char* end = stream->_base + buffered;
					for (char* p = stream->_base; p < end; ++p)
						if (*p == '\n')
							++buffered;
					if (stream->_flag & 0x2000)
						++buffered;
				}
				else
				{
					fn_0073c7c1(fd, pos, SEEK_SET);
					if (buffered <= 512 && (stream->_flag & 8) && !(stream->_flag & 0x400))
						buffered = 512;
					else
						buffered = stream->_bufsiz;
					if (g_00c81a20[fd >> 5][(fd & 31) * 36 + 4] & 4)
						++buffered;
				}
			}
			pos -= buffered;
		}
	}
	return pos + offset;
}

extern long g_0088f5e4;
extern int g_0088f5e8;
extern long g_0088f5ec;
void fn_00740d64();
struct tm* fn_0073ad48(const time_t* value);
int fn_00741019(struct tm* value);

// HYPOTHESIS: work in seconds except near the ends of the time_t range.
// The boundary case adjusts fields after conversion to avoid overflow.
// FUNCTION: STARFLEETOP 0x00739dba
extern "C" struct tm* __cdecl localtime(const time_t* clock)
{
	if (*clock < 0)
		return 0;
	fn_00740d64();
	time_t adjusted;
	struct tm* value;
	if (*clock > 3 * 86400 && *clock < 0x7fffffff - 3 * 86400)
	{
		adjusted = *clock - g_0088f5e4;
		value = fn_0073ad48(&adjusted);
		if (g_0088f5e8 && fn_00741019(value))
		{
			adjusted -= g_0088f5ec;
			value = fn_0073ad48(&adjusted);
			value->tm_isdst = 1;
		}
		return value;
	}
	value = fn_0073ad48(clock);
	if (fn_00741019(value))
		adjusted = value->tm_sec - g_0088f5ec;
	else
		adjusted = value->tm_sec;
	adjusted -= g_0088f5e4;
	value->tm_sec = adjusted % 60;
	if (value->tm_sec < 0)
	{
		value->tm_sec += 60;
		adjusted -= 60;
	}
	adjusted = adjusted / 60 + value->tm_min;
	value->tm_min = adjusted % 60;
	if (value->tm_min < 0)
	{
		value->tm_min += 60;
		adjusted -= 60;
	}
	adjusted = adjusted / 60 + value->tm_hour;
	value->tm_hour = adjusted % 24;
	if (value->tm_hour < 0)
	{
		value->tm_hour += 24;
		adjusted -= 24;
	}
	adjusted /= 24;
	if (adjusted > 0)
	{
		value->tm_wday = (value->tm_wday + adjusted) % 7;
		value->tm_mday += adjusted;
		value->tm_yday += adjusted;
	}
	else if (adjusted < 0)
	{
		value->tm_wday = (value->tm_wday + adjusted + 7) % 7;
		value->tm_mday += adjusted;
		if (value->tm_mday <= 0)
		{
			value->tm_mday += 31;
			--value->tm_year;
			value->tm_yday = 364;
			value->tm_mon = 11;
		}
		else
			value->tm_yday += adjusted;
	}
	return value;
}

extern char g_0088f54a[];
extern "C" void _ctrandisp1();
extern "C" void _cintrindisp1();

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739f20
double fn_00739f20(double)
{
	__asm
	{
		mov edx, offset g_0088f54a
		jmp _ctrandisp1
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00739f2a
void fn_00739f2a()
{
	__asm
	{
		mov edx, offset g_0088f54a
		jmp _cintrindisp1
	}
}

char* fn_00741326(const struct tm*);

// FUNCTION: STARFLEETOP 0x00739f34
extern "C" char* __cdecl ctime(const time_t* clock)
{
	struct tm* local = localtime(clock);
	return local ? fn_00741326(local) : 0;
}

#include <sys/timeb.h>

extern unsigned long g_00c7fec8;
extern int g_0088eba0;

// HYPOTHESIS: the daylight check is cached by minute. Convert 100 ns
// intervals since 1601 to seconds since 1970 and a millisecond remainder.
// FUNCTION: STARFLEETOP 0x00739f4d
extern "C" void __cdecl _ftime(struct _timeb* out)
{
	FILETIME now;
	TIME_ZONE_INFORMATION zone;
	fn_00740d64();
	out->timezone = (short)(g_0088f5e4 / 60);
	GetSystemTimeAsFileTime(&now);
	unsigned __int64& ticks = *(unsigned __int64*)&now;
	unsigned long minute = (unsigned long)(ticks / 600000000);
	if (minute != g_00c7fec8)
	{
		DWORD state = GetTimeZoneInformation(&zone);
		if (state != TIME_ZONE_ID_INVALID)
		{
			if (state == TIME_ZONE_ID_DAYLIGHT && zone.DaylightDate.wMonth && zone.DaylightBias)
				g_0088eba0 = 1;
			else
				g_0088eba0 = 0;
		}
		else
			g_0088eba0 = -1;
		g_00c7fec8 = minute;
	}
	out->dstflag = (short)g_0088eba0;
	out->millitm = (unsigned short)((ticks / 10000) % 1000);
	out->time = (long)((ticks - 116444736000000000ui64) / 10000000);
}
