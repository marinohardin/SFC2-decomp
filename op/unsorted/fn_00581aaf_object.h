//	fn_00581aaf_object.h: the placeholder class of 0x00581aaf, shared by unsorted/fn_00581AAF.cpp
//	and the mission server's choose mission procedure, which calls it on tTaskPrepareMatchedMission.

#if !defined( fn_00581aaf_object_h )
#define fn_00581aaf_object_h

// HYPOTHESIS: the owner is unknown; it calls two functions on its own address. The symbol table
// labels both as tID's destructor, but that symbol is 0x006fa430, so they keep their addresses.
class fn_00581aaf_object
{
public:
	void fn_00581aaf();
	void fn_00581eb2();
	void fn_00582480();
};

#endif
