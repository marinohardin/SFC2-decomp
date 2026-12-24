//	fn_00426e9b_Class.h: the class of 0x00426e9b (fn_00426000.cpp defines it).
// Evidence:  calls (original name and file unknown)

#ifndef fn_00426e9b_Class_h
#define fn_00426e9b_Class_h 1

class fn_00426988_Class;

// HYPOTHESIS: the class of 0x00426e9b is unknown; 0x00426ec0 and 0x00426ed2 are its members.
class fn_00426e9b_Class
{
public:
	fn_00426e9b_Class* fn_00426e9b();
	void fn_00426ec0();
	void fn_00426ecd();	// HYPOTHESIS: 0x00458928 calls it before freeing the object
	void fn_00426ed2();
	void fn_00426ee2();
	void fn_00426ef0();

	int m00[20];
	char m50;
	char pad51[3];
	fn_00426988_Class* m54[20];
};

#endif	// fn_00426e9b_Class_h
