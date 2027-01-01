// Unit:      unsorted/fn_0069C000.cpp
// Functions: 0x0069c250 to 0x0069cfaa in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tvectormath_all_members
#include "Tiger/tvectormath.h"
#include <math.h>
#include <stdio.h>
#include <windows.h>
#include <d3d.h>

// MATCH-ONLY: inline, as the original's compiler expanded it in kIdentityMtx's initializer
// (0x0069ccf0) and still emitted it here; without it ours calls it there. fn_emit_0069c250 at the
// end of the file makes this unit emit it.
// FUNCTION: STARFLEETOP 0x0069c250
inline void tMatrix::mIdentity(void)
{
	fM[0][0] = 1.0f;	fM[0][1] = 0.0f;	fM[0][2] = 0.0f;	fM[0][3] = 0.0f;
	fM[1][0] = 0.0f;	fM[1][1] = 1.0f;	fM[1][2] = 0.0f;	fM[1][3] = 0.0f;
	fM[2][0] = 0.0f;	fM[2][1] = 0.0f;	fM[2][2] = 1.0f;	fM[2][3] = 0.0f;
	fM[3][0] = 0.0f;	fM[3][1] = 0.0f;	fM[3][2] = 0.0f;	fM[3][3] = 1.0f;
	fIdentity = kTrue;
}

// FUNCTION: STARFLEETOP 0x0069c290
void tMatrix::mRotX(const tAngle angle)
{
	const float c = Cosine(angle);
	const float s = Sine(angle);

	if (fIdentity)
	{
		fM[1][1] = fM[2][2] = c;
		fM[2][1] = s;
		fM[1][2] = -s;
	}
	else
	{
		float t;
		t = fM[0][1];	fM[0][1] = t * c + s * fM[0][2];	fM[0][2] = c * fM[0][2] - t * s;
		t = fM[1][1];	fM[1][1] = t * c + s * fM[1][2];	fM[1][2] = c * fM[1][2] - t * s;
		t = fM[2][1];	fM[2][1] = t * c + s * fM[2][2];	fM[2][2] = c * fM[2][2] - t * s;
		if (!f3x4)
		{
			t = fM[3][1];	fM[3][1] = t * c + s * fM[3][2];	fM[3][2] = c * fM[3][2] - t * s;
		}
	}
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c370
void tMatrix::mRotXRadians(const float radians)
{
	const float c = (float)cos(radians);
	const float s = (float)sin(radians);

	if (fIdentity)
	{
		fM[1][1] = fM[2][2] = c;
		fM[2][1] = s;
		fM[1][2] = -s;
	}
	else
	{
		float t;
		t = fM[0][1];	fM[0][1] = t * c + s * fM[0][2];	fM[0][2] = c * fM[0][2] - t * s;
		t = fM[1][1];	fM[1][1] = t * c + s * fM[1][2];	fM[1][2] = c * fM[1][2] - t * s;
		t = fM[2][1];	fM[2][1] = t * c + s * fM[2][2];	fM[2][2] = c * fM[2][2] - t * s;
		if (!f3x4)
		{
			t = fM[3][1];	fM[3][1] = t * c + s * fM[3][2];	fM[3][2] = c * fM[3][2] - t * s;
		}
	}
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c450
void tMatrix::mRotY(const tAngle angle)
{
	const float c = Cosine(angle);
	const float s = Sine(angle);

	if (fIdentity)
	{
		fM[0][0] = fM[2][2] = c;
		fM[2][0] = -s;
		fM[0][2] = s;
	}
	else
	{
		float t;
		t = fM[0][0];	fM[0][0] = t * c - s * fM[0][2];	fM[0][2] = t * s + c * fM[0][2];
		t = fM[1][0];	fM[1][0] = t * c - s * fM[1][2];	fM[1][2] = t * s + c * fM[1][2];
		t = fM[2][0];	fM[2][0] = t * c - s * fM[2][2];	fM[2][2] = t * s + c * fM[2][2];
		if (!f3x4)
		{
			t = fM[3][0];	fM[3][0] = t * c - s * fM[3][2];	fM[3][2] = t * s + c * fM[3][2];
		}
	}
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c530
void tMatrix::mRotYRadians(const float radians)
{
	const float c = (float)cos(radians);
	const float s = (float)sin(radians);

	if (fIdentity)
	{
		fM[0][0] = fM[2][2] = c;
		fM[0][2] = s;
		fM[2][0] = -s;
	}
	else
	{
		float t;
		t = fM[0][0];	fM[0][0] = t * c - s * fM[0][2];	fM[0][2] = t * s + c * fM[0][2];
		t = fM[1][0];	fM[1][0] = t * c - s * fM[1][2];	fM[1][2] = t * s + c * fM[1][2];
		t = fM[2][0];	fM[2][0] = t * c - s * fM[2][2];	fM[2][2] = t * s + c * fM[2][2];
		if (!f3x4)
		{
			t = fM[3][0];	fM[3][0] = t * c - s * fM[3][2];	fM[3][2] = t * s + c * fM[3][2];
		}
	}
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c600
void tMatrix::mRotZ(const tAngle angle)
{
	const float c = Cosine(angle);
	const float s = Sine(angle);

	if (fIdentity)
	{
		fM[0][0] = fM[1][1] = c;
		fM[1][0] = s;
		fM[0][1] = -s;
	}
	else
	{
		float t;
		t = fM[0][0];	fM[0][0] = t * c + s * fM[0][1];	fM[0][1] = c * fM[0][1] - t * s;
		t = fM[1][0];	fM[1][0] = t * c + s * fM[1][1];	fM[1][1] = c * fM[1][1] - t * s;
		t = fM[2][0];	fM[2][0] = t * c + s * fM[2][1];	fM[2][1] = c * fM[2][1] - t * s;
		if (!f3x4)
		{
			t = fM[3][0];	fM[3][0] = t * c + s * fM[3][1];	fM[3][1] = c * fM[3][1] - t * s;
		}
	}
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c6e0
void tMatrix::mRotZRadians(const float radians)
{
	const float c = (float)cos(radians);
	const float s = (float)sin(radians);

	if (fIdentity)
	{
		fM[0][0] = fM[1][1] = c;
		fM[1][0] = s;
		fM[0][1] = -s;
	}
	else
	{
		float t;
		t = fM[0][0];	fM[0][0] = t * c + s * fM[0][1];	fM[0][1] = c * fM[0][1] - t * s;
		t = fM[1][0];	fM[1][0] = t * c + s * fM[1][1];	fM[1][1] = c * fM[1][1] - t * s;
		t = fM[2][0];	fM[2][0] = t * c + s * fM[2][1];	fM[2][1] = c * fM[2][1] - t * s;
		if (!f3x4)
		{
			t = fM[3][0];	fM[3][0] = t * c + s * fM[3][1];	fM[3][1] = c * fM[3][1] - t * s;
		}
	}
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c7c0
void tMatrix::mScale(const float x, const float y, const float z)
{
	if (fIdentity)
	{
		fM[0][0] = x;
		fM[1][1] = y;
		fM[2][2] = z;
	}
	else
	{
		fM[0][0] = x * fM[0][0];
		fM[0][1] = y * fM[0][1];
		fM[0][2] = z * fM[0][2];
		fM[1][0] = x * fM[1][0];
		fM[1][1] = y * fM[1][1];
		fM[1][2] = z * fM[1][2];
		fM[2][0] = x * fM[2][0];
		fM[2][1] = y * fM[2][1];
		fM[2][2] = z * fM[2][2];
		if (!f3x4)
		{
			fM[3][0] = x * fM[3][0];
			fM[3][1] = y * fM[3][1];
			fM[3][2] = z * fM[3][2];
		}
	}
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c870
void tMatrix::mTranslate(const float x, const float y, const float z)
{
	if (fIdentity)
	{
		fM[0][3] = x;
		fM[1][3] = y;
		fM[2][3] = z;
		fIdentity = kFalse;
	}
	else
	{
		fM[0][3] += x * fM[0][0] + y * fM[0][1] + z * fM[0][2];
		fM[1][3] += x * fM[1][0] + y * fM[1][1] + z * fM[1][2];
		fM[2][3] += x * fM[2][0] + y * fM[2][1] + z * fM[2][2];
		if (!f3x4)
		{
			fM[3][3] += x * fM[3][0] + y * fM[3][1] + z * fM[3][2];
		}
		fIdentity = kFalse;
	}
}

// FUNCTION: STARFLEETOP 0x0069c920
void tMatrix::mForceTranslate(const float x, const float y, const float z)
{
	fM[0][3] = x;
	fM[1][3] = y;
	fM[2][3] = z;
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c940
void tMatrix::mPostTranslate(const float x, const float y, const float z)
{
	fM[0][3] += x;
	fM[1][3] += y;
	fM[2][3] += z;
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c970
void tMatrix::mTransform(tPoint3 &p) const
{
	// MATCH-ONLY: y alone in a local, which gives the original's order of the three rows.
	const float y = fM[1][0] * p.x + fM[1][1] * p.y + fM[1][2] * p.z + fM[1][3];
	p.mSet(fM[0][0] * p.x + fM[0][1] * p.y + fM[0][2] * p.z + fM[0][3],
		y,
		fM[2][0] * p.x + fM[2][1] * p.y + fM[2][2] * p.z + fM[2][3]);
}

// FUNCTION: STARFLEETOP 0x0069c9d0
void tMatrix::mTransform(tPoint3 &out, const tPoint3 &in) const
{
	out.x = fM[0][0] * in.x + fM[0][1] * in.y + fM[0][2] * in.z + fM[0][3];
	out.y = fM[1][0] * in.x + fM[1][1] * in.y + fM[1][2] * in.z + fM[1][3];
	out.z = fM[2][0] * in.x + fM[2][1] * in.y + fM[2][2] * in.z + fM[2][3];
}

// HYPOTHESIS: the argument names; the exe's symbol gives only three float pointers.
extern void (*BestTransform)(float *, float *, float *);

// FUNCTION: STARFLEETOP 0x0069ca30
void tMatrix::mTransform(tPoint4 &out, const tPoint3 &in) const
{
	if (!BestTransform)
	{
		out.x = fM[0][0] * in.x + fM[0][1] * in.y + fM[0][2] * in.z + fM[0][3];
		out.y = fM[1][0] * in.x + fM[1][1] * in.y + fM[1][2] * in.z + fM[1][3];
		out.z = fM[2][0] * in.x + fM[2][1] * in.y + fM[2][2] * in.z + fM[2][3];
		if (f3x4)
			out.w = 1.0f;
		else
			out.w = fM[3][0] * in.x + fM[3][1] * in.y + fM[3][2] * in.z + fM[3][3];
	}
	else
	{
		BestTransform((float *)this, (float *)&in, (float *)&out);
	}
}

// FUNCTION: STARFLEETOP 0x0069cae0
void tMatrix::mTransform3x3(tPoint3 &out, const tPoint3 &in) const
{
	const float x = in.x;
	const float y = in.y;
	const float z = in.z;
	out.x = fM[0][0] * x + fM[0][1] * y + fM[0][2] * z;
	out.y = fM[1][0] * x + fM[1][1] * y + fM[1][2] * z;
	out.z = fM[2][0] * x + fM[2][1] * y + fM[2][2] * z;
}

// FUNCTION: STARFLEETOP 0x0069cb40
void tMatrix::mInverseTransform(tPoint3 &p) const
{
	const tPoint3 d(p.x - fM[0][3], p.y - fM[1][3], p.z - fM[2][3]);
	// MATCH-ONLY: y alone in a local, which gives the original's order of the three columns.
	const float y = fM[0][1] * d.x + fM[1][1] * d.y + fM[2][1] * d.z;
	p.mSet(fM[0][0] * d.x + fM[1][0] * d.y + fM[2][0] * d.z,
		y,
		fM[0][2] * d.x + fM[1][2] * d.y + fM[2][2] * d.z);
}

// FUNCTION: STARFLEETOP 0x0069cbc0
void tMatrix::mInverseTransform(tPoint3 &out, const tPoint3 &in) const
{
	const tPoint3 kIn(in.x - fM[0][3], in.y - fM[1][3], in.z - fM[2][3]);
	// MATCH-ONLY: y alone in a local, which gives the original's order of the three columns.
	const float y = fM[0][1] * kIn.x + fM[1][1] * kIn.y + fM[2][1] * kIn.z;
	out.mSet(fM[0][0] * kIn.x + fM[1][0] * kIn.y + fM[2][0] * kIn.z,
		y,
		fM[0][2] * kIn.x + fM[1][2] * kIn.y + fM[2][2] * kIn.z);
}

// HYPOTHESIS: 0x00c74058, the processor's version of the function below; the name is descriptive,
// after BestTransform.
extern void (*BestInverseTransform3x3)(float *, float *, float *);

// FUNCTION: STARFLEETOP 0x0069cc40
void tMatrix::mInverseTransform3x3(tPoint3 &out, const tPoint3 &in) const
{
	if (!BestInverseTransform3x3)
	{
		// MATCH-ONLY: y alone in a local, as in mInverseTransform.
		const float y = fM[0][1] * in.x + fM[1][1] * in.y + fM[2][1] * in.z;
		out.mSet(fM[0][0] * in.x + fM[1][0] * in.y + fM[2][0] * in.z,
			y,
			fM[0][2] * in.x + fM[1][2] * in.y + fM[2][2] * in.z);
	}
	else
	{
		BestInverseTransform3x3((float *)this, (float *)&in, (float *)&out);
	}
}

extern "C" void M3DK6_LpSqrt( float value, float *result );

// HYPOTHESIS: the types of the parameters, from the SDK routine it passes them to.
// FUNCTION: STARFLEETOP 0x0069ccc0
void ThreeDSquareRoot( float value, float *result )
{
	M3DK6_LpSqrt( value, result );
}

// FUNCTION: STARFLEETOP 0x0069cce0
void IntelSquareRoot( float value, float *result )
{
	*result = (float)sqrt( value );
}

// STARFLEETOP 0x00c74010. HYPOTHESIS: static and const; nothing else in this file reads it.
// FUNCTION: STARFLEETOP 0x0069ccf0
static const tMatrix kIdentityMtx;

// The formatted text is used no further in the exe. The parameter names are descriptive, after
// the callers.
// FUNCTION: STARFLEETOP 0x0069cda0
void fn_0069cda0( long hr, const char *file, int line )
{
	char error[256];
	char message[1024];

	switch (hr)
	{
	case D3DERR_BADMAJORVERSION:
		sprintf(error, "D3DERR_BADMAJORVERSION");
		break;
	case D3DERR_BADMINORVERSION:
		sprintf(error, "D3DERR_BADMINORVERSION");
		break;
	case D3DERR_EXECUTE_CREATE_FAILED:
		sprintf(error, "D3DERR_EXECUTE_CREATE_FAILED");
		break;
	case D3DERR_EXECUTE_DESTROY_FAILED:
		sprintf(error, "D3DERR_EXECUTE_DESTROY_FAILED");
		break;
	case D3DERR_EXECUTE_LOCK_FAILED:
		sprintf(error, "D3DERR_EXECUTE_LOCK_FAILED");
		break;
	case D3DERR_EXECUTE_UNLOCK_FAILED:
		sprintf(error, "D3DERR_EXECUTE_UNLOCK_FAILED");
		break;
	case D3DERR_EXECUTE_LOCKED:
		sprintf(error, "D3DERR_EXECUTE_LOCKED");
		break;
	case D3DERR_EXECUTE_NOT_LOCKED:
		sprintf(error, "D3DERR_EXECUTE_NOT_LOCKED");
		break;
	case D3DERR_EXECUTE_FAILED:
		sprintf(error, "D3DERR_EXECUTE_FAILED");
		break;
	case D3DERR_EXECUTE_CLIPPED_FAILED:
		sprintf(error, "D3DERR_EXECUTE_CLIPPED_FAILED");
		break;
	case D3DERR_TEXTURE_NO_SUPPORT:
		sprintf(error, "D3DERR_TEXTURE_NO_SUPPORT");
		break;
	case D3DERR_TEXTURE_CREATE_FAILED:
		sprintf(error, "D3DERR_TEXTURE_CREATE_FAILED");
		break;
	case D3DERR_TEXTURE_DESTROY_FAILED:
		sprintf(error, "D3DERR_TEXTURE_DESTROY_FAILED");
		break;
	case D3DERR_TEXTURE_LOCK_FAILED:
		sprintf(error, "D3DERR_TEXTURE_LOCK_FAILED");
		break;
	case D3DERR_TEXTURE_UNLOCK_FAILED:
		sprintf(error, "D3DERR_TEXTURE_UNLOCK_FAILED");
		break;
	case D3DERR_TEXTURE_LOAD_FAILED:
		sprintf(error, "D3DERR_TEXTURE_LOAD_FAILED");
		break;
	case D3DERR_TEXTURE_SWAP_FAILED:
		sprintf(error, "D3DERR_TEXTURE_SWAP_FAILED");
		break;
	case D3DERR_TEXTURE_LOCKED:
		sprintf(error, "D3DERR_TEXTURE_LOCKED");
		break;
	case D3DERR_TEXTURE_NOT_LOCKED:
		sprintf(error, "D3DERR_TEXTURE_NOT_LOCKED");
		break;
	case D3DERR_TEXTURE_GETSURF_FAILED:
		sprintf(error, "D3DERR_TEXTURE_GETSURF_FAILED");
		break;
	case D3DERR_MATRIX_CREATE_FAILED:
		sprintf(error, "D3DERR_MATRIX_CREATE_FAILED");
		break;
	case D3DERR_MATRIX_DESTROY_FAILED:
		sprintf(error, "D3DERR_MATRIX_DESTROY_FAILED");
		break;
	case D3DERR_MATRIX_SETDATA_FAILED:
		sprintf(error, "D3DERR_MATRIX_SETDATA_FAILED");
		break;
	case D3DERR_MATRIX_GETDATA_FAILED:
		sprintf(error, "D3DERR_MATRIX_GETDATA_FAILED");
		break;
	case D3DERR_SETVIEWPORTDATA_FAILED:
		sprintf(error, "D3DERR_SETVIEWPORTDATA_FAILED");
		break;
	case D3DERR_MATERIAL_CREATE_FAILED:
		sprintf(error, "D3DERR_MATERIAL_CREATE_FAILED");
		break;
	case D3DERR_MATERIAL_DESTROY_FAILED:
		sprintf(error, "D3DERR_MATERIAL_DESTROY_FAILED");
		break;
	case D3DERR_MATERIAL_SETDATA_FAILED:
		sprintf(error, "D3DERR_MATERIAL_SETDATA_FAILED");
		break;
	case D3DERR_MATERIAL_GETDATA_FAILED:
		sprintf(error, "D3DERR_MATERIAL_GETDATA_FAILED");
		break;
	case D3DERR_LIGHT_SET_FAILED:
		sprintf(error, "D3DERR_LIGHT_SET_FAILED");
		break;
	case D3DERR_SCENE_IN_SCENE:
		sprintf(error, "D3DERR_SCENE_IN_SCENE");
		break;
	case D3DERR_SCENE_NOT_IN_SCENE:
		sprintf(error, "D3DERR_SCENE_NOT_IN_SCENE");
		break;
	case D3DERR_SCENE_BEGIN_FAILED:
		sprintf(error, "D3DERR_SCENE_BEGIN_FAILED");
		break;
	case D3DERR_SCENE_END_FAILED:
		sprintf(error, "D3DERR_SCENE_END_FAILED");
		break;
	default:
		sprintf(error, "Unknown Error");
		break;
	}
	sprintf(message, "Direct3D Error %s\nin file %s at line %d", error, file, line);
}

// MATCH-ONLY: never called; taking the address emits mIdentity (0x0069c250) out of line.
typedef void (tMatrix::*tIdentityFunction)(void);
tIdentityFunction fn_emit_0069c250(void)
{
	return &tMatrix::mIdentity;
}
