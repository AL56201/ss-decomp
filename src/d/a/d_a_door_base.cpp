#include "d/a/obj/d_a_obj_door_base.h"

#include "d/d_stage.h"
#include "f/f_list_mg.h"
#include "f/f_list_nd.h"

fLiMgBa_c dAcObjDoor_c::sDoorList;

dAcObjDoor_c::dAcObjDoor_c() : mDoorNode(this) {
    sDoorList.append(&mDoorNode);
}

dAcObjDoor_c::~dAcObjDoor_c() {
    sDoorList.remove(&mDoorNode);
}

bool dAcObjDoor_c::hasVisitedRoom() {
    return dStage_c::GetInstance()->hasVisitedRoom(mRoomID);
}

void dAcObjDoor_c::vt_0x88() {}

void dAcObjDoor_c::vt_0x8C() {}

dAcObjDoor_c *dAcObjDoor_c::getNextDoor(dAcObjDoor_c *prev) {
    fLiNdBa_c *node = getNextDoorNode(prev);
    if (node == nullptr) {
        return nullptr;
    }
    return static_cast<dAcObjDoor_c *>(node->p_owner);
}

fLiNdBa_c *dAcObjDoor_c::getNextDoorNode(dAcObjDoor_c *prev) {
    if (prev == nullptr) {
        return sDoorList.getFirst();
    }
    return prev->mDoorNode.getNext();
}
