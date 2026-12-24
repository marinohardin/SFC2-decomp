//	fn_004d35bf_object.h: the object 0x004cb4f8 finds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004d35bf_object_h
#define fn_004d35bf_object_h 1

// HYPOTHESIS: the object found by 0x004cb4f8 is deleted through its virtual destructor
// (slot 0 called with 1); the class is not recovered yet.
class fn_004d35bf_object
{
public:
	virtual ~fn_004d35bf_object();
};

#endif	// fn_004d35bf_object_h
