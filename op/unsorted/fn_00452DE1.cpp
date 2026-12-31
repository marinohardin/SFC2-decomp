//	fn_00452DE1.cpp: free functions of the marker unit at 0x00452de1; original file unknown.

#include "Tiger/tinifile.h"
#include "unsorted/sfcstreams.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/fn_00452b6f_elem.h"
#include "unsorted/tStoresState__tFighterInfo.h"

void fn_0040ecfd(char* text, tSFCStream& buf, unsigned char flags);
void fn_0040ed22(tSFCStream& buf, unsigned char flags);
void fn_0040e689(tSFCStream& buf);
void fn_0040e691(tSFCStream& buf);
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eafc(unsigned char* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb35(float* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);

// HYPOTHESIS: the NEWDATA1.INI file, opened on first use; the flag records that it was tried
extern char g_0090b511;
extern tINIFile* g_0090b514;

// HYPOTHESIS: the section name used when none is given
extern const char g_0083ad7c[];

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a static whose object and
// initializer are not identified.
// FUNCTION: STARFLEETOP 0x00452dd5
void fn_00452dd5()
{
	atexit( fn_004bd431 );
}

// The element is a tStoresState::tFighterInfo, and the body is what its implicit
// assignment does.
// FUNCTION: STARFLEETOP 0x00452de1
fn_00452b6f_elem& fn_00452b6f_elem::fn_00452de1( const fn_00452b6f_elem& other )
{
	tStoresState::tFighterInfo& to = *(tStoresState::tFighterInfo*)this;
	const tStoresState::tFighterInfo& from = *(const tStoresState::tFighterInfo*)&other;
	to.fObjectID = from.fObjectID;
	to.fObjectVersion = from.fObjectVersion;
	to.m0c = from.m0c;
	to.m1c = from.m1c;
	return *this;
}

// FUNCTION: STARFLEETOP 0x00452e16
tStoresState::tFighterInfo::tFighterInfo( const tFighterInfo& other )
	: nDataStore::tStreamable( other ), m0c( other.m0c ), m1c( other.m1c )
{
}

// HYPOTHESIS: a global tMatrix at 0x0090b520; its name is not known.
// FUNCTION: STARFLEETOP 0x00452e8a
tMatrix g_0090b520;

// FUNCTION: STARFLEETOP 0x00452ea6
void fn_00452ea6()
{
}

extern "C" int atexit( void (*func)( void ) );

// HYPOTHESIS: the atexit registration of a global; its destructor wrapper is fn_00452eb3.
void fn_00452eb3();

// FUNCTION: STARFLEETOP 0x00452ea7
void fn_00452ea7()
{
	atexit( fn_00452eb3 );
}

// HYPOTHESIS: the global at 0x0090b510 (the flag and the file above are inside it) and its
// destructor at 0x00452f29; a stand-in for a class whose name is not known.
class fn_00452f29_owner
{
public:
	void fn_00452f29();
};
extern fn_00452f29_owner g_0090b510;

// FUNCTION: STARFLEETOP 0x00452eb3
void fn_00452eb3()
{
	g_0090b510.fn_00452f29();
}

// HYPOTHESIS: the callee pops its arguments; __stdcall, or a member that does not read this
// FUNCTION: STARFLEETOP 0x00452ebd
long __stdcall fn_00452ebd(const char* sectionName, const char* key, long def)
{
	if (!g_0090b511)
	{
		g_0090b511 = 1;
		if (!g_0090b514)
			g_0090b514 = tINIFile::mNewINIFile("assets/specs/NEWDATA1.INI", 0);
	}
	if (g_0090b514)
	{
		if (!sectionName)
			sectionName = g_0083ad7c;
		tINISection* section = g_0090b514->mGetSection(sectionName, 0);
		if (section)
			return section->mGetInt32s(key, def);
	}
	return def;
}

// FUNCTION: STARFLEETOP 0x00452f29
void fn_00452f29()
{
	if (g_0090b514)
	{
		g_0090b514->mRelease();
		g_0090b514 = 0;
	}
}

// HYPOTHESIS: a table of system type names, indexed by the type index at +0xc
extern char* g_00841c34[];

// HYPOTHESIS: the first argument is the stream; the third carries the save or load flags
// FUNCTION: STARFLEETOP 0x00452f40
unsigned int tIndividualShipSystem::vfunction24(int param_1, unsigned int param_2, int param_3)
{
	if ((param_3 & 2) && (param_2 & 2) > 0)
	{
		fn_0040ecfd(g_00841c34[field_0c], *(tSFCStream*)param_1, param_3);
		fn_0040e689(*(tSFCStream*)param_1);
		fn_0040e9df((long*)&field_20, *(tSFCStream*)param_1, param_3, "fUniqueShipSystemID");
		fn_0040e689(*(tSFCStream*)param_1);
		param_2 -= 2;
	}
	return param_2;
}

// HYPOTHESIS: the second argument is not read; its type and meaning are unknown
// FUNCTION: STARFLEETOP 0x00452f97
long fn_00452f97(tSFCStream& buf, long param_2, unsigned char flags)
{
	char title[256];
	fn_0040ecfd(title, buf, flags);
	fn_0040e689(buf);
	long id;
	fn_0040e9df(&id, buf, flags, "fUniqueShipSystemID");
	fn_0040e689(buf);
	return id;
}

// HYPOTHESIS: the first argument is the stream, passed to this class as an int; the field
// names are the strings the original passes.
// FUNCTION: STARFLEETOP 0x00452fdb
unsigned int tIndividualShipSystem::vfunction22(int param_1, unsigned int param_2, unsigned int param_3)
{
	tSFCStream& s = *(tSFCStream*)param_1;
	int tabNumber = s.mGetTabNumber();
	if ((param_2 & 8) > 0)
	{
		field_46 = false;
		fn_0040ed22(s, param_3);
		param_2 = vfunction24(param_1, param_2, param_3);
		fn_0040ec85(4, &field_0c, s, param_3, g_00841c34[field_0c]);
		fn_0040e689(s);
		fn_0040e9df((long*)&field_10, s, param_3, "fCurrentHealth");
		fn_0040eb35(&field_34, s, param_3, "fPowerConsumptionRate");
		fn_0040eb35(&field_38, s, param_3, "fMaxCharge");
		fn_0040eb35(&field_3c, s, param_3, "fCharge");
		fn_0040eb35(&field_40, s, param_3, "fHoldingRate");
		fn_0040eafc((unsigned char*)&field_45, s, param_3, "fOnLine");
		fn_0040ec85(1, &field_30, s, param_3, "fMode");
		fn_0040e691(s);
	}
	else if ((param_2 & 0x20) > 0)
	{
		if (field_14)
		{
			param_2 = vfunction24(param_1, param_2, param_3);
			fn_0040e9df((long*)&field_10, s, param_3, "fCurrentHealth");
		}
	}
	else if ((param_2 & 0x80) > 0)
	{
		field_46 = false;
		param_2 = vfunction24(param_1, param_2, param_3);
		fn_0040e9df((long*)&field_10, s, param_3, "fCurrentHealth");
		fn_0040eb35(&field_34, s, param_3, "fPowerConsumptionRate");
		fn_0040eb35(&field_38, s, param_3, "fMaxCharge");
		fn_0040eb35(&field_3c, s, param_3, "fCharge");
		fn_0040eb35(&field_40, s, param_3, "fHoldingRate");
		fn_0040eafc((unsigned char*)&field_45, s, param_3, "fOnLine");
		fn_0040ec85(1, &field_30, s, param_3, "fMode");
	}
	else if ((param_2 & 0x40) > 0)
	{
		param_2 = vfunction24(param_1, param_2, param_3);
		fn_0040e9df((long*)&field_10, s, param_3, "fCurrentHealth");
		fn_0040eb35(&field_34, s, param_3, "fPowerConsumptionRate");
		fn_0040eb35(&field_38, s, param_3, "fMaxCharge");
		fn_0040eb35(&field_3c, s, param_3, "fCharge");
		fn_0040eb35(&field_40, s, param_3, "fHoldingRate");
		fn_0040eafc((unsigned char*)&field_45, s, param_3, "fOnLine");
		fn_0040ec85(1, &field_30, s, param_3, "fMode");
		field_46 = false;
	}
	fn_0040e689(s);
	param_2 = mStreamOutSystemSpecificData(s, param_2, param_3);
	if (field_24)
	{
		tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3();
		while (pSystem)
		{
			pSystem->vfunction22(param_1, param_2, param_3);
			pSystem = (tIndividualShipSystem*)pSystem->vfunction5();
		}
	}
	s.mSetTabNumber(tabNumber);
	return param_2;
}
