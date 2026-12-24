//	fn_00487f9d_owner.h: the view of a supply dock ship page that 0x00487f9d is written on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00487f9d_owner_h
#define fn_00487f9d_owner_h 1

// HYPOTHESIS: the owner is unknown; the shape is the only evidence: a table of 0x15c-based
// pointers indexed by the field at +0x224, whose selected entry gets a virtual call.
class fn_00487f9d_target
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual int v6( int a );
};

class fn_00487f9d_owner
{
public:
	int fn_00487f9d( int a );

	char	pad00[0x15c];
	fn_00487f9d_target*	fTable[ 0x20 ];
	char	pad_1dc[0x224 - 0x15c - 0x80];
	int	fIndex;
};

#endif	// fn_00487f9d_owner_h
