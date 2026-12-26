//	unsorted/tClientCharacter.h: tClientCharacter and the stand-ins its declaration needs. Its
//	functions are in unsorted/tClientCharacter.cpp.

#if !defined( tClientCharacter_h )
#define tClientCharacter_h

#include <string>
#include <vector>
#include "Common/DataStore/Streamable.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tObject_0042ade3.h"

class tObject_00429f17;

// HYPOTHESIS: the 0xd0-byte object the member at +0xcc points to is a tMetaMapHex, built by
// 0x005391b0 with 0; the guarded pointer keeps this stand-in for it until its users move.
class tObject_005391b0 {
public:
	tObject_005391b0(int arg = 0);
	tObject_005391b0 &operator=(const tObject_005391b0 &other);
	char m_00[0xd0];
};

// HYPOTHESIS: the object 0x00429d06 copies a tClientCharacter from; its class is not recovered,
// its accessors are declared from the calls: the virtual function at +0x30 returns the object's
// database identifier, the rest are plain members. 0x00413c68 is shared, through
// identical code folding, with an unrelated getter; operator* (0x00604259) and Done
// (0x005f4352) likewise serve both the const and the non-const tAccessPointer.
class tObject_00543551 {
public:
	virtual void vfunction00();
	virtual void vfunction04();
	virtual void vfunction08();
	virtual void vfunction0c();
	virtual void vfunction10();
	virtual void vfunction14();
	virtual void vfunction18();
	virtual void vfunction1c();
	virtual void vfunction20();
	virtual void vfunction24();
	virtual void vfunction28();
	virtual void vfunction2c();
	virtual const nDatabase::tID *vfunction30() const;
	std::string fn_00543551() const;
	std::string fn_005433a7() const;
	std::string fn_00543459() const;
	int fn_00543495() const;
	int fn_005434a3() const;
	int fn_00413c68() const;
	int fn_0054349c() const;
	int fn_0054a8c8() const;
	int fn_0054a61d() const;
	tHexPoint fn_005434b1() const;
	int fn_00543514() const;
	const tHexPoint &fn_005435c3() const;
	const tHexPoint &fn_005434d6() const;
	int fn_0054312b() const;
	bool fn_005433e8() const;
	tSingleAccessWrapper<std::vector<int> >::iConstPtr fn_005434f7() const;
};

// HYPOTHESIS: member types and the trivially destroyed fields between them are inferred from
// the destructor only.
class tClientCharacter : public nDataStore::tStreamable {
public:
	// 0x004292ab
	tClientCharacter();
	tClientCharacter(const tClientCharacter &other);
	tClientCharacter(const tObject_00543551 *source);
	virtual ~tClientCharacter();
	tClientCharacter &fn_0042984d(const tClientCharacter &other);
	void fn_00429d06(const tObject_00543551 *source);
	void fn_00429f0d(tObject_00429f17 *stream);
	// HYPOTHESIS: vtable slot 1 is 0x00429f0d, which the unit still holds as fn_00429f0d with an
	// unrecovered stream type; declared so that the class can be a member of another.
	void StreamOut(nDataStore::tOutput &output) const;
	void StreamIn(nDataStore::tInput &input);
	std::string m_0c;
	std::string m_1c;
	int m_2c;
	std::string m_30;
	int m_40;
	int m_44;
	int m_48;
	int m_4c;
	int m_50;
	int m_54;
	int m_58;
	tHexPoint m_5c;
	tHexPoint m_70;
	tHexPoint m_84;
	int m_98;
	bool m_9c;
	tObject_0042ade3 m_a0;
	tSingleAccessWrapper<std::vector<int> > m_b4; // HYPOTHESIS: element type not recovered
	tSingleAccessWrapper<tObject_005391b0> m_cc;
	tOptex m_e4;
};

// HYPOTHESIS: the size is the end of the optex at +0xe4; only the destructor confirms the layout.
typedef char tClientCharacter_size_is_0xf8[sizeof(tClientCharacter) == 0xf8 ? 1 : -1];

#endif
