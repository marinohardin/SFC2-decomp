//	fn_006d0780_owner.h: shared by fn_006D0000.cpp and fn_006E7000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d0780_owner_h
#define fn_006d0780_owner_h 1

class fn_0046de63_object;

// HYPOTHESIS: the owner is unknown; only these two members are read or written.
class fn_006d0780_owner
{
public:
	void fn_006d0780( fn_0046de63_object* object, long value );

	char field_00[ 0x90 ];
	fn_0046de63_object* field_90;
	long field_94;
};

#endif
