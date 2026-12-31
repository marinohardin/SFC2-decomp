//	fn_00531079_target.h: the interface 0x00531079 and its neighbours call.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00531079_target_h
#define fn_00531079_target_h 1

struct fn_0052ea12_arg;
struct tShipSystemsInfo;
// HYPOTHESIS: the interface a script library's "ScriptEntry" returns, known only by the slots
// 0x0052e41e and the wrappers at 0x00531079 call. Slots 13 to 17 take the callbacks 0x0052e41e
// hands over; only the arguments of 13's (0x0052ecf4), 14's (0x0052ea12), 15's (0x0053080e) are known.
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
	virtual void *v10();
	virtual bool v11(float);
	virtual void v12(int, int);
	virtual void v13(void (__stdcall *)(tShipSystemsInfo *));
	virtual void v14(void (__stdcall *)(fn_0052ea12_arg *));
	virtual void v15(void (__stdcall *)(int, const char *, int, int));
	virtual void v16(void (*)());
	virtual void v17(void (*)());
	virtual void v18(int);
	virtual void v19(int);
};

#endif	// fn_00531079_target_h
