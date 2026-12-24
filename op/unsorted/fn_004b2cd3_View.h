//	fn_004b2cd3_View.h: the view projection 0x004b2cd3 sets up.
// Evidence:  calls (original name and file unknown); 0x004b97cc calls it on tState_Tactical+0x200

#ifndef fn_004b2cd3_View_h
#define fn_004b2cd3_View_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a view projection; the owning class is not identified yet. Only the members
// this function writes are placed.
class fn_004b2cd3_View
{
public:
	void fn_004b2cd3(float fov, float distance, float width, float height);
	// HYPOTHESIS: the parameter types; 0x004bc55a passes the camera's target and its matrix.
	void fn_004b2d5c(tPoint3 *point, tMatrix *matrix);
	bool fn_004b2eb9(int sx, int sy, tPoint2 *out);

	float m00;
	float m04;
	float m08;
	tPoint3 m0c;
	tPoint3 m18;
	tPoint3 m24;
	float m30;
	float m34;
	float m38;
	float m3c;
};

#endif	// fn_004b2cd3_View_h
