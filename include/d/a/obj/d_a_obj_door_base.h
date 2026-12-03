#ifndef D_A_OBJ_DOOR_BASE_H
#define D_A_OBJ_DOOR_BASE_H

#include "d/a/d_a_base.h"
#include "d/a/obj/d_a_obj_base.h"
#include "f/f_list_mg.h"

// Ghidra: ActorDoorBase
//   size:
// non-official name
class dAcObjDoor_c : public dAcObjBase_c {
public:
    dAcObjDoor_c();
    ~dAcObjDoor_c();

    /* vt 0x80 */ virtual bool canOpen() = 0;
    /* vt 0x84 */ virtual bool hasVisitedRoom();
    /* vt 0x88 */ virtual void vt_0x88();
    /* vt 0x8C */ virtual void vt_0x8C();

    /** Iterates over all existing doors; pass nullptr to get the first one. */
    static dAcObjDoor_c *getNextDoor(dAcObjDoor_c *prev);

private:
    static fLiNdBa_c *getNextDoorNode(dAcObjDoor_c *prev);

protected:
    /* 0x330 */ fLiNdBa_c mDoorNode;

private:
    static fLiMgBa_c sDoorList;
};

#endif
