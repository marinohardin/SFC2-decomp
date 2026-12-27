//	fn_006e7f40_object.h: the counted pointer of fn_006D0000.cpp and fn_006D1000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e7f40_object_h
#define fn_006e7f40_object_h 1

// HYPOTHESIS: a counted pointer's assignment from a plain pointer, shared by the linker between
// the types it points at.
class fn_006e7f40_object
{
public:
	void fn_006e7f40( void* object );

	void* m_00;
};

#endif
