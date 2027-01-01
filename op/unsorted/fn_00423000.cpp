#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityControlShip.h"
#include "unsorted/tObject_008e0f54.h"
#include "unsorted/fn_004232aa_List.h"

extern tObject_008e0f54 g_008e0f54;

// HYPOTHESIS: the index of the first of the four limits at 0x008e0f54 that the size of the turn
// towards the entry is below; 3 when it is below none.
// FUNCTION: STARFLEETOP 0x00423025
int tEntityControlShip::fn_00423025(tObject_0042310b_entry *entry)
{
    short turn = fn_00422157(entry);
    if (turn > 0x1000) {
        turn = 0x2000 - turn;
    }
    int i;
    for (i = 0; i < 4; i++) {
        if (turn < (&g_008e0f54.m_00)[i]) {
            return i;
        }
    }
    return i - 1;
}

// HYPOTHESIS: a constructor of a class with three zeroed dword members; the class is unknown.
// FUNCTION: STARFLEETOP 0x004230b9
int* __fastcall fn_004230b9(int* p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    return p;
}

// HYPOTHESIS: two linked lists (heads at +0 and +4, link at +0x38); the class is unknown.
struct fn_004230c6_List {
    int fHead[2];
    void fn_00423405(int* node);
    void fn_004230c6();
};

// FUNCTION: STARFLEETOP 0x004230c6
void fn_004230c6_List::fn_004230c6()
{
    int node = fHead[0];
    while (node != 0) {
        fn_00423405((int*)node);
        int next = *(int*)(node + 0x38);
        delete (void*)node;
        node = next;
    }
    node = fHead[1];
    while (node != 0) {
        int next = *(int*)(node + 0x38);
        delete (void*)node;
        node = next;
    }
    fHead[0] = 0;
    fHead[1] = 0;
}

// HYPOTHESIS: a node pool: free list head at +0, a stored value at +4, link at +0x38/+0x3c.
struct fn_0042310b_Pool {
    int fField0;
    int* fFree;
    int fValue;
    int* fn_0042310b(int value);
};

// FUNCTION: STARFLEETOP 0x0042310b
int* fn_0042310b_Pool::fn_0042310b(int value)
{
    if (fValue == 0) {
        fValue = value;
    }
    int* node = fFree;
    if (node != 0) {
        int* next = (int*)node[0xe];
        fFree = next;
        if (next != 0) {
            next[0xf] = 0;
        }
        node[0xe] = 0;
        node[0xf] = 0;
    } else {
        node = (int*)operator new(0x40);
    }
    return node;
}

// HYPOTHESIS: a list head at +0 with link at +0x38; each node with a nonzero first dword is handled.
struct fn_00423142_List {
    int* fHead;
    void fn_004232aa(int* node);
    void fn_00423142();
};

// FUNCTION: STARFLEETOP 0x00423142
void fn_00423142_List::fn_00423142()
{
    int* cur = fHead;
    while (cur != 0) {
        int* next = (int*)cur[0xe];
        if (*cur != 0) {
            fn_004232aa(cur);
        }
        cur = next;
    }
}

class fn_004232ff_owner;
struct fn_004232ff_request;

// HYPOTHESIS: a handler with an owner object at +8; the class is unknown.
struct fn_004232ff_Handler {
    int fField0;
    int fField4;
    fn_004232ff_owner* fOwner;
    void fn_004232ff(fn_004232ff_request* request);
};

// HYPOTHESIS: two linked lists (heads at +0 and +4, link at +0x38/+0x3c); the class is unknown.
struct fn_00423165_List {
    int* fHead;
    int* fOld;
    void fn_00423165(int* node);
};

// HYPOTHESIS: makes the node the whole list and appends the nodes it had to the old ones.
// The head is stored in both arms: stored once above the test, VC6 gives node no register.
// FUNCTION: STARFLEETOP 0x00423165
void fn_00423165_List::fn_00423165(int* node)
{
    int* first = fHead;
    int* old = fOld;
    if (first != 0) {
        fHead = node;
        node[0xf] = 0;
        fHead[0xe] = 0;
        if (old != 0) {
            while (old[0xe] != 0) {
                old = (int*)old[0xe];
            }
            old[0xe] = (int)first;
            first[0xf] = (int)old;
            while (first != 0) {
                ((fn_004232aa_List*)this)->fn_00423405(first);
                first = (int*)first[0xe];
            }
        } else {
            fOld = first;
            for (int* cur = first; cur != 0; cur = (int*)cur[0xe]) {
                ((fn_004232aa_List*)this)->fn_00423405(cur);
            }
            first[0xf] = 0;
        }
    } else {
        fHead = node;
        node[0xe] = 0;
        fHead[0xf] = 0;
    }
    if (*node == 1) {
        ((fn_004232ff_Handler*)this)->fn_004232ff((fn_004232ff_request*)node);
    }
}

// HYPOTHESIS: a list head at +0 with link at +0x38/+0x3c; the class is unknown.
struct fn_00423232_List {
    int* fHead;
    int* fOld;
    // HYPOTHESIS: the controller fn_0042310b was first given.
    tEntityControlShip* fOwner;
    void fn_004231e9(tObject_0042310b_entry* node, tObject_0042310b_entry* other);
    void fn_00423232(int* node);
};

// HYPOTHESIS: copies the double at +0x30 to the other entry when both turn the same way.
// FUNCTION: STARFLEETOP 0x004231e9
void fn_00423232_List::fn_004231e9(tObject_0042310b_entry* node, tObject_0042310b_entry* other)
{
    short first = fOwner->fn_00422157(node);
    short second = fOwner->fn_00422157(other);
    if ((first > 0x1000 && second > 0x1000) || (first < 0x1000 && second < 0x1000)) {
        other->m_30 = node->m_30;
    }
}

// HYPOTHESIS: the same instructions except for registers: the original keeps node in esi and the
// current entry in edi, this build the other way round. No change: a local copy of node, reading the
// link through done and last, fHead[0xe] = 0, a do loop under a test. A next variable is worse (57%).
// FUNCTION: STARFLEETOP 0x00423232
void fn_00423232_List::fn_00423232(int* node)
{
    int* cur = fHead;
    int* last = 0;
    // MATCH-ONLY: separate the initially empty case so VC6 keeps node in esi.
    if (cur == 0) {
        fHead = node;
        node[0xe] = 0;
        fHead[0xf] = 0;
    } else {
        do {
            if (*node == 0 && *(char*)(cur + 8) == 0) {
                int* done = cur;
                fn_004231e9((tObject_0042310b_entry*)cur, (tObject_0042310b_entry*)node);
                cur = (int*)cur[0xe];
                ((fn_004232aa_List*)this)->fn_004232aa(done);
            } else {
                last = cur;
                cur = (int*)cur[0xe];
            }
        } while (cur);
        if (last != 0) {
            last[0xe] = (int)node;
            node[0xe] = 0;
            node[0xf] = (int)last;
        } else {
            fHead = node;
            node[0xe] = 0;
            fHead[0xf] = 0;
        }
    }
    if (*node == 1) {
        ((fn_004232ff_Handler*)this)->fn_004232ff((fn_004232ff_request*)node);
    }
}

#include "unsorted/fn_004232aa_List.h"
// The list is in unsorted/fn_004232aa_List.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x004232aa
void fn_004232aa_List::fn_004232aa(int* node)
{
    int* prev = (int*)node[0xf];
    int* next = (int*)node[0xe];
    fn_00423405(node);
    if (prev != 0) {
        prev[0xe] = (int)next;
    } else {
        fHead = next;
    }
    if (next != 0) {
        next[0xf] = (int)prev;
    }
    if (fTail != 0) {
        fTail[0xf] = (int)node;
        node[0xf] = 0;
        node[0xe] = (int)fTail;
        fTail = node;
    } else {
        fTail = node;
        node[0xf] = 0;
        fTail[0xe] = 0;
    }
}

// The way point marker entity; fn_0041089e, which places it at a point, is tEntity's.
#include "unsorted/tEntityWayPntMarker.h"
// The class is in unsorted/tEntityWayPntMarker.h; empty lines keep the line numbers.






// HYPOTHESIS: the object the handler asks for the owner entity (slot 5), which carries an ID at +0x1c.
struct fn_004232ff_owner_entity {
    int fPad[7];
    tID fID;
};

// HYPOTHESIS: the object held at +8 of the handler; slot 5 returns the owner entity.
class fn_004232ff_owner {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual fn_004232ff_owner_entity* vfunction5();
};

// HYPOTHESIS: the request: a point at +8 and an entity ID at +0x18.
struct fn_004232ff_request {
    int fPad[2];
    tPoint3 fPos;
    char fPad2[0x18 - 0x8 - sizeof(tPoint3)];
    tID fID;
};

extern tEntityMgr gEntityMgr_008e1060;

// FUNCTION: STARFLEETOP 0x004232ff
void fn_004232ff_Handler::fn_004232ff(fn_004232ff_request* request)
{
    tEntityWayPntMarker* marker = new tEntityWayPntMarker;
    if (marker != 0) {
        tID id = fOwner->vfunction5()->fID;
        if (!gEntityMgr_008e1060.fn_004235fa(id)) {
            marker->fProperties &= ~1;
        }
        marker->fID = request->fID;
        marker->fn_0041089e(&request->fPos);
        gEntityMgr_008e1060.mAddEntity(marker);
    }
}

extern float g_0090bee0;

// HYPOTHESIS: each node has a timer (double at +0x30) advanced by the clamped frame time g_0090bee0;
// when it passes the limit (double at +0x28) the other nodes are moved to the tail.
// FUNCTION: STARFLEETOP 0x00423384
void fn_004232aa_List::fn_00423384()
{
    int* node = fHead;
    while (node != 0) {
        float step;
        if (g_0090bee0 < 0.0 || g_0090bee0 >= 0.25) {
            step = 0.0f;
        } else {
            step = g_0090bee0;
        }
        *(double*)(node + 0xc) = step + *(double*)(node + 0xc);
        if (*(char*)(node + 8) == 0 && *(double*)(node + 0xc) > *(double*)(node + 10)) {
            *(char*)(node + 8) = 1;
            *(double*)(node + 10) = 0.0;
            int* other = fHead;
            while (other != 0) {
                if (other == node || (*other == 1 && *node == 1)) {
                    other = (int*)other[0xe];
                } else {
                    int* cur = other;
                    other = (int*)other[0xe];
                    fn_004232aa(cur);
                }
            }
        }
        node = (int*)node[0xe];
    }
}

// HYPOTHESIS: returns the first member (the list head).
// FUNCTION: STARFLEETOP 0x00423402
int* fn_004232aa_List::fn_00423402()
{
    return fHead;
}

// HYPOTHESIS: the first dword is a state, the dword at +0x18 an entity ID; when the state is 1 the
// entity found by that ID is called through its slot 4. The node arrives in ecx.
// FUNCTION: STARFLEETOP 0x00423405
void fn_004232aa_List::fn_00423405(int* node)
{
    if (*node == 1) {
        tEntity* entity = gEntityMgr_008e1060.mFindID(node[6]);
        if (entity != 0) {
            entity->vfunction5();
        }
    }
}

#include "unsorted/tEntityControlShip_Creator.h"

// HYPOTHESIS: the creator of ship controllers at 0x008e0f38; its name is not known.
// FUNCTION: STARFLEETOP 0x00423455
// FUNCTION: STARFLEETOP 0x00423449
// FUNCTION: STARFLEETOP 0x0042343f
tEntityControlShip_Creator g_008e0f38;
