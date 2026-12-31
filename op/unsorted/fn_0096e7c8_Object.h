//	fn_0096e7c8_Object.h: the global object at 0x0096e7c8 that takes the AI calculations' results.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0096e7c8_Object_h
#define fn_0096e7c8_Object_h 1

class tCalculationData;

// HYPOTHESIS: a global object at 0x0096e7c8 updated through 0x0051d7cf.
class fn_0096e7c8_Object {
public:
	fn_0096e7c8_Object();
	void fn_0051d7cf();
	// HYPOTHESIS: false while the object cannot take the result yet (0x00521149 then calls it
	// again); the types of the first three parameters are not recovered.
	bool fn_0051d75c(char param_1, long param_2, long param_3, tCalculationData* param_4);
};

extern fn_0096e7c8_Object g_0096e7c8;

#endif // fn_0096e7c8_Object_h
