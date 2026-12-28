//	fn_009199c8_object.h: the class of the object the pointer at 0x009199c8 holds.
// Evidence:  page (no name of its own in the exe; original name and file unknown)

#ifndef fn_009199c8_object_h
#define fn_009199c8_object_h 1

class tEntity;
class tIndividualShipSystem;
class tView3D;
struct tPoint3;

// HYPOTHESIS: the object at 0x009199c8, whose slot 9 takes a mode. 0x004ba7c7 hands slots 1 to 5
// an entity (slot 4 also one of its systems) and the view.
class fn_009199c8_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1( tEntity *entity, tView3D *view );
	virtual void vfunction2( tEntity *entity, tView3D *view );
	virtual void vfunction3( tEntity *entity, tView3D *view );
	virtual void vfunction4( tEntity *entity, tIndividualShipSystem *system, tView3D *view );
	virtual void vfunction5( tEntity *entity, tView3D *view );
	// HYPOTHESIS: slots 6 to 8 set an entity's goal: 0x0052b327 passes slots 6 and 8 a number and
	// slot 7 a point of the map.
	virtual void vfunction6( int goal, tEntity *entity );
	virtual void vfunction7( const tPoint3 *goal, tEntity *entity );
	virtual void vfunction8( int goal, tEntity *entity );
	virtual void vfunction9( int mode );
	// HYPOTHESIS: the last two parameters, from 0x004ba9eb: whether the entity is the one under the
	// mouse and not the player's own ship, and a number from the ship's systems.
	virtual void vfunction10( tEntity *entity, tView3D *view, bool other, int value );
};

#endif	// fn_009199c8_object_h
