extern unsigned short g_00c80270;
void fn_0074800c(char *grouping);
int fn_0074b458(int stringValue, unsigned long locale, unsigned long type, void *out);

#include <new>
extern char g_00c7feac[];

const char *fn_007484d0(const char *text, const char *reject);

#include <stdlib.h>
#include <windows.h>
extern int (WINAPI *g_00c802a0)(LCID, LCTYPE, LPSTR, int);
extern LCID g_00c8029c;
extern LCID g_00c80280;
extern unsigned int g_00c80298;
extern char *g_00c80290, *g_00c80294;
extern char g_0088fdc0[], g_0088fd08[];
int fn_00748c3b();
int WINAPI fn_00748c71(LCID locale, LCTYPE type, LPSTR buffer, int length);
int fn_00748687(char *table, int hi, char **key);
void fn_007486df();
void fn_0074896a();
void fn_00748a7d();
void fn_00748b3a();
int fn_00748b54(const char *codePage);

#include <string.h>

extern int g_00c8028c;
extern int g_00c80288;
extern char *g_00c80290;
int fn_00748d90(const char *text);
BOOL CALLBACK fn_00748766(LPSTR locale);
extern int g_00c80284;
extern char *g_00c80294;

extern int g_00c80284, g_00c8028c, g_00c80288;
unsigned long fn_00748d57(const char *text);
int fn_00748bba(unsigned short value);
int fn_00748bd9(LCID locale, int checkName);

BOOL CALLBACK fn_007489c0(LPSTR locale);

BOOL CALLBACK fn_00748ab4(LPSTR locale);

long fn_0073641f(const char *text);

extern unsigned short g_0088fcf4[10];

// HYPOTHESIS: 27 records at 44-byte intervals. Array lengths inferred from field spacing.
struct LocaleEntry {
 LCID id;
 char language[8];
 const char *languageName;
 char abbreviated[4];
 const char *countryName;
 char countryCode[4], field11[8], field1004[8];
};
extern const LocaleEntry g_0088f850[];

extern int g_00c7ffdc, g_00c7ffec, g_0088eddc;
extern unsigned short g_00c80268, g_0088ebda[], *g_0088ebd0, *g_0088ebd4, *g_00c80254, *g_00c80258;
int fn_00745f7c(DWORD type, const char *src, int length, unsigned short *out, int codePage, LCID locale, int strict);
int fn_00749bdd(int, unsigned short *, int, unsigned short *, int, int);

// FUNCTION: STARFLEETOP 0x0074800c
void fn_0074800c(char *grouping)
{
	while (*grouping) {
		if (*grouping >= '0' && *grouping <= '9')
			*grouping -= '0';
		else if (*grouping == ';') {
			char *p = grouping;
			do {
				*p = p[1];
			} while (*++p);
			continue;
		}
		grouping++;
	}
}

// FUNCTION: STARFLEETOP 0x0074810e
int fn_0074810e(char *data)
{
	unsigned long locale = g_00c80270;
	if (!data)
		return -1;
	int result = fn_0074b458(1, locale, 0x15, data + 0xc);
	result |= fn_0074b458(1, locale, 0x14, data + 0x10);
	result |= fn_0074b458(1, locale, 0x16, data + 0x14);
	result |= fn_0074b458(1, locale, 0x17, data + 0x18);
	result |= fn_0074b458(1, locale, 0x18, data + 0x1c);
	fn_0074800c(*(char **)(data + 0x1c));
	result |= fn_0074b458(1, locale, 0x50, data + 0x20);
	result |= fn_0074b458(1, locale, 0x51, data + 0x24);
	result |= fn_0074b458(0, locale, 0x1a, data + 0x28);
	result |= fn_0074b458(0, locale, 0x19, data + 0x29);
	result |= fn_0074b458(0, locale, 0x54, data + 0x2a);
	result |= fn_0074b458(0, locale, 0x55, data + 0x2b);
	result |= fn_0074b458(0, locale, 0x56, data + 0x2c);
	result |= fn_0074b458(0, locale, 0x57, data + 0x2d);
	result |= fn_0074b458(0, locale, 0x52, data + 0x2e);
	result |= fn_0074b458(0, locale, 0x53, data + 0x2f);
	return result;
}

// FUNCTION: STARFLEETOP 0x00748230
void fn_00748230(char **data)
{
	if (data && data[3] != g_00c7feac) {
		::operator delete(data[3]);
		::operator delete(data[4]);
		::operator delete(data[5]);
		::operator delete(data[6]);
		::operator delete(data[7]);
		::operator delete(data[8]);
		::operator delete(data[9]);
	}
}

// FUNCTION: STARFLEETOP 0x0074850a
int fn_0074850a(char *input, unsigned short *ids, char *output)
{
	if (!g_00c802a0) {
		if (fn_00748c3b())
			g_00c802a0 = GetLocaleInfoA;
		else
			g_00c802a0 = fn_00748c71;
	}
	if (input) {
		g_00c80290 = input;
		if (*input)
			fn_00748687(g_0088fdc0, 64, &g_00c80290);
		g_00c80294 = input + 64;
		if (g_00c80294 && *g_00c80294)
			fn_00748687(g_0088fd08, 22, &g_00c80294);
		g_00c80298 = 0;
		if (g_00c80290 && *g_00c80290) {
			if (g_00c80294 && *g_00c80294)
				fn_007486df();
			else
				fn_0074896a();
		} else if (g_00c80294 && *g_00c80294) {
			fn_00748a7d();
		} else {
			fn_00748b3a();
		}
	} else {
		fn_00748b3a();
	}
	if (!g_00c80298)
		return 0;
	int codePage = fn_00748b54(input + 128);
	if (!codePage || !IsValidCodePage((unsigned short)codePage) ||
			!IsValidLocale(g_00c80280, LCID_INSTALLED))
		return 0;
	if (ids) {
		ids[0] = (unsigned short)g_00c80280;
		ids[1] = (unsigned short)g_00c8029c;
		ids[2] = (unsigned short)codePage;
	}
	if (output) {
		if (!g_00c802a0(g_00c80280, 0x1001, output, 64))
			return 0;
		if (!g_00c802a0(g_00c8029c, 0x1002, output + 64, 64))
			return 0;
		_itoa(codePage, output + 128, 10);
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00748687
int fn_00748687(char *table, int hi, char **key)
{
	int lo = 0;
	int result = 1;
	while (lo <= hi && result) {
		int mid = (lo + hi) / 2;
		char *entry = table + mid * 8;
		result = stricmp(*key, *(const char *const *)entry);
		if (!result)
			*key = entry + 4;
		else if (result < 0)
			hi = mid - 1;
		else
			lo = mid + 1;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x007486df
void fn_007486df()
{
	g_00c8028c = strlen(g_00c80290) == 3;
	g_00c80284 = strlen(g_00c80294) == 3;
	g_00c80280 = 0;
	g_00c80288 = g_00c8028c ? 2 : fn_00748d90(g_00c80290);
	EnumSystemLocalesA(fn_00748766, LCID_INSTALLED);
	if (!(g_00c80298 & 0x100) || !(g_00c80298 & 0x200) || !(g_00c80298 & 7))
		g_00c80298 = 0;
}

// FUNCTION: STARFLEETOP 0x00748766
BOOL CALLBACK fn_00748766(LPSTR locale)
{
	char text[120];
	LCID id = fn_00748d57(locale);
	if (!g_00c802a0(id, g_00c80284 ? 7 : 0x1002, text, sizeof(text)))
		goto failed;
	if (!stricmp(g_00c80294, text)) {
		if (!g_00c802a0(id, g_00c8028c ? 3 : 0x1001, text, sizeof(text)))
			goto failed;
		if (!stricmp(g_00c80290, text)) {
			g_00c80298 |= 0x304;
			g_00c80280 = g_00c8029c = id;
		} else if (!(g_00c80298 & 2)) {
			if (g_00c80288 && !_strnicmp(g_00c80290, text, g_00c80288)) {
				g_00c80298 |= 2;
				g_00c8029c = id;
				if (strlen(g_00c80290) == g_00c80288)
					g_00c80280 = id;
			} else if (!(g_00c80298 & 1) && fn_00748bba((unsigned short)id)) {
				g_00c80298 |= 1;
				g_00c8029c = id;
			}
		}
	}
	if ((g_00c80298 & 0x300) != 0x300) {
		if (!g_00c802a0(id, g_00c8028c ? 3 : 0x1001, text, sizeof(text)))
			goto failed;
		if (!stricmp(g_00c80290, text)) {
			g_00c80298 |= 0x200;
			if (g_00c8028c || !g_00c80288 || strlen(g_00c80290) != g_00c80288 ||
					fn_00748bd9(id, 1)) {
				g_00c80298 |= 0x100;
				if (!g_00c80280)
					g_00c80280 = id;
			}
		} else if (!g_00c8028c && g_00c80288 &&
				!_strnicmp(g_00c80290, text, g_00c80288) &&
				fn_00748bd9(id, 0)) {
			g_00c80298 |= 0x100;
			if (!g_00c80280)
				g_00c80280 = id;
		}
	}
	return !(g_00c80298 & 4);
	failed:
	g_00c80298 = 0;
	return TRUE;
}

// FUNCTION: STARFLEETOP 0x0074896a
void fn_0074896a()
{
	g_00c8028c = strlen(g_00c80290) == 3;
	if (g_00c8028c)
		g_00c80288 = 2;
	else
		g_00c80288 = fn_00748d90(g_00c80290);
	EnumSystemLocalesA(fn_007489c0, LCID_INSTALLED);
	if (!(g_00c80298 & 4))
		g_00c80298 = 0;
}

// FUNCTION: STARFLEETOP 0x007489c0
BOOL CALLBACK fn_007489c0(LPSTR locale)
{
	LCID id = fn_00748d57(locale);
	char language[120];
	if (!g_00c802a0(id, g_00c8028c ? 3 : 0x1001, language, sizeof(language))) {
		g_00c80298 = 0;
		return TRUE;
	}
	if (!stricmp(g_00c80290, language)
			? (g_00c8028c || fn_00748bd9(id, 1))
			: (!g_00c8028c && g_00c80288 &&
				!_strnicmp(g_00c80290, language, g_00c80288) && fn_00748bd9(id, 0))) {
		g_00c80298 |= 4;
		g_00c80280 = g_00c8029c = id;
	}
	return !(g_00c80298 & 4);
}

// FUNCTION: STARFLEETOP 0x00748a7d
void fn_00748a7d()
{
	g_00c80284 = strlen(g_00c80294) == 3;
	EnumSystemLocalesA(fn_00748ab4, LCID_INSTALLED);
	if (!(g_00c80298 & 4))
		g_00c80298 = 0;
}

// FUNCTION: STARFLEETOP 0x00748ab4
BOOL CALLBACK fn_00748ab4(LPSTR locale)
{
	LCID id = fn_00748d57(locale);
	char country[120];
	if (!g_00c802a0(id, g_00c80284 ? 7 : 0x1002, country, sizeof(country))) {
		g_00c80298 = 0;
		return TRUE;
	}
	if (!stricmp(g_00c80294, country) && fn_00748bba((unsigned short)id)) {
		g_00c80298 |= 4;
		g_00c80280 = g_00c8029c = id;
	}
	return !(g_00c80298 & 4);
}

// FUNCTION: STARFLEETOP 0x00748b3a
void fn_00748b3a()
{
	g_00c80298 |= 0x104;
	g_00c80280 = g_00c8029c = GetUserDefaultLCID();
}

// FUNCTION: STARFLEETOP 0x00748b54
int fn_00748b54(const char *codePage)
{
	char value[8];
	if (!codePage || !*codePage || !strcmp(codePage, "ACP")) {
		if (!g_00c802a0(g_00c8029c, LOCALE_IDEFAULTANSICODEPAGE, value, sizeof(value)))
			return 0;
		codePage = value;
	} else if (!strcmp(codePage, "OCP")) {
		if (!g_00c802a0(g_00c8029c, LOCALE_IDEFAULTCODEPAGE, value, sizeof(value)))
			return 0;
		codePage = value;
	}
	return fn_0073641f(codePage);
}

// FUNCTION: STARFLEETOP 0x00748bba
int fn_00748bba(unsigned short value)
{
	for (unsigned short *p = g_0088fcf4; p < g_0088fcf4 + 10; p++) {
		if (value == *p)
			return 0;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00748bd9
int fn_00748bd9(LCID locale, int checkName)
{
	char value[120];
	if (!g_00c802a0((locale & 0x3ff) | 0x400, LOCALE_ILANGUAGE, value, sizeof(value)))
		return 0;
	if (locale != fn_00748d57(value) && checkName &&
			fn_00748d90(g_00c80290) == strlen(g_00c80290))
		return 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x00748c3b
int fn_00748c3b()
{
	OSVERSIONINFOA info;
	info.dwOSVersionInfoSize = sizeof(info);
	return GetVersionExA(&info) && info.dwPlatformId == VER_PLATFORM_WIN32_NT;
}

// FUNCTION: STARFLEETOP 0x00748c71
int WINAPI fn_00748c71(LCID locale, LCTYPE type, LPSTR buffer, int length)
{
    int low = 0, high = 26, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        LCID id = g_0088f850[mid].id;
        if (locale == id) {
			const char *text = 0;
			switch (type) {
			case 1: text = g_0088f850[mid].language; break;
			case 3: text = g_0088f850[mid].abbreviated; break;
			case 7: text = g_0088f850[mid].countryCode; break;
			case 11: text = g_0088f850[mid].field11; break;
			case 0x1001: text = g_0088f850[mid].languageName; break;
			case 0x1002: text = g_0088f850[mid].countryName; break;
			case 0x1004: text = g_0088f850[mid].field1004; break;
			default: goto fallback;
			}
			if (text && length >= 1) {
				strncpy(buffer, text, length - 1);
				buffer[length - 1] = 0;
				return 1;
			}
			break;
		}
		if (locale < id) high = mid - 1;
		else low = mid + 1;
	}
fallback:
	return GetLocaleInfoA(locale, type, buffer, length);
}

// FUNCTION: STARFLEETOP 0x00748d57
unsigned long fn_00748d57(const char *text)
{
	unsigned long value = 0;
	char c;
	while ((c = *text++) != 0) {
		if (c >= 'a' && c <= 'f')
			c -= 'a' - '0' - 10;
		else if (c >= 'A' && c <= 'F')
			c -= 'A' - '0' - 10;
		value = value * 16 + c - '0';
	}
	return value;
}

// FUNCTION: STARFLEETOP 0x00748d90
int fn_00748d90(const char *text)
{
	int length = 0;
	for (;;) {
		char c = *text++;
		if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
			length++;
		else
			return length;
	}
}
