#ifndef fn_004bcfd3_class_h
#define fn_004bcfd3_class_h 1

class tMessageDialog;

// HYPOTHESIS: the object 0x004bcfd3 returns; 0x20 bytes, built by 0x004bd03d.
class fn_004bcfd3_class
{
public:
	fn_004bcfd3_class();
	// HYPOTHESIS: 0x004bd1d1 is not expanded in 0x004bcfd3, so the class has one of its own.
	~fn_004bcfd3_class();
	void fn_004bd0e5( tMessageDialog* param_1 );
	void fn_004bd135( tMessageDialog* param_1 );

	char field_00[0x20];
};

#endif	// fn_004bcfd3_class_h
