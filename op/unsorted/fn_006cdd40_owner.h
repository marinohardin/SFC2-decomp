//	fn_006cdd40_owner.h: the socket object with its list of entries, shared by fn_006CDB50.cpp and
//	fn_006D1000.cpp. Include <windows.h> or <winsock2.h> first.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006cdd40_owner_h
#define fn_006cdd40_owner_h 1

#include <list>

// HYPOTHESIS: an entry of the list below; only the two slots its callers use are known.
class fn_006cdd40_entry
{
public:
	virtual void fn_vfunction0();
	virtual int fn_vfunction1(int a1);
	virtual int fn_vfunction2(int a1);
};

// HYPOTHESIS: the owner is unknown; the critical section at 0x08 guards the list at 0x40.
class fn_006cdd40_owner
{
public:
	void fn_006cdd40(fn_006cdd40_entry* entry);
	int fn_006cde10(int a1);
	int fn_006cdeb0(int a1);

	char	pad00[8];
	CRITICAL_SECTION	m_08;
	char	pad20[0x40 - 0x20];
	std::list<fn_006cdd40_entry*>	m_40;
};

#endif	// fn_006cdd40_owner_h
