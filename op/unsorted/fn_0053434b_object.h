//	fn_0053434b_object.h: the class of 0x0053434b (unsorted/fn_0053434B.cpp).

#ifndef fn_0053434b_object_h
#define fn_0053434b_object_h 1

// HYPOTHESIS: owning class unknown; the members before +0x44 are as 0x0045c2be reads them to
// create a ship.
class fn_0053434b_object
{
public:
    long fn_0053434b() const;

    char *field_00;	// the name 0x0040a621 finds the ship's specs by
    char *field_04;	// the ship's name, or 0
    char pad_08[0x10 - 0x8];
    long field_10;
    long field_14;
    long field_18;
    long field_1c;
    int field_20;
    int field_24;
    char pad_28[0x34 - 0x28];
    int field_34;
    bool field_38;
    char pad_39[0x3c - 0x39];
    int field_3c;
    int field_40;
    long field_44;
};

#endif	// fn_0053434b_object_h
