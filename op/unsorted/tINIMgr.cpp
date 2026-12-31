// HYPOTHESIS: tINIMgr has a vftable (0x795c0c) and one pointer-sized member at +4;
// 0x0040ceae is the compiler-generated static initializer of a global tINIMgr
// (the constructor inlined), not a callable constructor.
// HYPOTHESIS: the destructor was defined inline: the original inlines its body (vftable
// store, then a call to 0x0040cf2e) into both the scalar deleting destructor at 0x0040cec0
// and the atexit destructor of the global at 0x0040ceee. 0x0040cf2e (unnamed, so
// dc_CloseFile) releases the object at +4 through two virtual calls and clears the member.
// tINIFile, the INI file the manager holds, and tINISection, the section its slot +0xc returns,
// are declared in Tiger/tinifile.h.
#include "Tiger/tinifile.h"

#include "unsorted/tINIMgr.h"	// the class; empty lines keep the line numbers



















extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040ce98
void fn_0040ce98()
{
	atexit(fn_004bd431);
}

// The global manager. The compiler generates three functions from this definition, with no
// source line of their own: the dynamic initializer (_$E1, the inline constructor expanded),
// the atexit registration (_$E3) and the atexit destructor (_$E2).
// FUNCTION: STARFLEETOP 0x0040ceee
// FUNCTION: STARFLEETOP 0x0040cee2
// FUNCTION: STARFLEETOP 0x0040ceae
tINIMgr g_tINIMgr;

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor
// (??_GtINIMgr@@UAEPAXI@Z), which has no source line the harness could claim; the
// original source had only the inline destructor above, and the compiler wrote this body.
// FUNCTION: STARFLEETOP 0x0040cec0
tINIMgr* tINIMgr::fn_0040cec0(unsigned int flags)
{
	this->tINIMgr::~tINIMgr();
	if (flags & 1)
		operator delete(this);
	return this;
}

class fn_008cc580_Settings;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline fn_008cc580_Settings* fn_emit_0040cf07()
{
	return (fn_008cc580_Settings*)&g_tINIMgr;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_0040cf07_value fn_emit_0040cf07()

// HYPOTHESIS: the pointer the game reads its settings through is aimed at the global manager.
// FUNCTION: STARFLEETOP 0x0040cf07
fn_008cc580_Settings* g_p008cc580 = fn_emit_0040cf07_value;

// FUNCTION: STARFLEETOP 0x0040cf12
// HYPOTHESIS: releases the current INI file, then opens fileName with the default
// (null) tBasicFile factory.
void tINIMgr::dc_OpenFile(const char* fileName)
{
	dc_CloseFile();
	m_field4 = tINIFile::mNewINIFile(fileName, 0);
}

// FUNCTION: STARFLEETOP 0x0040cf2e
// HYPOTHESIS: closes the current INI file (slot +0x10), releases it (slot +0x8),
// and clears the member.
void tINIMgr::dc_CloseFile()
{
	if (m_field4) {
		m_field4->mFlush();
		m_field4->mRelease();
		m_field4 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0040cf4b
// HYPOTHESIS: forwards to the current INI file's slot +0x10 (the call 0x0040cf2e makes
// before releasing it) without releasing the file.
void tINIMgr::dc_FlushFile()
{
	if (m_field4)
		m_field4->mFlush();
}

// FUNCTION: STARFLEETOP 0x0040cf58
// HYPOTHESIS: a lookup with a default: asks the current INI file (slot +0xc) for the
// object named by section, and when one is found asks it (slot +0x0) for key,
// passing defaultValue as the default; otherwise returns defaultValue.
int tINIMgr::dc_ReadUnsigned(int section, int key, int defaultValue)
{
	if (m_field4) {
		tINISection* entry = m_field4->mGetSection((const char*)section, 0);
		if (section && entry)
			return entry->mGetInt32u((const char*)key, defaultValue);
	}
	return defaultValue;
}

// FUNCTION: STARFLEETOP 0x0040cf8b
// HYPOTHESIS: the truth-value counterpart of 0x0040cf58: looks up the object named by section
// (slot +0xc) and passes key and value to its slot +0x4; false when there is none.
unsigned char tINIMgr::dc_WriteUnsigned(int section, int key, int value)
{
	if (m_field4) {
		tINISection* entry = m_field4->mGetSection((const char*)section, 0);
		if (section && entry)
			return entry->mPutInt32u((const char*)key, value);
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0040cfbe
// HYPOTHESIS: the third typed counterpart of 0x0040cf58: looks up the object named by
// section (slot +0xc) and asks its slot +0x8 for key with defaultValue as the default.
// The return type is not known; int is a guess.
int tINIMgr::dc_ReadSigned(int section, int key, int defaultValue)
{
	if (m_field4) {
		tINISection* entry = m_field4->mGetSection((const char*)section, 0);
		if (section && entry)
			return entry->mGetInt32s((const char*)key, defaultValue);
	}
	return defaultValue;
}

// FUNCTION: STARFLEETOP 0x0040cff2
// HYPOTHESIS: the second truth-value counterpart of 0x0040cf58: looks up the object named by
// section (slot +0xc) and passes key and value to its slot +0xc; false when there
// is none.
unsigned char tINIMgr::dc_WriteSigned(int section, int key, int value)
{
	if (m_field4) {
		tINISection* entry = m_field4->mGetSection((const char*)section, 0);
		if (section && entry)
			return entry->mPutInt32s((const char*)key, value);
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0040d025
// HYPOTHESIS: the four-argument counterpart of 0x0040cf58: looks up the object named by
// section (slot +0xc) and passes key to size to its slot +0x10; 0 when there is
// none. The return type is not known; int is a guess.
int tINIMgr::dc_ReadString(int section, int key, int defaultValue, int buffer, int size)
{
	if (m_field4) {
		tINISection* entry = m_field4->mGetSection((const char*)section, 0);
		if (section && entry)
			return entry->mGetString((const char*)key, (const char*)defaultValue, (char*)buffer, size);
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0040d05e
// HYPOTHESIS: the third truth-value counterpart of 0x0040cf58: looks up the object named by
// section (slot +0xc) and passes key and value to its slot +0x14; false when there
// is none.
unsigned char tINIMgr::dc_WriteString(int section, int key, int value)
{
	if (m_field4) {
		tINISection* entry = m_field4->mGetSection((const char*)section, 0);
		if (section && entry)
			return entry->mPutString((const char*)key, (const char*)value);
	}
	return false;
}
