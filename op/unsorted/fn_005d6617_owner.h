// fn_005d6617_owner.h: the logon object's members, shared by fn_005D5000.cpp and fn_005D6000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d6617_owner_h
#define fn_005d6617_owner_h 1

#include "Common/Thread/Optex.h"

class fn_0045e63a_record;
class fn_005d6617_pointer;

// HYPOTHESIS: a status several threads read; 0x005d6ef7 stores a new value in it.
class fn_005d6ef7_object
{
public:
	void fn_005d6ef7( long value );
	// HYPOTHESIS: reads the status; 0x005d5823 returns it.
	long fn_005d479b();

	char m_00[0x20];
};

// HYPOTHESIS: the library's vector of the campaign records; 0x005d6bd4 inserts one before a position.
class fn_005d6bd4_vector
{
public:
	void fn_005d6bd4( fn_0045e63a_record* where, const fn_0045e63a_record& value );
	fn_0045e63a_record* begin() { return m_first; }
	fn_0045e63a_record* end() { return m_last; }
	void push_back( const fn_0045e63a_record& value ) { fn_005d6bd4( end(), value ); }

	char m_allocator;
	fn_0045e63a_record* m_first;
	fn_0045e63a_record* m_last;
	fn_0045e63a_record* m_end;
};

// HYPOTHESIS: the logon object of WonLogon.cpp, a tOptex first; its members are placed by their
// offsets.
class fn_005d6617_owner : public tOptex
{
public:
	void fn_005d6617( fn_005d6617_pointer request );
	void fn_005d60f0();
	void fn_005d5d88();

	char m_pad[0x4c - sizeof( tOptex )];
	fn_005d6bd4_vector m_4c;
	char m_5c[0x8];
	fn_005d6ef7_object m_64;
	char m_84[0x60];
	fn_005d6ef7_object m_e4;
};

#endif	// fn_005d6617_owner_h
