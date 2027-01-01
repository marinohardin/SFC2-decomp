// Unit:      unsorted/fn_0060D529.cpp
// Functions: 0x0060d529 to 0x0060dfab, 21 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/fn_00571a58_owner.h"

class tObject;

#include "unsorted/fn_0060d7c1_Object.h"

// MATCH-ONLY: 0x0060d7d9 has an unwind state for its stream, as an inline destructor gives.
#define SFCSTREAM_INLINE_DESTRUCTOR
#include "unsorted/sfcstreams.h"
#include "Tiger/tbasicfile.h"
#include "Tiger/tpart.h"
#include "Tiger/tFSSession.h"
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_0052cd0f_owner.h"
#include "unsorted/tObject_0096ed60.h"
#include <string.h>
#include "Tiger/tvectormath.h"
#include "unsorted/g_00c3abe8_Owner.h"
#include "unsorted/g_00c3abd0_Owner.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060d4fc
void fn_0060d4fc()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3abf8; its name is not known.
// FUNCTION: STARFLEETOP 0x0060d50d
tMatrix g_00c3abf8;

// HYPOTHESIS: a vector; the element type is taken from the erase its clear calls.
// FUNCTION: STARFLEETOP 0x0060d552
// FUNCTION: STARFLEETOP 0x0060d546
// FUNCTION: STARFLEETOP 0x0060d529
fn_005717f7_vector g_00c3abe8_Owner::g_00c3abe8;

// HYPOTHESIS: a vector of pointers used as a stack; the element type is taken from the same erase.
// FUNCTION: STARFLEETOP 0x0060d5a0
// FUNCTION: STARFLEETOP 0x0060d594
// FUNCTION: STARFLEETOP 0x0060d577
fn_005717f7_vector g_00c3abd0_Owner::g_00c3abd0;

// HYPOTHESIS: a static member of a class not recovered; the element type is that of the other two.
class g_00c3abc0_Owner
{
public:
	static fn_005717f7_vector g_00c3abc0;
};

// FUNCTION: STARFLEETOP 0x0060d5ee
// FUNCTION: STARFLEETOP 0x0060d5e2
// FUNCTION: STARFLEETOP 0x0060d5c5
fn_005717f7_vector g_00c3abc0_Owner::g_00c3abc0;

// MATCH-ONLY: the three members seen as the library vectors their users call; a macro does not
// expand again inside itself.
#define g_00c3abe8 (*(std::vector<tObject*>*)&g_00c3abe8_Owner::g_00c3abe8)
#define g_00c3abd0 (*(std::vector<tObject*>*)&g_00c3abd0_Owner::g_00c3abd0)
#define g_00c3abc0 (*(std::vector<tObject*>*)&g_00c3abc0_Owner::g_00c3abc0)

// MATCH-ONLY: the initializer list is a macro because tools/manifest.py reads a global's
// definition only as one line without braces.
#define SCRIPT_NAMES_00C3A8F0 { \
	"Fed_1Errand.scr", \
	"Kli_1ExpeditionToOrgania.scr", \
	"Rom_1FourFunerals.scr", \
	"Lyr_1AColdQuietPlace.scr", \
	"Hyd_1Midwife.scr", \
	"Gor_1ASign.scr", \
	"Fed_1Errand.scr", \
	"Kli_1ExpeditionToOrgania.scr" }

// HYPOTHESIS: 18 script file names, of which the definition gives the first eight.
// FUNCTION: STARFLEETOP 0x0060d6b8
// FUNCTION: STARFLEETOP 0x0060d6ac
// FUNCTION: STARFLEETOP 0x0060d613
tString g_00c3a8f0[18] = SCRIPT_NAMES_00C3A8F0;

// HYPOTHESIS: a 32-bit flag; only the test against zero is seen.
extern int g_00c3ac3c;

// HYPOTHESIS: a comparison of two names that returns true when they match.
bool fn_0060e2a9(const char* a, const char* b);
void fn_0060df57();
void fn_0060e2bf(void* p);
unsigned int fn_0060de50(char c, unsigned int crc);

void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb35(float* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ea18(unsigned long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ea51(short* value, tSFCStream& buf, unsigned char flags, char* name);

// HYPOTHESIS: the class is not recovered. 0x0060d7d9 allocates 0x148 bytes and calls the record's
// constructor and destructor on them, so the record is taken to be its base.
class fn_0060d6cc_Object : public fn_00529e49_owner
{
public:
	void fn_0060d6cc(tSFCStream& buf, unsigned char flags);

	__int64 m_date;
	short m_fileChecksum;
	int m_13c;
	bool m_140;		// HYPOTHESIS: the script file is still in the folder
};

// FUNCTION: STARFLEETOP 0x0060d6cc
void fn_0060d6cc_Object::fn_0060d6cc(tSFCStream& buf, unsigned char flags)
{
	unsigned long dateHi = (unsigned long)(m_date >> 32);
	unsigned long dateLo = (unsigned long)m_date;
	fn_0040ea18(&dateHi, buf, flags, "fDate_hi");
	fn_0040ea18(&dateLo, buf, flags, "fDate_lo");
	m_date = ((__int64)dateHi << 32) | dateLo;
	fn_0040ea51(&m_fileChecksum, buf, flags, "fFileChecksum");
}

// HYPOTHESIS: a free function. The symbol table calls 0x0060d7d9 tSession::~tSession, but the
// jump to it here loads no object.
void fn_0060d7d9();
void fn_0060e135();

// FUNCTION: STARFLEETOP 0x0060d757
void fn_0060d757()
{
	for (std::vector<tObject*>::iterator it = g_00c3abe8.begin(); it != g_00c3abe8.end(); ++it)
		delete (fn_0060d7c1_Object*)*it;
	g_00c3abe8.clear();
	g_00c3abd0.clear();
	fn_0060df57();
	g_00c3ac3c = 0;
}

// FUNCTION: STARFLEETOP 0x0060d7c6
void fn_0060d7c6()
{
	if (g_00c3ac3c)
		fn_0060e135();
	else
		fn_0060d7d9();
}

int fn_0040f9ea(char *a, char *b);
short fn_0060ddd3(char* name);
// HYPOTHESIS: a C runtime function that takes a file name and a permission mode.
int fn_0073a261(const char* name, int mode);

// HYPOTHESIS: the version of the file the script records are kept in.
extern const float g_007b6480;

// Reads the kept script records, brings them up to date with the script files in the folder and
// writes them back when anything changed.
//
// 0x0040d67d is the SDK's tSFCStream::mReset.
// FUNCTION: STARFLEETOP 0x0060d7d9
void fn_0060d7d9()
{
	fn_0060d757();
	tFileSession session;
	tDir appDir = session.mGetAppPath().mGetParentDir();
	int extLength = strlen(".scr");
	tDir dir;
	if (strlen("assets/scripts") > 0)
	{
		tString scripts("assets/scripts");
		dir = appDir.mGetNamedDir(scripts);
	}
	else
		dir = appDir;
	tString fileName(dir.mGetName());
	fileName += "/scripts.lst";
	tSFCStream stream(200000);
	bool changed = true;
	tBasicFile* file = tBasicFile::mNewBasicFile();
	if (file && file->mOpenForRead(fileName.mCharStr(0)))
	{
		unsigned char* data = stream.mGetWritePtr();
		long size = 0;
		file->mRead(&size, 4);
		if (size > 0)
		{
			file->mRead(data, size);
			stream.fn_0040d8e8(data + size);
			float version;
			fn_0040eb35(&version, stream, 1, "specversion");
			if (version == g_007b6480)
			{
				fn_0040e9df((long*)&g_00c3ac3c, stream, 1, "count");
				int i = g_00c3ac3c;
				while (i--)
				{
					fn_0060d6cc_Object* entry = new fn_0060d6cc_Object;
					entry->fn_0060d6cc(stream, 1);
					entry->m_140 = false;
					((fn_00571a58_owner*)&g_00c3abe8)->fn_00571a69((int)&entry);
				}
				changed = false;
			}
			stream.mReset();
		}
		file->mClose();
	}

	int count = g_00c3ac3c;
	tPathIterator iterator = dir.mGetPathIterator();
	tPath path;
	for (path = iterator.mFirst(); path.mValid(); path = iterator.mNext(path))
	{
		char* name = path.mGetName().mCharStr(0);
		int length = strlen(name);
		tDate date = path.mGetDate();
		if (length > extLength && fn_0040f9ea(name + (length - extLength), ".scr") == 0)
		{
			int i = g_00c3ac3c;
			while (i--)
			{
				if (fn_0060e2a9(((fn_0060d6cc_Object*)g_00c3abe8[i])->m_04.c_str(), name))
				{
					if (date.f_00 == ((fn_0060d6cc_Object*)g_00c3abe8[i])->m_date)
					{
						((fn_0060d6cc_Object*)g_00c3abe8[i])->m_140 = true;
						goto next;
					}
					changed = true;
					break;
				}
			}
			fn_0060d6cc_Object* entry = new fn_0060d6cc_Object;
			if (entry)
			{
				entry->m_04 = name;
				entry->m_date = date.f_00;
				entry->m_140 = true;
				entry->m_fileChecksum = 0;
				gObject_0096ed60.fn_0052bf92(name);
				if (((fn_0052cd0f_owner*)&gObject_0096ed60)->fn_0052ce47((int)entry))
				{
					entry->m_fileChecksum = fn_0060ddd3((char*)entry->m_04.c_str());
					((fn_00571a58_owner*)&g_00c3abe8)->fn_00571a69((int)&entry);
					count++;
					changed = true;
				}
				else
					delete entry;
				gObject_0096ed60.fn_0052bf32();
			}
		}
next:	;
	}

	int i = g_00c3ac3c = count;
	while (i--)
	{
		if (!((fn_0060d6cc_Object*)g_00c3abe8[i])->m_140)
		{
			delete (fn_0060d6cc_Object*)g_00c3abe8[i];
			// MATCH-ONLY: the vector of pointers whose erase the linker kept (0x00603dee).
			((std::vector<void*>*)&g_00c3abe8)->erase(((std::vector<void*>*)&g_00c3abe8)->begin() + i);
			g_00c3ac3c--;
			changed = true;
		}
	}

	if (file)
	{
		if (changed)
		{
			int mode = fn_0073a261(fileName.mCharStr(0), 0x180);
			if (file->mOpenForWrite(fileName.mCharStr(0)))
			{
				unsigned char* data = stream.mGetReadPtr();
				float version = g_007b6480;
				fn_0040eb35(&version, stream, 2, "specversion");
				fn_0040e9df((long*)&g_00c3ac3c, stream, 2, "count");
				int j = g_00c3ac3c;
				while (j--)
					((fn_0060d6cc_Object*)g_00c3abe8[j])->fn_0060d6cc(stream, 2);
				long size = stream.mGetReadSize();
				if (size > 0)
				{
					file->mWrite(&size, 4);
					file->mWrite(data, size);
				}
				stream.mReset();
				file->mClose();
				fn_0073a261(fileName.mCharStr(0), mode);
			}
		}
		file->mDispose();
	}
	fn_0060e135();
}

// HYPOTHESIS: the CRC of the name in upper case, taken from its last character to its first,
// then over '9'.
// FUNCTION: STARFLEETOP 0x0060ddd3
short fn_0060ddd3(char* name)
{
	unsigned int crc = 0;
	tString upper(name);
	upper.mToUpper();
	char* chars = upper.mCharStr(0);
	int length = upper.mStrLen();
	while (length--)
		crc = fn_0060de50(chars[length], crc);
	return fn_0060de50('9', crc);
}

// HYPOTHESIS: a 16-bit CRC step with polynomial 0x1021; parameter types from the loads.
// FUNCTION: STARFLEETOP 0x0060de50
unsigned int fn_0060de50(char c, unsigned int crc)
{
	for (int i = 0; i < 8; i++)
	{
		if (crc & 0x8000)
			crc = (crc << 1) ^ 0x1021;
		else
			crc <<= 1;
	}
	return crc ^ c;
}

void fn_0060de93(char* record);

// FUNCTION: STARFLEETOP 0x0060de73
void fn_0060de73(int index)
{
	if (index != -1 && index < 0x12)
		fn_0060de93((char*)&g_00c3a8f0[index]);
}

// HYPOTHESIS: the object last handed to fn_0060e2bf. The inlined size test is the library's
// vector, so the call to 0x00603dee is taken to be its erase (other units call it fn_00603dee).
extern void* g_00c3ac40;

// FUNCTION: STARFLEETOP 0x0060de93
void fn_0060de93(char* record)
{
	fn_0060d7c1_Object* found = 0;
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[i];
		if (fn_0060e2a9(entry->m_04.c_str(), ((tString*)record)->mCharStr(0)))
		{
			found = entry;
			break;
		}
	}
	((fn_00571a58_owner*)&g_00c3abd0)->fn_00571a69((int)&found);
}

// FUNCTION: STARFLEETOP 0x0060def5
void fn_0060def5(char* record)
{
	fn_0060d7c1_Object* found = 0;
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[i];
		if (fn_0060e2a9(entry->m_04.c_str(), ((tString*)record)->mCharStr(0)))
		{
			found = entry;
			break;
		}
	}
	((fn_00571a58_owner*)&g_00c3abc0)->fn_00571a69((int)&found);
}

// The range erase at 0x00425ed6 is in unsorted/fn_00425000.cpp.
template<> std::vector<tObject*>::iterator std::vector<tObject*>::erase(iterator first, iterator last);

// FUNCTION: STARFLEETOP 0x0060df57
void fn_0060df57()
{
	g_00c3abc0.erase(g_00c3abc0.begin(), g_00c3abc0.end());
}

// FUNCTION: STARFLEETOP 0x0060df6e
void* fn_0060df6e()
{
	void* p = 0;
	if (!g_00c3abd0.empty())
	{
		p = g_00c3abd0.back();
		g_00c3abd0.pop_back();
	}
	fn_0060e2bf(p);
	return g_00c3ac40;
}

// HYPOTHESIS: hands on the first entry of this kind and number that has the race's bit.
// FUNCTION: STARFLEETOP 0x0060dfab
int fn_0060dfab(int kind, int race, int index)
{
	fn_0060d7c1_Object* found = 0;
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[i];
		if ((entry->m_48 & (1 << race)) && entry->m_44 == kind && entry->m_7c == index)
		{
			found = entry;
			break;
		}
	}
	fn_0060e2bf(found);
	return (int)g_00c3ac40;
}
