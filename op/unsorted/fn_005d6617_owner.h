// fn_005d6617_owner.h: the logon object's members, shared by fn_005D5000.cpp and fn_005D6000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d6617_owner_h
#define fn_005d6617_owner_h 1

#include <string>
#include <vector>

#include "Common/Callback.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"
#include "unsorted/WONAPI__SocketOp.h"

class fn_0045e63a_record;
class fn_005d6617_pointer;
class fn_005d6967_object;
class tHeartbeatTimer;
class tObject_005da4a0;

// HYPOTHESIS: a status several threads read; 0x005d6ef7 stores a new value in it.
class fn_005d6ef7_object : public tInterlockedType< long >
{
public:
	long fn_005d6ef7( long value );
	// HYPOTHESIS: reads the status; 0x005d5823 returns it.
	long fn_005d479b();
};

// HYPOTHESIS: the library's vector of the campaign records; 0x005d6bd4 inserts one before a position.
class fn_005d6bd4_vector
{
public:
	fn_0045e63a_record* fn_005d6bd4( fn_0045e63a_record* where, const fn_0045e63a_record& value );
	fn_0045e63a_record* begin() { return m_first; }
	fn_0045e63a_record* end() { return m_last; }
	void push_back( const fn_0045e63a_record& value ) { fn_005d6bd4( end(), value ); }

	char m_allocator;
	fn_0045e63a_record* m_first;
	fn_0045e63a_record* m_last;
	fn_0045e63a_record* m_end;
};

// HYPOTHESIS: the object 0x005d6353 hands a text to; only its first virtual slot is known.
class fn_005d6353_listener
{
public:
	virtual void vfunction0( const std::string& text ) = 0;
};

// HYPOTHESIS: the logon object of WonLogon.cpp, a tOptex first; its members are placed by their
// offsets.
class fn_005d6617_owner : public tOptex
{
public:
	void fn_005d6617( fn_005d6617_pointer request );
	void fn_005d60f0();
	void fn_005d5d88();
	void fn_005d6353( const std::string& param_1 );
	void fn_005d64f4();
	void fn_005d5870();
	void fn_005d6999( int );
	// HYPOTHESIS: called while m_24 is still an index into m_28; its result, if any, is ignored.
	void fn_005d6258();
	void fn_005d63de();
#if !defined( THREAD_NO_STEPS_OR_STACK_WORK )	// MATCH-ONLY: see Common/Thread/Thread.h
	// HYPOTHESIS: an operation's answer, like the ones below; only its address is taken (0x005d4ee3).
	void fn_005d6173( WONAPI::SmartPtr< WONAPI::AsyncOp > operation );
#endif
	void fn_005d6553( fn_005d6617_pointer operation );
	void fn_005d6872( WONAPI::SmartPtr< fn_005d6967_object > operation );

	char m_pad[0x24 - sizeof( tOptex )];
	// HYPOTHESIS: the index in m_28, the port numbers 0x005d56b0 stores, of the one in use.
	unsigned int m_24;
	std::vector<int> m_28;
	char m_38[0x14];
	fn_005d6bd4_vector m_4c;
	fn_005d6353_listener* m_5c;
	char m_60[0x4];
	fn_005d6ef7_object m_64;
	char m_84[0x20];
	fn_005d6ef7_object m_a4;
	char m_c4[0x20];
	fn_005d6ef7_object m_e4;
	char m_104[0x20];
	fn_005d6ef7_object m_124;
	char m_144[0x20];
	bool m_164;
	bool m_165;
	char m_166[0x1a];
	tObject_005da4a0* m_180;
	std::string m_184;
	std::string m_194;
	char m_1a4[0x8];
	tHeartbeatTimer* m_1ac;
	tCallback<unsigned long>* m_1b0;
};

#endif	// fn_005d6617_owner_h
