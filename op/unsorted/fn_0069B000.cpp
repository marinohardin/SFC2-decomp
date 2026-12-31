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

// STARFLEETOP 0x00c69ff4; name and type from the SDK library's symbols.
extern void (*BestMult)(float *, float *, float *);

// FUNCTION: STARFLEETOP 0x0069b450
void tMatrix::mMult(const tMatrix &b)
{
	if (!BestMult)
	{
		const int kind = f3x4 * 2 + b.f3x4;
		float x, y, z, w;

		// MATCH-ONLY: in the rows with w, the parentheses in columns 1, 2 and 3 give the original's
		// order of the additions; with a plain sum of four the compiler puts w elsewhere.

		if (kind == 3)
		{
			x = fM[0][0];	y = fM[0][1];	z = fM[0][2];
			fM[0][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0];
			fM[0][1] = x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1];
			fM[0][2] = x * b.fM[0][2] + y * b.fM[1][2] + z * b.fM[2][2];
			fM[0][3] += x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3];
			x = fM[1][0];	y = fM[1][1];	z = fM[1][2];
			fM[1][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0];
			fM[1][1] = x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1];
			fM[1][2] = x * b.fM[0][2] + y * b.fM[1][2] + z * b.fM[2][2];
			fM[1][3] += x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3];
			x = fM[2][0];	y = fM[2][1];	z = fM[2][2];
			fM[2][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0];
			fM[2][1] = x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1];
			fM[2][2] = x * b.fM[0][2] + y * b.fM[1][2] + z * b.fM[2][2];
			fM[2][3] += x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3];
		}
		else if (kind == 2)
		{
			x = fM[0][0];	y = fM[0][1];	z = fM[0][2];	w = fM[0][3];
			fM[0][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0] + w * b.fM[3][0];
			fM[0][1] = w * b.fM[3][1] + (x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1]);
			fM[0][2] = x * b.fM[0][2] + (w * b.fM[3][2] + (y * b.fM[1][2] + z * b.fM[2][2]));
			fM[0][3] = w * b.fM[3][3] + (x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3]);
			x = fM[1][0];	y = fM[1][1];	z = fM[1][2];	w = fM[1][3];
			fM[1][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0] + w * b.fM[3][0];
			fM[1][1] = w * b.fM[3][1] + (x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1]);
			fM[1][2] = x * b.fM[0][2] + (w * b.fM[3][2] + (y * b.fM[1][2] + z * b.fM[2][2]));
			fM[1][3] = w * b.fM[3][3] + (x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3]);
			x = fM[2][0];	y = fM[2][1];	z = fM[2][2];	w = fM[2][3];
			fM[2][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0] + w * b.fM[3][0];
			fM[2][1] = w * b.fM[3][1] + (x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1]);
			fM[2][2] = x * b.fM[0][2] + (w * b.fM[3][2] + (y * b.fM[1][2] + z * b.fM[2][2]));
			fM[2][3] = w * b.fM[3][3] + (x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3]);
			fM[3][0] = b.fM[3][0];
			fM[3][1] = b.fM[3][1];
			fM[3][2] = b.fM[3][2];
			// MATCH-ONLY: the original loads the last element, clears f3x4, then stores the element.
			// A float local goes through the FPU, so it is carried as an int.
			const int last = *(const int *)&b.fM[3][3];
			f3x4 = kFalse;
			*(int *)&fM[3][3] = last;
		}
		else if (kind == 1)
		{
			x = fM[0][0];	y = fM[0][1];	z = fM[0][2];
			fM[0][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0];
			fM[0][1] = x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1];
			fM[0][2] = x * b.fM[0][2] + y * b.fM[1][2] + z * b.fM[2][2];
			fM[0][3] += x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3];
			x = fM[1][0];	y = fM[1][1];	z = fM[1][2];
			fM[1][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0];
			fM[1][1] = x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1];
			fM[1][2] = x * b.fM[0][2] + y * b.fM[1][2] + z * b.fM[2][2];
			fM[1][3] += x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3];
			x = fM[2][0];	y = fM[2][1];	z = fM[2][2];
			fM[2][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0];
			fM[2][1] = x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1];
			fM[2][2] = x * b.fM[0][2] + y * b.fM[1][2] + z * b.fM[2][2];
			fM[2][3] += x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3];
			x = fM[3][0];	y = fM[3][1];	z = fM[3][2];
			fM[3][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0];
			fM[3][1] = x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1];
			fM[3][2] = x * b.fM[0][2] + y * b.fM[1][2] + z * b.fM[2][2];
			fM[3][3] += x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3];
		}
		else
		{
			x = fM[0][0];	y = fM[0][1];	z = fM[0][2];	w = fM[0][3];
			fM[0][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0] + w * b.fM[3][0];
			fM[0][1] = w * b.fM[3][1] + (x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1]);
			fM[0][2] = x * b.fM[0][2] + (w * b.fM[3][2] + (y * b.fM[1][2] + z * b.fM[2][2]));
			fM[0][3] = w * b.fM[3][3] + (x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3]);
			x = fM[1][0];	y = fM[1][1];	z = fM[1][2];	w = fM[1][3];
			fM[1][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0] + w * b.fM[3][0];
			fM[1][1] = w * b.fM[3][1] + (x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1]);
			fM[1][2] = x * b.fM[0][2] + (w * b.fM[3][2] + (y * b.fM[1][2] + z * b.fM[2][2]));
			fM[1][3] = w * b.fM[3][3] + (x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3]);
			x = fM[2][0];	y = fM[2][1];	z = fM[2][2];	w = fM[2][3];
			fM[2][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0] + w * b.fM[3][0];
			fM[2][1] = w * b.fM[3][1] + (x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1]);
			fM[2][2] = x * b.fM[0][2] + (w * b.fM[3][2] + (y * b.fM[1][2] + z * b.fM[2][2]));
			fM[2][3] = w * b.fM[3][3] + (x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3]);
			x = fM[3][0];	y = fM[3][1];	z = fM[3][2];	w = fM[3][3];
			fM[3][0] = x * b.fM[0][0] + y * b.fM[1][0] + z * b.fM[2][0] + w * b.fM[3][0];
			fM[3][1] = w * b.fM[3][1] + (x * b.fM[0][1] + y * b.fM[1][1] + z * b.fM[2][1]);
			fM[3][2] = x * b.fM[0][2] + (w * b.fM[3][2] + (y * b.fM[1][2] + z * b.fM[2][2]));
			fM[3][3] = w * b.fM[3][3] + (x * b.fM[0][3] + y * b.fM[1][3] + z * b.fM[2][3]);
		}
		fIdentity = kFalse;
	}
	else
	{
		BestMult((float *)this, (float *)&b, (float *)this);
	}
}

// FUNCTION: STARFLEETOP 0x0069baf0
void tMatrix::mMult(tMatrix &a, const tMatrix &b) const
{
	if (!BestMult)
	{
		const int kind = f3x4 * 2 + b.f3x4;

		if (kind == 3)
		{
			a.fM[0][0] = fM[0][0] * b.fM[0][0] + fM[0][1] * b.fM[1][0] + fM[0][2] * b.fM[2][0];
			a.fM[0][1] = fM[0][0] * b.fM[0][1] + fM[0][1] * b.fM[1][1] + fM[0][2] * b.fM[2][1];
			a.fM[0][2] = fM[0][0] * b.fM[0][2] + fM[0][1] * b.fM[1][2] + fM[0][2] * b.fM[2][2];
			a.fM[0][3] = fM[0][0] * b.fM[0][3] + fM[0][1] * b.fM[1][3] + fM[0][2] * b.fM[2][3];
			a.fM[1][0] = fM[1][0] * b.fM[0][0] + fM[1][1] * b.fM[1][0] + fM[1][2] * b.fM[2][0];
			a.fM[1][1] = fM[1][0] * b.fM[0][1] + fM[1][1] * b.fM[1][1] + fM[1][2] * b.fM[2][1];
			a.fM[1][2] = fM[1][0] * b.fM[0][2] + fM[1][1] * b.fM[1][2] + fM[1][2] * b.fM[2][2];
			a.fM[1][3] = fM[1][0] * b.fM[0][3] + fM[1][1] * b.fM[1][3] + fM[1][2] * b.fM[2][3];
			a.fM[2][0] = fM[2][0] * b.fM[0][0] + fM[2][1] * b.fM[1][0] + fM[2][2] * b.fM[2][0];
			a.fM[2][1] = fM[2][0] * b.fM[0][1] + fM[2][1] * b.fM[1][1] + fM[2][2] * b.fM[2][1];
			a.fM[2][2] = fM[2][0] * b.fM[0][2] + fM[2][1] * b.fM[1][2] + fM[2][2] * b.fM[2][2];
			a.fM[2][3] = fM[2][0] * b.fM[0][3] + fM[2][1] * b.fM[1][3] + fM[2][2] * b.fM[2][3];
			a.fM[0][3] += fM[0][3];
			a.fM[1][3] += fM[1][3];
			a.fM[2][3] += fM[2][3];
			a.f3x4 = kTrue;
		}
		else if (kind == 2)
		{
			a.fM[0][0] = fM[0][0] * b.fM[0][0] + fM[0][1] * b.fM[1][0] + fM[0][2] * b.fM[2][0];
			a.fM[0][1] = fM[0][0] * b.fM[0][1] + fM[0][1] * b.fM[1][1] + fM[0][2] * b.fM[2][1];
			a.fM[0][2] = fM[0][0] * b.fM[0][2] + fM[0][1] * b.fM[1][2] + fM[0][2] * b.fM[2][2];
			a.fM[0][3] = fM[0][0] * b.fM[0][3] + fM[0][1] * b.fM[1][3] + fM[0][2] * b.fM[2][3];
			a.fM[1][0] = fM[1][0] * b.fM[0][0] + fM[1][1] * b.fM[1][0] + fM[1][2] * b.fM[2][0];
			a.fM[1][1] = fM[1][0] * b.fM[0][1] + fM[1][1] * b.fM[1][1] + fM[1][2] * b.fM[2][1];
			a.fM[1][2] = fM[1][0] * b.fM[0][2] + fM[1][1] * b.fM[1][2] + fM[1][2] * b.fM[2][2];
			a.fM[1][3] = fM[1][0] * b.fM[0][3] + fM[1][1] * b.fM[1][3] + fM[1][2] * b.fM[2][3];
			a.fM[2][0] = fM[2][0] * b.fM[0][0] + fM[2][1] * b.fM[1][0] + fM[2][2] * b.fM[2][0];
			a.fM[2][1] = fM[2][0] * b.fM[0][1] + fM[2][1] * b.fM[1][1] + fM[2][2] * b.fM[2][1];
			a.fM[2][2] = fM[2][0] * b.fM[0][2] + fM[2][1] * b.fM[1][2] + fM[2][2] * b.fM[2][2];
			a.fM[2][3] = fM[2][0] * b.fM[0][3] + fM[2][1] * b.fM[1][3] + fM[2][2] * b.fM[2][3];
			a.fM[0][0] += fM[0][3] * b.fM[3][0];
			a.fM[0][1] += fM[0][3] * b.fM[3][1];
			a.fM[0][2] += fM[0][3] * b.fM[3][2];
			a.fM[0][3] += fM[0][3] * b.fM[3][3];
			a.fM[1][0] += fM[1][3] * b.fM[3][0];
			a.fM[1][1] += fM[1][3] * b.fM[3][1];
			a.fM[1][2] += fM[1][3] * b.fM[3][2];
			a.fM[1][3] += fM[1][3] * b.fM[3][3];
			a.fM[2][0] += fM[2][3] * b.fM[3][0];
			a.fM[2][1] += fM[2][3] * b.fM[3][1];
			a.fM[2][2] += fM[2][3] * b.fM[3][2];
			a.fM[2][3] += fM[2][3] * b.fM[3][3];
			a.fM[3][0] = b.fM[3][0];
			a.fM[3][1] = b.fM[3][1];
			a.fM[3][2] = b.fM[3][2];
			a.fM[3][3] = b.fM[3][3];
			a.f3x4 = kFalse;
		}
		else if (kind == 1)
		{
			a.fM[0][0] = fM[0][0] * b.fM[0][0] + fM[0][1] * b.fM[1][0] + fM[0][2] * b.fM[2][0];
			a.fM[0][1] = fM[0][0] * b.fM[0][1] + fM[0][1] * b.fM[1][1] + fM[0][2] * b.fM[2][1];
			a.fM[0][2] = fM[0][0] * b.fM[0][2] + fM[0][1] * b.fM[1][2] + fM[0][2] * b.fM[2][2];
			a.fM[0][3] = fM[0][0] * b.fM[0][3] + fM[0][1] * b.fM[1][3] + fM[0][2] * b.fM[2][3];
			a.fM[1][0] = fM[1][0] * b.fM[0][0] + fM[1][1] * b.fM[1][0] + fM[1][2] * b.fM[2][0];
			a.fM[1][1] = fM[1][0] * b.fM[0][1] + fM[1][1] * b.fM[1][1] + fM[1][2] * b.fM[2][1];
			a.fM[1][2] = fM[1][0] * b.fM[0][2] + fM[1][1] * b.fM[1][2] + fM[1][2] * b.fM[2][2];
			a.fM[1][3] = fM[1][0] * b.fM[0][3] + fM[1][1] * b.fM[1][3] + fM[1][2] * b.fM[2][3];
			a.fM[2][0] = fM[2][0] * b.fM[0][0] + fM[2][1] * b.fM[1][0] + fM[2][2] * b.fM[2][0];
			a.fM[2][1] = fM[2][0] * b.fM[0][1] + fM[2][1] * b.fM[1][1] + fM[2][2] * b.fM[2][1];
			a.fM[2][2] = fM[2][0] * b.fM[0][2] + fM[2][1] * b.fM[1][2] + fM[2][2] * b.fM[2][2];
			a.fM[2][3] = fM[2][0] * b.fM[0][3] + fM[2][1] * b.fM[1][3] + fM[2][2] * b.fM[2][3];
			a.fM[3][0] = fM[3][0] * b.fM[0][0] + fM[3][1] * b.fM[1][0] + fM[3][2] * b.fM[2][0];
			a.fM[3][1] = fM[3][0] * b.fM[0][1] + fM[3][1] * b.fM[1][1] + fM[3][2] * b.fM[2][1];
			a.fM[3][2] = fM[3][0] * b.fM[0][2] + fM[3][1] * b.fM[1][2] + fM[3][2] * b.fM[2][2];
			a.fM[3][3] = fM[3][0] * b.fM[0][3] + fM[3][1] * b.fM[1][3] + fM[3][2] * b.fM[2][3] + fM[3][3];
			a.fM[0][3] += fM[0][3];
			a.fM[1][3] += fM[1][3];
			a.fM[2][3] += fM[2][3];
			a.f3x4 = kFalse;
		}
		else
		{
			a.fM[0][0] = fM[0][0] * b.fM[0][0] + fM[0][1] * b.fM[1][0] + fM[0][2] * b.fM[2][0] + fM[0][3] * b.fM[3][0];
			a.fM[0][1] = fM[0][0] * b.fM[0][1] + fM[0][1] * b.fM[1][1] + fM[0][2] * b.fM[2][1] + fM[0][3] * b.fM[3][1];
			a.fM[0][2] = fM[0][0] * b.fM[0][2] + fM[0][1] * b.fM[1][2] + fM[0][2] * b.fM[2][2] + fM[0][3] * b.fM[3][2];
			a.fM[0][3] = fM[0][0] * b.fM[0][3] + fM[0][1] * b.fM[1][3] + fM[0][2] * b.fM[2][3] + fM[0][3] * b.fM[3][3];
			a.fM[1][0] = fM[1][0] * b.fM[0][0] + fM[1][1] * b.fM[1][0] + fM[1][2] * b.fM[2][0] + fM[1][3] * b.fM[3][0];
			a.fM[1][1] = fM[1][0] * b.fM[0][1] + fM[1][1] * b.fM[1][1] + fM[1][2] * b.fM[2][1] + fM[1][3] * b.fM[3][1];
			a.fM[1][2] = fM[1][0] * b.fM[0][2] + fM[1][1] * b.fM[1][2] + fM[1][2] * b.fM[2][2] + fM[1][3] * b.fM[3][2];
			a.fM[1][3] = fM[1][0] * b.fM[0][3] + fM[1][1] * b.fM[1][3] + fM[1][2] * b.fM[2][3] + fM[1][3] * b.fM[3][3];
			a.fM[2][0] = fM[2][0] * b.fM[0][0] + fM[2][1] * b.fM[1][0] + fM[2][2] * b.fM[2][0] + fM[2][3] * b.fM[3][0];
			a.fM[2][1] = fM[2][0] * b.fM[0][1] + fM[2][1] * b.fM[1][1] + fM[2][2] * b.fM[2][1] + fM[2][3] * b.fM[3][1];
			a.fM[2][2] = fM[2][0] * b.fM[0][2] + fM[2][1] * b.fM[1][2] + fM[2][2] * b.fM[2][2] + fM[2][3] * b.fM[3][2];
			a.fM[2][3] = fM[2][0] * b.fM[0][3] + fM[2][1] * b.fM[1][3] + fM[2][2] * b.fM[2][3] + fM[2][3] * b.fM[3][3];
			a.fM[3][0] = fM[3][0] * b.fM[0][0] + fM[3][1] * b.fM[1][0] + fM[3][2] * b.fM[2][0] + fM[3][3] * b.fM[3][0];
			a.fM[3][1] = fM[3][0] * b.fM[0][1] + fM[3][1] * b.fM[1][1] + fM[3][2] * b.fM[2][1] + fM[3][3] * b.fM[3][1];
			a.fM[3][2] = fM[3][0] * b.fM[0][2] + fM[3][1] * b.fM[1][2] + fM[3][2] * b.fM[2][2] + fM[3][3] * b.fM[3][2];
			a.fM[3][3] = fM[3][0] * b.fM[0][3] + fM[3][1] * b.fM[1][3] + fM[3][2] * b.fM[2][3] + fM[3][3] * b.fM[3][3];
			a.f3x4 = kFalse;
		}
		a.fIdentity = kFalse;
	}
	else
	{
		BestMult((float *)this, (float *)&b, (float *)&a);
	}
}

extern "C" void M3DK6_Mat4Mul4x4_4x4( const float *a, const float *b, float *result );	// 0x0062accc

// FUNCTION: STARFLEETOP 0x0069c230
void ThreeDMult( float *a, float *b, float *result )
{
	M3DK6_Mat4Mul4x4_4x4( a, b, result );
}
