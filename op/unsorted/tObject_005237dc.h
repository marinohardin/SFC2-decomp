#ifndef TOBJECT_005237DC_H
#define TOBJECT_005237DC_H

// HYPOTHESIS: a member object at +4 whose constructor is 0x00524090; its fields are unknown.
class tObject_00524090
{
public:
	tObject_00524090();

	char m_00[0x220];
};

// HYPOTHESIS: 0x005236d8 is a constructor: an index set to -1, then the member at +4 constructed.
class tObject_005236d8
{
public:
	tObject_005236d8();

	int m_00;
	tObject_00524090 m_04;
};

// HYPOTHESIS: 0x005237d1 is a constructor: a flag set, then a float cleared.
class tObject_005237d1
{
public:
	tObject_005237d1();

	bool m_00;
	float m_04;
};

#include <memory>
#ifdef TOBJECT_005237DC_DESTROYS_VECTOR	// MATCH-ONLY: in every unit it changes 0x004dae0e
#include "unsorted/fn_005717f7_vector.h"
#endif

// HYPOTHESIS: the 16-byte member at +0x34cc, laid out like a VC6 vector of 32-bit values (an
// allocator byte, then first, last and end-of-storage pointers); destroyed through 0x00571a7a,
// the destructor tPanelMgr's and tCampaignInfo's vectors use (each declared only in its own .cpp).
class tObject_005237dc_Vector
{
public:
	// As the library's vector: 0x005237dc copies the (empty) allocator argument's byte.
	tObject_005237dc_Vector(const std::allocator<void *> &allocator = std::allocator<void *>())
		: m_00(allocator), m_04(0), m_08(0), m_0c(0) {}
#ifdef TOBJECT_005237DC_DESTROYS_VECTOR	// MATCH-ONLY: 0x00571a7a is claimed on fn_005717f7_vector
	~tObject_005237dc_Vector() { ((fn_005717f7_vector *)this)->fn_005717f7_vector::~fn_005717f7_vector(); }
#else
	~tObject_005237dc_Vector();
#endif
	void fn_00571a69(void *const &value); // HYPOTHESIS: the append tPanelMgr's vectors use
	unsigned int size() const;

	std::allocator<void *> m_00;
	char m_01[3];
	void **m_04;
	void **m_08;
	void **m_0c;
};

class tEnergyRequest;
class tExtraEnergyRequest;

// HYPOTHESIS: the objects in m_dc: slot 0 takes an amount and returns whether it wants more,
// slot 1 ends a round, slot 3 returns the amount asked for (-1 for any); 0x00523ffd adds slots 4
// and 5 for an entry's weight and checks slot 2 against the amount on offer.
class tObject_00523e72_Slot
{
public:
	virtual bool vfunction0(float amount);
	virtual void vfunction1();
	virtual float vfunction2();
	virtual float vfunction3();
	virtual float vfunction4();
	virtual float vfunction5();
};
class tObject_00528a11;

// HYPOTHESIS: the part at +0x14 of the object at +0x34dc of tObject_005237dc: slot 3 (offset 0xc)
// returns the amount it asks for, slot 0 takes the amount given, slot 1 follows it.
class tObject_00523afd_Request
{
public:
	virtual void vfunction0(float amount);
	virtual void vfunction1();
	virtual void vfunction2();
	virtual float vfunction3();
};

// HYPOTHESIS: the object at +0x34dc of tObject_005237dc; only the part at +0x14 is known.
class tObject_00523afd_Owner
{
public:
	char m_00[0x14];
	tObject_00523afd_Request m_14;
};

// HYPOTHESIS: the power object at 0xd4 of tAICaptain, 0x34e0 bytes; its constructor (0x005237dc) takes the ship ID and 0x00523a86 adds an energy request to it.
class tObject_005237dc
{
public:
	tObject_005237dc(int aShipID);
	~tObject_005237dc();
	void fn_00523a86(tExtraEnergyRequest *aRequest);
	void fn_00523c41(int aMode); // HYPOTHESIS: takes a mode; 0x0051e454 passes 2 while the ship is in a formation, else 0.
	void fn_00523ad3(); // HYPOTHESIS: 0x0051e613 calls it before it chooses a selector; nothing returned is used.
	void fn_00523afd(tObject_00528a11 *aSelector); // HYPOTHESIS: takes the selector 0x0051e613 chose (the object at 0x35c8 of tAICaptain).
	// Appends to the vector at +0x34cc and returns the index it got. Its one caller, the
	// constructor 0x00524112 of tPriorityPowerRequest, passes itself: an energy request.
	int fn_005238aa(tEnergyRequest *aRequest);
	// The same address under its older parameter type, kept only while the unclaimed body in
	// fn_00523000.cpp still defines it so; to be removed once that body takes tEnergyRequest *.
	int fn_005238aa(void *aValue);
	void fn_005238d7(int aColumn, float amount, bool partial, int index, int *pSelector); // HYPOTHESIS: pSelector[2] picks the row; with none, all four rows of the column.
	float fn_00523967(); // HYPOTHESIS: sums floats the ship's systems report; 0 without the ship.
	void fn_00523c59();
	float fn_00523e72(float amount); // HYPOTHESIS: serves column 5 and returns what is left.
	void fn_00523ffd(float amount, bool aFirst);

	float m_00[4];
	tObject_005237d1 m_10[25];
	unsigned char m_d8; // the number of requests in m_dc
	char m_d9[3];
	tObject_00523e72_Slot *m_dc[25];
	int m_140;
	bool m_144; // HYPOTHESIS: set by 0x00523967 when its last term was added.
	char m_145[3];
	int m_148;
	int m_14c;
	tObject_005236d8 m_150[24];
	int m_34b0;
	int m_34b4[6]; // HYPOTHESIS: the columns of m_150 in the order 0x00523afd serves them; 5 is special.
	tObject_005237dc_Vector m_34cc;
	tObject_00523afd_Owner *m_34dc;
};

inline unsigned int tObject_005237dc_Vector::size() const
{
	return m_04 == 0 ? 0 : m_08 - m_04;
}

#endif
