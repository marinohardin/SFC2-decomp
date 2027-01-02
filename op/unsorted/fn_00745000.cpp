// Unit:      unsorted/fn_00745000.cpp
// Functions: 0x00745040 to 0x00745f7c, 42 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <stdlib.h>
#include <string.h>

void fn_007364d0(char *dest, const char *src);

extern int g_00c81d54, g_00c81d50, g_00c7ff8c, g_00c80218;
extern char *g_00c7fecc, *g_00c82d84, **g_00c7ff98, **g_00c7ff90;
extern unsigned char *g_00c7ffa8, g_00c80114[260], g_00c81c41[];
void fn_0073fa84();
extern "C" void __cdecl _amsg_exit(int);
void fn_00745938(unsigned char *, char **, char *, int *, int *);
void fn_00745c1e(unsigned int *);

extern int g_00c7fed4, g_0088ebc4;
struct fn_00745e29_entry {
	int code;
	const char *message;
};
extern fn_00745e29_entry g_0088f728[];
int fn_00749fed(const char *, const char *, unsigned int);

struct fn_00745754_entry {
	int key;
	unsigned field4, field8;
};
typedef void (__cdecl *fn_00745616_handler)(int);
typedef void (__cdecl *fn_00745616_fp)(int, int);
extern int g_0088f710, g_0088f714;
int *fn_0073c023();
fn_00745754_entry *fn_00745754(int key, fn_00745754_entry *table);

extern void (__cdecl *g_00c8021c)();
void fn_00745e29(int);
int fn_00749e1f(int);
extern int g_0088f71c;
extern HANDLE g_00c81a18;
extern int g_00c81a1c;
int fn_00745c4b();
int fn_00749e61(unsigned);
unsigned int *fn_00749ea9();

#include "unsorted/fn_00744a09_pool.h"

// FUNCTION: STARFLEETOP 0x00745040
DName &DName::operator+=(const DName &other)
{
	if (other.fn_00744d09())
		fn_007450a4(other.status);
	else if (fn_00744d09())
		*this = other;
	else if (node = node->fn_0074539c())
		node->fn_007453f1(other.node);
	else
		status = 3;
	return *this;
}

// FUNCTION: STARFLEETOP 0x007450a4
DName &DName::fn_007450a4(int code)
{
	if (!fn_00744d09() && code != 1 && code != 3) {
		void *storage = g_00c800e0.fn_00744a09(sizeof(fn_00745576_status), 0);
		fn_0074538f_node *tail = storage ? ::new (storage) fn_00745576_status(code) : 0;
		if (tail) {
			if (node = node->fn_0074539c())
				node->fn_007453f1(tail);
		} else
			node = 0;
		if (!node)
			status = 3;
	} else
		fn_007451ed(code);
	return *this;
}

// FUNCTION: STARFLEETOP 0x0074511d
DName &DName::fn_0074511d(const DName &other)
{
	if (status != 3 && !other.fn_00744cf5()) {
		// MATCH-ONLY: 0x0074511d sign-extends the status to an int before it stores
		// the low four bits; the reference makes that int.
		const int &s = other.status;
		status = s;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x00745159
DName &DName::fn_00745159(char ch)
{
	flag4 = flag5 = flag6 = 0;
	fn_00745266(&ch, 1);
	return *this;
}

// FUNCTION: STARFLEETOP 0x00745172
DName &DName::fn_00745172(const char *text)
{
	flag4 = flag5 = flag6 = 0;
	fn_00745266(text, fn_007455e3(text));
	return *this;
}

// FUNCTION: STARFLEETOP 0x00745195
DName &DName::operator=(const DName &other)
{
	if (!status || status == 2) {
		status = other.status;
		flag4 = other.flag4;
		flag5 = other.flag5;
		flag6 = other.flag6;
		node = other.node;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x007451ed
DName &DName::fn_007451ed(int code)
{
	if (code == 1 || code == 3) {
		node = 0;
		if (status != 3)
			status = code;
	} else if (!status || status == 2) {
		flag4 = flag5 = flag6 = 0;
		void *storage = g_00c800e0.fn_00744a09(sizeof(fn_00745576_status), 0);
		node = storage ? ::new (storage) fn_00745576_status(code) : 0;
		if (!node)
			status = 3;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x00745266
void DName::fn_00745266(const char *text, int length)
{
	if (status == 1 || status == 3)
		return;
	if (node != 0)
		fn_007451ed(3);
	else if (text && length) {
		fn_0074538f_node *result;
		switch (length) {
		case 0:
			status = 3;
			return;
		case 1: {
			void *storage = g_00c800e0.fn_00744a09(sizeof(fn_0074541a_char), 0);
			result = storage ? ::new (storage) fn_0074541a_char(*text) : 0;
		}
			break;
		default:
			result = new (0) fn_00745454_text(text, length);
			break;
		}
		if (!(node = result))
			status = 3;
	} else
		status = 1;
}

// FUNCTION: STARFLEETOP 0x00745301
Replicator::Replicator() : error(3), invalid(1)
{
	index = -1;
}

// FUNCTION: STARFLEETOP 0x0074538f
fn_0074538f_node::fn_0074538f_node() throw() : next(0)
{
}

// FUNCTION: STARFLEETOP 0x0074539c
fn_0074538f_node *fn_0074538f_node::fn_0074539c()
{
	void *storage = g_00c800e0.fn_00744a09(sizeof(fn_00745500_ref), 0);
	if (storage) {
		void *inner = g_00c800e0.fn_00744a09(sizeof(DName), 0);
		DName *name = inner ? ::new (inner) DName(this) : 0;
		return ::new (storage) fn_00745500_ref(name);
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x007453e2
DName::DName(fn_0074538f_node *head) throw()
{
	status = flag4 = flag5 = flag6 = 0;
	node = head;
}

// FUNCTION: STARFLEETOP 0x007453f1
fn_0074538f_node *fn_0074538f_node::fn_007453f1(fn_0074538f_node *tail)
{
	if (tail) {
		fn_0074538f_node *p = next;
		if (p) {
			while (p->next)
				p = p->next;
			p->next = tail;
		} else
			next = tail;
	}
	return this;
}

// FUNCTION: STARFLEETOP 0x0074541a
fn_0074541a_char::fn_0074541a_char(char c) throw() : ch(c)
{
}

// FUNCTION: STARFLEETOP 0x00745454
fn_00745454_text::fn_00745454_text(const char *src, int count)
{
	if (!count && src)
		count = fn_007455e3(src);
	if (count && src) {
		text = (char *)g_00c800e0.fn_00744a09(count, 0);
		size = count;
		if (text)
			fn_007455f3(text, src, count);
	} else {
		text = 0;
		size = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00745500
fn_00745500_ref::fn_00745500_ref(DName *other) throw()
{
	value = other && (other->status == 1 || other->status == 3) ? 0 : other;
}

// FUNCTION: STARFLEETOP 0x00745576
fn_00745576_status::fn_00745576_status(int status) throw()
{
	code = status;
	size = status == 2 ? 4 : 0;
}

// FUNCTION: STARFLEETOP 0x007455e3
int fn_007455e3(const char *text)
{
	int length = 0;
	while (*text) {
		++length;
		++text;
	}
	return length;
}

// FUNCTION: STARFLEETOP 0x007455f3
char *fn_007455f3(char *dest, const char *src, unsigned int count)
{
	char *out = dest;
	while (count && (*out = *src)) {
		++out;
		++src;
		--count;
	}
	return dest;
}

// FUNCTION: STARFLEETOP 0x00745616
int fn_00745616(unsigned long code, EXCEPTION_POINTERS *exception)
{
	int *thread = fn_0073c023();
	fn_00745754_entry *entry = fn_00745754(code, (fn_00745754_entry *)thread[20]);
	fn_00745616_handler handler;
	if (!entry || !(handler = (fn_00745616_handler)entry->field8))
		return UnhandledExceptionFilter(exception);
	if (handler == (fn_00745616_handler)5) {
		entry->field8 = 0;
		return 1;
	}
	if (handler == (fn_00745616_handler)1)
		return -1;
	int saved = thread[21];
	thread[21] = (int)exception;
	if (entry->field4 == 8) {
		for (int i = g_0088f710; i < g_0088f710 + g_0088f714; ++i)
			((fn_00745754_entry *)thread[20])[i].field8 = 0;
		int oldCode = thread[22];
		if (entry->key == EXCEPTION_FLT_DIVIDE_BY_ZERO)
			thread[22] = 0x83;
		else if (entry->key == EXCEPTION_FLT_INVALID_OPERATION)
			thread[22] = 0x81;
		else if (entry->key == EXCEPTION_FLT_OVERFLOW)
			thread[22] = 0x84;
		else if (entry->key == EXCEPTION_FLT_UNDERFLOW)
			thread[22] = 0x85;
		else if (entry->key == EXCEPTION_FLT_DENORMAL_OPERAND)
			thread[22] = 0x82;
		else if (entry->key == EXCEPTION_FLT_INEXACT_RESULT)
			thread[22] = 0x86;
		else if (entry->key == EXCEPTION_FLT_STACK_CHECK)
			thread[22] = 0x8a;
		((fn_00745616_fp)handler)(8, thread[22]);
		thread[22] = oldCode;
	} else {
		entry->field8 = 0;
		handler(entry->field4);
	}
	thread[21] = saved;
	return -1;
}

// FUNCTION: STARFLEETOP 0x00745754
fn_00745754_entry *fn_00745754(int key, fn_00745754_entry *table)
{
	fn_00745754_entry *entry = table;
	while (entry->key != key) {
		if (++entry >= table + g_0088f71c)
			break;
	}
	if (entry >= table + g_0088f71c || entry->key != key)
		return 0;
	return entry;
}

// FUNCTION: STARFLEETOP 0x0074578e
char *fn_0074578e()
{
	if (!g_00c81d54)
		fn_0073fa84();
	unsigned char *p = (unsigned char *)g_00c82d84;
	if (*p == '"') {
		while (*++p != '"' && *p)
			if (fn_00749e1f(*p))
				++p;
		if (*p == '"')
			++p;
	} else {
		while (*p > ' ')
			++p;
	}
	while (*p && *p <= ' ')
		++p;
	return (char *)p;
}

// FUNCTION: STARFLEETOP 0x007457e6
void fn_007457e6()
{
	if (!g_00c81d54)
		fn_0073fa84();
	int count = 0;
	char *p;
	for (p = g_00c7fecc; *p; p += strlen(p) + 1) {
		if (*p != '=')
			++count;
	}
	char **out;
	if (!(g_00c7ff98 = out = (char **)malloc((count + 1) * sizeof(char *))))
		_amsg_exit(9);
	for (p = g_00c7fecc; *p;) {
		unsigned size = strlen(p) + 1;
		if (*p != '=') {
			*out = (char *)malloc(size);
			if (!*out)
				_amsg_exit(9);
			strcpy(*out, p);
			++out;
		}
		p += size;
	}
	::operator delete(g_00c7fecc);
	g_00c7fecc = 0;
	*out = 0;
	g_00c81d50 = 1;
}

// FUNCTION: STARFLEETOP 0x0074589f
void fn_0074589f()
{
	int argc, size;
	if (!g_00c81d54)
		fn_0073fa84();
	GetModuleFileNameA(0, (char *)g_00c80114, MAX_PATH);
	g_00c7ffa8 = g_00c80114;
	unsigned char *cmd = !*g_00c82d84 ? g_00c80114 : (unsigned char *)g_00c82d84;
	fn_00745938(cmd, 0, 0, &argc, &size);
	char **argv = (char **)malloc(argc * sizeof(char *) + size);
	if (!argv)
		_amsg_exit(8);
	fn_00745938(cmd, argv, (char *)(argv + argc), &argc, &size);
	g_00c7ff8c = argc - 1;
	g_00c7ff90 = argv;
}

// FUNCTION: STARFLEETOP 0x00745938
void fn_00745938(unsigned char *cmd, char **argv, char *out, int *argc, int *size)
{
	*size = 0;
	*argc = 1;
	unsigned char *p = cmd;
	if (argv)
		*argv++ = out;
	if (*p == '"') {
		while (*++p != '"' && *p) {
			if (g_00c81c41[*p] & 4) {
				++*size;
				if (out)
					*out++ = *p++;
			}
			++*size;
			if (out)
				*out++ = *p;
		}
		++*size;
		if (out)
			*out++ = 0;
		if (*p == '"')
			++p;
	} else {
		unsigned char c;
		do {
			++*size;
			if (out)
				*out++ = *p;
			c = *p++;
			if (g_00c81c41[c] & 4) {
				++*size;
				if (out)
					*out++ = *p;
				++p;
			}
		} while (c != ' ' && c && c != '\t');
		if (!c)
			--p;
		else if (out)
			out[-1] = 0;
	}
	int quoted = 0;
	for (;;) {
		if (!*p)
			break;
		while (*p == ' ' || *p == '\t')
			++p;
		if (!*p)
			break;
		if (argv)
			*argv++ = out;
		++*argc;
		for (;;) {
			int copy = 1;
			unsigned slashes = 0;
			while (*p == '\\') {
				++p;
				++slashes;
			}
			if (*p == '"') {
				if (!(slashes & 1)) {
					if (quoted) {
						if (p[1] == '"')
							++p;
						else
							copy = 0;
					} else
						copy = 0;
					quoted = !quoted;
				}
				slashes >>= 1;
			}
			while (slashes--) {
				if (out)
					*out++ = '\\';
				++*size;
			}
			if (!*p || (!quoted && (*p == ' ' || *p == '\t')))
				break;
			if (copy) {
				if (out) {
					if (g_00c81c41[*p] & 4) {
						*out++ = *p++;
						++*size;
					}
					*out++ = *p;
				} else if (g_00c81c41[*p] & 4) {
					++p;
					++*size;
				}
				++*size;
			}
			++p;
		}
		if (out)
			*out++ = 0;
		++*size;
	}
	if (argv)
		*argv = 0;
	++*argc;
}

// FUNCTION: STARFLEETOP 0x00745aec
char *fn_00745aec()
{
	wchar_t *wide = 0;
	char *narrow = 0;
	if (!g_00c80218) {
		wide = GetEnvironmentStringsW();
		if (wide)
			{ g_00c80218 = 1; goto useWide; }
		else {
			narrow = GetEnvironmentStringsA();
			if (!narrow)
				return 0;
			g_00c80218 = 2;
			goto useNarrow;
		}
	}
	if (g_00c80218 == 1) {
useWide:
		if (!wide && !(wide = GetEnvironmentStringsW()))
			return 0;
		wchar_t *end = wide;
		while (*end) {
			while (*++end)
				;
			++end;
		}
		int count = end - wide + 1;
		int bytes = WideCharToMultiByte(0, 0, wide, count, 0, 0, 0, 0);
		char *result;
		if (!bytes || !(result = (char *)malloc(bytes))) {
			FreeEnvironmentStringsW(wide);
			return 0;
		}
		if (!WideCharToMultiByte(0, 0, wide, count, result, bytes, 0, 0)) {
			::operator delete(result);
			result = 0;
		}
		FreeEnvironmentStringsW(wide);
		return result;
	}
	if (g_00c80218 == 2) {
useNarrow:
		if (!narrow && !(narrow = GetEnvironmentStringsA()))
			return 0;
		char *end = narrow;
		while (*end) {
			while (*++end)
				;
			++end;
		}
		int bytes = end - narrow + 1;
		char *result = (char *)malloc(bytes);
		if (!result) {
			FreeEnvironmentStringsA(narrow);
			return 0;
		}
		memcpy(result, narrow, bytes);
		FreeEnvironmentStringsA(narrow);
		return result;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00745c1e
void fn_00745c1e(unsigned int *version)
{
	*version = 0;
	IMAGE_DOS_HEADER *image = (IMAGE_DOS_HEADER *)GetModuleHandleA(0);
	if (image->e_magic == IMAGE_DOS_SIGNATURE && image->e_lfanew) {
		IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)((char *)image + image->e_lfanew);
		((unsigned char *)version)[0] = nt->OptionalHeader.MajorLinkerVersion;
		((unsigned char *)version)[1] = nt->OptionalHeader.MinorLinkerVersion;
	}
}

// FUNCTION: STARFLEETOP 0x00745c4b
int fn_00745c4b()
{
	unsigned int version;
	OSVERSIONINFOA info;
	char path[MAX_PATH];
	char value[0x1090];
	info.dwOSVersionInfoSize = sizeof(info);
	if (GetVersionExA(&info) && info.dwPlatformId == VER_PLATFORM_WIN32_NT && info.dwMajorVersion >= 5)
		return 1;
	if (GetEnvironmentVariableA("__MSVCRT_HEAP_SELECT", value, sizeof(value))) {
		char *p;
		for (p = value; *p; ++p)
			if (*p >= 'a' && *p <= 'z')
				*p -= 'a' - 'A';
		if (strncmp("__GLOBAL_HEAP_SELECTED", value, 22) == 0)
			p = value;
		else {
			GetModuleFileNameA(0, path, sizeof(path));
			for (p = path; *p; ++p)
				if (*p >= 'a' && *p <= 'z')
					*p -= 'a' - 'A';
			p = strstr(value, path);
		}
		if (p && (p = strchr(p, ',')) != 0) {
			++p;
			char *q = p;
			while (*q) {
				if (*q == ';')
					*q = 0;
				else
					++q;
			}
			int selected = strtol(p, 0, 10);
			if (selected == 2 || selected == 3 || selected == 1)
				return selected;
		}
	}
	fn_00745c1e(&version);
	return (unsigned char)version < 6 ? 2 : 3;
}

// FUNCTION: STARFLEETOP 0x00745d93
int fn_00745d93(int serialized)
{
	g_00c81a18 = HeapCreate(!serialized, 4096, 0);
	if (!g_00c81a18)
		return 0;
	g_00c81a1c = fn_00745c4b();
	if (g_00c81a1c == 3) {
		if (fn_00749e61(1016))
			return 1;
	} else if (g_00c81a1c == 2) {
		if (fn_00749ea9())
			return 1;
	} else {
		return 1;
	}

	HeapDestroy(g_00c81a18);
	return 0;
}

// FUNCTION: STARFLEETOP 0x00745df0
void fn_00745df0()
{
	if (g_00c7fed4 == 1 || (!g_00c7fed4 && g_0088ebc4 == 1)) {
		fn_00745e29(252);
		if (g_00c8021c)
			g_00c8021c();
		fn_00745e29(255);
	}
}

// FUNCTION: STARFLEETOP 0x00745e29
void fn_00745e29(int code)
{
	unsigned i;
	for (i = 0; i < 18; ++i)
		if (code == g_0088f728[i].code)
			break;
	if (code != g_0088f728[i].code)
		return;
	if (g_00c7fed4 == 1 || (!g_00c7fed4 && g_0088ebc4 == 1)) {
		DWORD written;
		WriteFile(GetStdHandle(STD_ERROR_HANDLE), g_0088f728[i].message,
			strlen(g_0088f728[i].message), &written, 0);
	} else if (code != 252) {
		char message[160], path[MAX_PATH];
		if (!GetModuleFileNameA(0, path, sizeof(path)))
			strcpy(path, "<program name unknown>");
		char *name = path;
		if (strlen(path) + 1 > 60) {
			name = path + strlen(path) - 59;
			strncpy(name, "...", 3);
		}
		strcpy(message, "Runtime Error!\n\nProgram: ");
		fn_007364d0(message, name);
		fn_007364d0(message, "\n\n");
		fn_007364d0(message, g_0088f728[i].message);
		fn_00749fed(message, "Microsoft Visual C++ Runtime Library", 0x12010);
	}
}
