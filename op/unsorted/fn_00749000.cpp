int fn_0073f4eb(double value);

int fn_00749b4b(double value);

#include <string.h>
#include <stddef.h>
extern int g_00c81d50;
extern char **g_00c7ff98;
extern wchar_t **g_00c7ffa0;
int fn_0074b5cf();
int fn_0074b590(const char *left, const char *right, unsigned int count);

int fn_00749e30(int ch, int type, int mask);

extern unsigned char g_00c81c41[];
extern unsigned short g_0088ebda[];

#include <windows.h>
extern HANDLE g_00c81a18;
extern void *g_00c81a10;
extern void *g_00c81a04;
extern unsigned int g_00c81a00;
extern unsigned int g_00c81a08;
extern void *g_00c81a0c;
extern unsigned int g_00c81a14;

extern unsigned int g_00890130[];

unsigned int *fn_00749ea9();

extern int (WINAPI *g_00c802ac)(HWND, LPCSTR, LPCSTR, UINT);
extern HWND (WINAPI *g_00c802b0)();
extern HWND (WINAPI *g_00c802b4)(HWND);

int fn_00749fed(const char *text, const char *caption, unsigned int style);

// FUNCTION: STARFLEETOP 0x00749b4b
int fn_00749b4b(double value)
{
	unsigned int *bits = (unsigned int *)&value;
	unsigned short high = ((unsigned short *)&value)[3];

	if ((high & 0x7ff0) == 0x7ff0) {
		switch (fn_0073f4eb(value)) {
		case 1: return 0x200;
		case 2: return 4;
		case 3: return 2;
		default: return 1;
		}
	}
	int negative = high & 0x8000;
	if (!(high & 0x7ff0) && ((bits[1] & 0xfffff) || bits[0]))
		return negative ? 0x10 : 0x80;
	if (value == 0.0)
		return negative ? 0x20 : 0x40;
	return negative ? 8 : 0x100;
}

// FUNCTION: STARFLEETOP 0x00749da2
char *fn_00749da2(const char *name)
{
	char **env = g_00c7ff98;
	if (!g_00c81d50)
		return 0;
	if (!env) {
		if (!g_00c7ffa0 || fn_0074b5cf())
			return 0;
		env = g_00c7ff98;
	}
	if (!env || !name)
		return 0;
	unsigned int length = strlen(name);
	for (; *env; env++) {
		if (strlen(*env) > length && (*env)[length] == '=' &&
				!fn_0074b590(*env, name, length))
			return *env + length + 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00749e1f
int fn_00749e1f(int ch)
{
	return fn_00749e30(ch, 0, 4);
}

// FUNCTION: STARFLEETOP 0x00749e30
int fn_00749e30(int ch, int type, int mask)
{
	unsigned char c = (unsigned char)ch;
	return (g_00c81c41[c] & mask) || (type ? g_0088ebda[c] & type : 0);
}

// FUNCTION: STARFLEETOP 0x00749e61
int fn_00749e61(unsigned int threshold)
{
	g_00c81a10 = HeapAlloc(g_00c81a18, 0, 0x140);
	if (!g_00c81a10)
		return 0;
	g_00c81a14 = threshold;
	g_00c81a08 = 0;
	g_00c81a0c = 0;
	g_00c81a04 = g_00c81a10;
	g_00c81a00 = 16;
	return 1;
}

// FUNCTION: STARFLEETOP 0x00749ea9
unsigned int *fn_00749ea9()
{
	unsigned int *region;
	if (g_00890130[4] == (unsigned int)-1)
		region = g_00890130;
	else {
		region = (unsigned int *)HeapAlloc(g_00c81a18, 0, 0x2020);
		if (!region)
			return 0;
	}
	unsigned char *pages = (unsigned char *)VirtualAlloc(0, 0x400000, MEM_RESERVE, PAGE_READWRITE);
	if (pages) {
		if (VirtualAlloc(pages, 0x10000, MEM_COMMIT, PAGE_READWRITE)) {
			if (region == g_00890130) {
				if (!g_00890130[0])
					g_00890130[0] = (unsigned int)g_00890130;
				if (!g_00890130[1])
					g_00890130[1] = (unsigned int)g_00890130;
			} else {
				region[0] = (unsigned int)g_00890130;
				region[1] = g_00890130[1];
				g_00890130[1] = (unsigned int)region;
				*(unsigned int *)region[1] = (unsigned int)region;
			}
			unsigned int end = (unsigned int)(pages + 0x400000);
			unsigned int next = (unsigned int)(region + 38);
			region[5] = end;
			region[4] = (unsigned int)pages;
			unsigned int *entry = region + 6;
			region[3] = next;
			region[2] = (unsigned int)entry;
			for (int i = 0; i < 1024; i++, entry += 2) {
				if (i < 16) entry[0] = 240; else entry[0] = -1;
				entry[1] = 241;
			}
			memset(pages, 0, 0x10000);
			for (; pages < (unsigned char *)region[4] + 0x10000; pages += 4096) {
				pages[0xf8] = 0xff;
				*(unsigned char **)pages = pages + 8;
				*(int *)(pages + 4) = 240;
			}
			return region;
		}
		VirtualFree(pages, 0, MEM_RELEASE);
	}
	if (region != g_00890130)
		HeapFree(g_00c81a18, 0, region);
	return 0;
}

// FUNCTION: STARFLEETOP 0x00749fed
int fn_00749fed(const char *text, const char *caption, unsigned int style)
{
	HWND owner = 0;
	if (!g_00c802ac) {
		HMODULE user = LoadLibraryA("user32.dll");
		if (user && (g_00c802ac = (int (WINAPI *)(HWND, LPCSTR, LPCSTR, UINT))GetProcAddress(user, "MessageBoxA"))) {
			g_00c802b0 = (HWND (WINAPI *)())GetProcAddress(user, "GetActiveWindow");
			g_00c802b4 = (HWND (WINAPI *)(HWND))GetProcAddress(user, "GetLastActivePopup");
		} else return 0;
	}
	if (g_00c802b0 && (owner = g_00c802b0()) && g_00c802b4)
		owner = g_00c802b4(owner);
	return g_00c802ac(owner, text, caption, style);
}
