#include "Tiger/tgSound.h"

// FUNCTION: STARFLEETOP 0x00646260
void t3DSoundProfile::mSet3DSoundOrientation(float aX, float aY, float aZ) { f3DSoundOrientation.x = aX; f3DSoundOrientation.y = aY; f3DSoundOrientation.z = aZ; }

// FUNCTION: STARFLEETOP 0x00646280
void t3DSoundProfile::mSet3DSoundVelocity(tPoint3* aPoint) { f3DSoundVelocity.x = aPoint->x; f3DSoundVelocity.y = aPoint->y; f3DSoundVelocity.z = aPoint->z; }

// FUNCTION: STARFLEETOP 0x006462a0
void t3DSoundProfile::mSet3DSoundVelocity(float aX, float aY, float aZ) { f3DSoundVelocity.x = aX; f3DSoundVelocity.y = aY; f3DSoundVelocity.z = aZ; }

// FUNCTION: STARFLEETOP 0x006462d0
void t3DSoundProfile::mSet3DSoundConeAngleForNoAttenuation(float anAngle) { f3DSoundConeAngleForNoAttenuation = anAngle; }

// FUNCTION: STARFLEETOP 0x006462e0
float t3DSoundProfile::mGet3DSoundConeAngleForNoAttenuation() { return f3DSoundConeAngleForNoAttenuation; }

// FUNCTION: STARFLEETOP 0x006462f0
void t3DSoundProfile::mSet3DSoundConeAttenuationLevel(long aLevel) { f3DSoundConeAttenuationLevel = aLevel; }

// FUNCTION: STARFLEETOP 0x00646300
long t3DSoundProfile::mGet3DSoundConeAttenuationLevel() { return f3DSoundConeAttenuationLevel; }

// FUNCTION: STARFLEETOP 0x00663660
double t3DSoundProfile::mGet3DSoundReferenceDistance() { return f3DSoundReferenceDistance; }

// FUNCTION: STARFLEETOP 0x00663670
void t3DSoundProfile::mSet3DSoundReferenceDistance(double aDistance) { f3DSoundReferenceDistance = aDistance; }

// FUNCTION: STARFLEETOP 0x00663690
void t3DSoundProfile::mSet3DSoundCones(float anAngle, long aLevel) { f3DSoundConeAngleForNoAttenuation = anAngle; f3DSoundConeAttenuationLevel = aLevel; }
