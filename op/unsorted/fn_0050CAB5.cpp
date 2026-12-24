// Unit:      unsorted/fn_0050CAB5.cpp
// Functions: 0x0050cab5 to 0x0050cef5, 8 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

#include "Tiger/tbasicfile.h"
#include "Tiger/tbasicsoundfilezip.h"
#include "unsorted/tSndMgr_Miles.h"

// MATCH-ONLY: the list's node allocation is written out in unsorted/fn_00520000.cpp.
template<> std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// FUNCTION: STARFLEETOP 0x0050cab5
fn_0050cb59_object::fn_0050cb59_object()
{
	field_0 = 0xffff;
	field_8 = 0;
	field_2 = 1;
	field_3 = 0;
	field_4 = 0;
	field_3c4 = 0;
}

// FUNCTION: STARFLEETOP 0x0050cb19
tSndZipInfoMgr::~tSndZipInfoMgr()
{
	mDone();
}

// HYPOTHESIS: an entry of the list at +0x18 below: two values and a list, by its destruction only.
struct fn_0050cc11_entry
{
	int					field_0;
	int					field_4;
	std::list<void*>	field_8;
};

// HYPOTHESIS: four lists; only the element of the third is known, as a pointer the destructor
// deletes. It is probably fn_0050cec5_Owner below, which inserts in a list at the same +0x24.
class fn_0050cc11_type
{
public:
	~fn_0050cc11_type();

protected:
	std::list<void*>				field_0;
	std::list<void*>				field_c;
	std::list<fn_0050cc11_entry*>	field_18;
	std::list<void*>				field_24;
};

// HYPOTHESIS: owns a sound zip directory, a file and a list of the objects above; the other
// members are not known.
class fn_0050cb59_type
{
public:
	~fn_0050cb59_type();

protected:
	char							pad_0[0x60];
	tSndZipInfoMgr					field_60;
	tBasicFile						*field_2b4;
	char							pad_2b8[0x100];
	std::list<fn_0050cc11_type*>	field_3b8;
};

// FUNCTION: STARFLEETOP 0x0050cb59
fn_0050cb59_type::~fn_0050cb59_type()
{
	field_60.mDone();
	if ( field_2b4 )
	{
		field_2b4->mClose();
		field_2b4->mDispose();
		field_2b4 = 0;
	}
	std::list<fn_0050cc11_type*>::iterator it;
	while ( ( it = field_3b8.begin() ) != field_3b8.end() )
	{
		delete *it;
		field_3b8.erase( it );
	}
}

// FUNCTION: STARFLEETOP 0x0050cc11
fn_0050cc11_type::~fn_0050cc11_type()
{
	std::list<fn_0050cc11_entry*>::iterator it;
	while ( ( it = field_18.begin() ) != field_18.end() )
	{
		delete *it;
		field_18.erase( it );
	}
}

void __cdecl fn_007364c0(char *aDest, const char *aSource);

// HYPOTHESIS: class and member types are not known; layout from the bytes only.
class fn_0050cec5_Owner
{
public:
	class tMember
	{
	public:
		void fn_0050deb5(const char **, const char *, char *);
	};

	void fn_0050cec5(const char *);

protected:
	char		pad_0[0x24];
	tMember		field_24;
	const char	*field_28;
};

// FUNCTION: STARFLEETOP 0x0050cec5
void fn_0050cec5_Owner::fn_0050cec5(const char *aName)
{
	char buf[16];
	fn_007364c0(buf, aName);
	field_24.fn_0050deb5(&aName, field_28, buf);
}
