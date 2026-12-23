//	fn_004255b5_class.h: the class of the object at 0x008f5170, which keeps entities by map cell.
// Evidence:  calls (original name and file unknown); unsorted/fn_00425000.cpp defines the methods

#ifndef fn_004255b5_class_h
#define fn_004255b5_class_h 1

#include "Tiger/tvectormath.h"

class tEntity;
struct fn_004255b5_vector;
struct fn_00412f08_point;
struct fn_00425d5f_words;

struct fn_004255b5_class
{
	fn_004255b5_vector* fn_004255b5(float x, float y, int unused, float r);
	void fn_004259bd(float x, float y, unsigned int* col, unsigned int* row);
	void fn_004256b1(unsigned int col, unsigned int row, fn_00412f08_point p, float r);
	void fn_0042574b(int unused0, int unused1, float x, float y, float r, unsigned int* col0, unsigned int* col1, unsigned int* row0, unsigned int* row1);
	void fn_004257b4(tEntity* pEntity);
	void fn_00425824(tEntity* pEntity, int value);
	void fn_00425928(tPoint3 aPoint, float aRadius, tEntity* pEntity, int kind, int value);
	char fn_00425a18(tEntity* a, tEntity* b, char c);
	// HYPOTHESIS: the callee at 0x00425aad takes the callback at 0x004260fa, both positions and both entities.
	char fn_00425aad(void (*callback)(), tPoint3 a, tPoint3 b, tEntity* pA, tEntity* pB, int flag);
	char fn_00425d5f(char (__fastcall *callback)(tEntity*), int col, int row, tPoint3 a, tPoint3 b, float r, fn_00425d5f_words c, tEntity* pA, tEntity* pB);
	char fn_00425def(tEntity* e, tPoint3 a, tPoint3 b, float r, fn_00425d5f_words c);
};

#endif // fn_004255b5_class_h
