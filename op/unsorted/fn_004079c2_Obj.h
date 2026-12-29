#ifndef FN_004079C2_OBJ_H
#define FN_004079C2_OBJ_H

class tSFCStream;

// HYPOTHESIS: a record of a count, two numbers and a number of shots; its class is unknown.
class fn_004079c2_Obj
{
public:
	long field_00;
	long field_04;
	long field_08;
	char field_0c;
	void fn_004079c2(tSFCStream &s, unsigned char mode);
};

#endif
