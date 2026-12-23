//	Vector and point functions at 0x0069b000; the original file name is unknown.
// Evidence:  page (functions with no unit or class evidence, by 4 KB page)
// Profile:   sdk-release (harness/units.json)

#define tvectormath_all_members
#include <stdlib.h>
#include "Tiger/tvectormath.h"

// FUNCTION: STARFLEETOP 0x0069b0e0
float frand()
{
	// HYPOTHESIS: the seed starts at 1, as the C runtime's does.
	static long holdrand = 1L;

	return((float)(((holdrand = holdrand * 214013L + 2531011L) >> 16) & 0x7fff) * (1.0f / RAND_MAX));
}

// FUNCTION: STARFLEETOP 0x0069b120
tPoint3 tPoint3::operator+(const tPoint3 &a) const
{
	tPoint3 r(x + a.x, y + a.y, z + a.z);
	return(r);
}

// FUNCTION: STARFLEETOP 0x0069b160
tPoint3 &tPoint3::operator+=(const tPoint3 &a)
{
	x += a.x;
	y += a.y;
	z += a.z;
	return(*this);
}

// FUNCTION: STARFLEETOP 0x0069b190
tPoint3 tPoint3::operator-(const tPoint3 &a) const
{
	tPoint3 r(x - a.x, y - a.y, z - a.z);
	return(r);
}

// FUNCTION: STARFLEETOP 0x0069b1d0
tPoint3 &tPoint3::operator-=(const tPoint3 &a)
{
	x -= a.x;
	y -= a.y;
	z -= a.z;
	return(*this);
}

// FUNCTION: STARFLEETOP 0x0069b200
tPoint3 tPoint3::operator%(const tPoint3 &a) const
{
	tPoint3 r(y * a.z - a.y * z, z * a.x - x * a.z, x * a.y - y * a.x);
	return(r);
}

// FUNCTION: STARFLEETOP 0x0069b250
float tPoint3::operator*(const tPoint3 &a) const
{
	return(x * a.x + y * a.y + z * a.z);
}

// FUNCTION: STARFLEETOP 0x0069b270
tPoint3 tPoint3::operator*(const float d) const
{
	tPoint3 r(x * d, y * d, z * d);
	return(r);
}

// FUNCTION: STARFLEETOP 0x0069b2b0
tPoint3 &tPoint3::operator*=(const float d)
{
	x *= d;
	y *= d;
	z *= d;
	return(*this);
}

// FUNCTION: STARFLEETOP 0x0069b2e0
tPoint3 tPoint3::operator/(const float d) const
{
	tPoint3 r(x / d, y / d, z / d);
	return(r);
}

// FUNCTION: STARFLEETOP 0x0069b320
tPoint3 &tPoint3::operator/=(const float d)
{
	x /= d;
	y /= d;
	z /= d;
	return(*this);
}

// FUNCTION: STARFLEETOP 0x0069b350
unsigned char tPoint3::operator!=(const tPoint3 &a) const
{
	return(x != a.x || y != a.y || z != a.z);
}

// STARFLEETOP 0x00c74008; name and type from the SDK library's symbols.
extern void (*BestSqrt)(float, float &);

// FUNCTION: STARFLEETOP 0x0069b390
float tPoint3::mLength(void) const
{
	float length;

	BestSqrt(x * x + y * y + z * z, length);
	return(length);
}

// FUNCTION: STARFLEETOP 0x0069b3d0
iTruth tPoint3::mNormalize(void)
{
	float length;

	BestSqrt(x * x + y * y + z * z, length);
	if (length >= 1e-07f)
	{
		x /= length;
		y /= length;
		z /= length;
		return(kTrue);
	}
	x = y = z = 0.0f;
	return(kFalse);
}
