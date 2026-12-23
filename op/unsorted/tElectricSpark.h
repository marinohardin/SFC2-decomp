//	tElectricSpark.h: tElectricSpark, one spark drawn as a strip of points.
// Evidence:  class (RTTI; original file unknown)

#ifndef tElectricSpark_h
#define tElectricSpark_h 1

#include "Tiger/tvectormath.h"

class fn_0040ca18_viewer;

class tElectricSpark
{
public:
	tElectricSpark();
	virtual ~tElectricSpark();
	// HYPOTHESIS: a viewer, the camera matrix and the spark's world matrix.
	virtual void vfunction2(fn_0040ca18_viewer *param_1, const tMatrix *param_2, const tMatrix &param_3);
	// HYPOTHESIS: the spark's start and end points, passed by value.
	virtual void vfunction3(tPoint3 param_1, tPoint3 param_2);

	float m04;
	int m08;
	int m0c;
	tPoint3 m10;
	tPoint3 m1c;
	tPoint3 m28;
};

#endif // tElectricSpark_h
