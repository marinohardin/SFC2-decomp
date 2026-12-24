//	fn_00531079_owner.h: the owner of 0x00531079 to 0x00531342, shared with the unit of 0x0052c900.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_00531079_owner_h
#define fn_00531079_owner_h 1

// HYPOTHESIS: an interface known only by the two slots called here.
class fn_00531079_target
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5(int, int, int, int);
	virtual void v6(int);
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12(int, int);
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18(int);
	virtual void v19(int);
};

// HYPOTHESIS: an owner whose first member points at that interface; the class is unknown.
class fn_00531079_owner
{
public:
	void fn_00531079();
	void fn_00531088();
	void fn_0053108f(int a1, int a2, int a3, int a4);
	void fn_005310a9(int a1);
	void fn_00531322(int a1, int a2);
	void fn_00531334(int a1);
	void fn_00531342(int a1);

	fn_00531079_target*	m_0;
};

#endif // fn_00531079_owner_h
