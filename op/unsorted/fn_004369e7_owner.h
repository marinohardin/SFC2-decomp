//	fn_004369e7_owner.h: the class of 0x004369dc and 0x004369e7.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004369e7_owner_h
#define fn_004369e7_owner_h 1

// HYPOTHESIS: the class of the object at +0x9c; only its slots 3 and 4 (+0x8, +0xc) are seen.
class fn_004369ef_value
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3( float param_1 );
	virtual void vfunction4( float param_1 );

	char	pad04[0x20];
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004369e7_owner
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual int vfunction10();

	float fn_00436945( float param_1, float param_2 );
	float fn_004369a3( float param_1, float param_2 );
	void fn_004369dc();
	void fn_004369e7();
	void fn_004369ef();

	// HYPOTHESIS: the roles of the members.
	char	pad04[0x34];
	float	field_38;
	float	field_3c;
	char	pad40[0x5c];
	fn_004369ef_value	field_9c;
	int	m_c0;
	bool	field_c4;
};

#endif	// fn_004369e7_owner_h
