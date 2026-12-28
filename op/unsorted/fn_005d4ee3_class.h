//	fn_005d4ee3_class.h: the object 0x005d5643 creates and returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d4ee3_class_h
#define fn_005d4ee3_class_h 1

#include <string>
#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"
#include "unsorted/WONAPI__WONStatus.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00460b73_class.h"
#include "unsorted/fn_005d91cc_object.h"
#include "unsorted/tObject_005d6a66.h"

// Defined in unsorted/fn_0055D000.cpp (0x0055d00d); declared before its first use.
template<> std::wstring& std::wstring::assign( const std::wstring& _X, size_type _P, size_type _M );

class fn_0045e63a_record;
class fn_0046de28_object;
class fn_005d5870_session;
class fn_005d5870_listener;
class fn_005da821_owner;

// HYPOTHESIS: the 0x1b4-byte object 0x005d4ee3 constructs; its name is not settled. It is a
// tOptex first and has no vftable: its destructor, 0x005d5482, stores none and locks the object
// itself. The members are the ones 0x005d5482 destroys, in its order; it leaves the gaps alone.
class fn_005d4ee3_class : public tOptex
{
public:
	fn_005d4ee3_class();
	~fn_005d4ee3_class();

	// HYPOTHESIS: fills the record of the server with that name; its assertion reads
	// "serverInfo != NULL", and the caller at 0x005d795f tests AL.
	bool fn_005d5e44( const std::string& param_1, fn_0045e63a_record* serverInfo );
	// HYPOTHESIS: the result of 0x005d5c03 is only compared with 0.
	int fn_005d5c03();
	// HYPOTHESIS: a jump to 0x005d64f4; 0x0046d9cf passes no argument and ignores any result.
	void fn_005d586b();
	// HYPOTHESIS: the last two arguments are not read; the result is the address of field_084.
	int fn_005d58ee( const std::string& a1, const std::string& a2, const std::string& a3,
		std::wstring a4, fn_0046de28_object& a5, int a6 );
	// HYPOTHESIS: the return types are the widths 0x0046de82 tests.
	int fn_005d5823();
	bool fn_005d5a6d();
	bool fn_005d5ae0();
	int fn_005d5cbf();
	int fn_005d5d03();
	// HYPOTHESIS: 0x0045f500 keeps its result, an int.
	int fn_005d5a0f();
	// HYPOTHESIS: the numbers it puts in field_028 are ports: one configured value, or the default
	// ones. The return types of the two members it calls are not known; it ignores them.
	void fn_005d56b0( bool a1, bool a2 );
	void fn_005d5fb4();
	void fn_005d5d47();
	// HYPOTHESIS: stops the session and deletes it and its listener.
	void fn_005d5870();
	// HYPOTHESIS: deletes field_1a8; the result is the address of field_0c4.
	int fn_005d5984();
	// HYPOTHESIS: 0x0046d4d2 passes no argument and ignores any result.
	void fn_005d5b53();
#if defined( fn_005d4ee3_class_WITH_MESSAGES )
	// MATCH-ONLY: only unsorted/tState_MetaLogon.cpp sets the switch: more declarations swap two
	// register loads in 0x005d6617.
	// HYPOTHESIS: 0x0046e178 compares the result with 100000 and 0; the two texts are the messages of
	// the system and of the game that it shows.
	int fn_005d5c7b();
	std::string fn_005d5ee2();
	std::string fn_005d5f4b();
#endif

	// MATCH-ONLY: unsorted/fn_005D6000.cpp, which sets the switch and uses no member, sees the bytes
	// without their members: more declarations swap two register loads in 0x005d6617.
#if defined( THREAD_NO_STEPS_OR_STACK_WORK )
	char field_014[0x4];
#else
	bool field_014;
	bool field_015;
#endif
	fn_005d91cc_object field_018;
	fn_005d91cc_object field_01c;
	fn_005d91cc_object field_020;
#if defined( THREAD_NO_STEPS_OR_STACK_WORK )
	char field_024[0x4];
#else
	// HYPOTHESIS: the index in field_028. MATCH-ONLY: a union, for 0x005d56b0, which writes it
	// through the array.
	union
	{
		char field_024[0x4];
		unsigned int field_024_index;
	};
#endif
	fn_005717f7_vector field_028;
	std::wstring field_038;
	tObject_005d6a66 field_048;
	fn_00460b73_class field_04c;
	void* field_05c;	// HYPOTHESIS: the listener 0x005d6353 hands a text to
	fn_005d91cc_object field_060;
	tInterlockedScalar< WONAPI::WONStatus > field_064;
	tInterlockedScalar< WONAPI::WONStatus > field_084;
	tInterlockedScalar< WONAPI::WONStatus > field_0a4;
	tInterlockedScalar< WONAPI::WONStatus > field_0c4;
	tInterlockedScalar< WONAPI::WONStatus > field_0e4;
	tInterlockedScalar< WONAPI::WONStatus > field_104;
	tInterlockedScalar< WONAPI::WONStatus > field_124;
	tInterlockedScalar< WONAPI::WONStatus > field_144;
#if defined( THREAD_NO_STEPS_OR_STACK_WORK )
	char field_164[0x4];
#else
	bool field_164;
	bool field_165;
	bool field_166;
#endif
	fn_005d91cc_object field_168;
	fn_005d91cc_object field_16c;
	std::string field_170;
	void* field_180;	// HYPOTHESIS: the patch object 0x005d63de makes
	std::string field_184;
	std::string field_194;
	tObject_005d6a66 field_1a4;
	fn_005da821_owner* field_1a8;
	// HYPOTHESIS: the two objects 0x005d5870 deletes; their classes are not recovered.
	fn_005d5870_session* field_1ac;
	fn_005d5870_listener* field_1b0;
};

typedef char fn_005d4ee3_class_size_check[ sizeof( fn_005d4ee3_class ) == 0x1b4 ? 1 : -1 ];

fn_005d4ee3_class *fn_005d5643();

#endif	// fn_005d4ee3_class_h
