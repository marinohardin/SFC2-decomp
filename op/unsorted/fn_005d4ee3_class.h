//	fn_005d4ee3_class.h: the object 0x005d5643 creates and returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d4ee3_class_h
#define fn_005d4ee3_class_h 1

#include <string>

class fn_0045e63a_record;
class fn_0046de28_object;
class fn_005d5870_session;
class fn_005d5870_listener;

// HYPOTHESIS: the 0x1b4-byte object 0x005d4ee3 constructs; its name is not settled.
class fn_005d4ee3_class
{
public:
	fn_005d4ee3_class();
	virtual ~fn_005d4ee3_class();

	// HYPOTHESIS: fills the record of the server with that name; its assertion reads
	// "serverInfo != NULL", and the caller at 0x005d795f tests AL.
	bool fn_005d5e44( const std::string& param_1, fn_0045e63a_record* serverInfo );
	// HYPOTHESIS: the result of 0x005d5c03 is only compared with 0.
	int fn_005d5c03();
	// HYPOTHESIS: a jump to 0x005d64f4; 0x0046d9cf passes no argument and ignores any result.
	void fn_005d586b();
	// HYPOTHESIS: 0x0046db64 passes 1 last and ignores any result.
	void fn_005d58ee( const std::string& a1, const std::string& a2, const std::string& a3,
		std::wstring a4, fn_0046de28_object& a5, int a6 );
	// HYPOTHESIS: the return types are the widths 0x0046de82 tests.
	int fn_005d5823();
	bool fn_005d5a6d();
	bool fn_005d5ae0();
	int fn_005d5cbf();
	int fn_005d5d03();
	// HYPOTHESIS: 0x0045f500 keeps its result, an int.
	int fn_005d5a0f();
	// HYPOTHESIS: stops the session and deletes it and its listener.
	void fn_005d5870();

	char field_004[0x1a8];
	// HYPOTHESIS: the two objects 0x005d5870 deletes; their classes are not recovered.
	fn_005d5870_session* field_1ac;
	fn_005d5870_listener* field_1b0;
};

fn_005d4ee3_class *fn_005d5643();

#endif	// fn_005d4ee3_class_h
