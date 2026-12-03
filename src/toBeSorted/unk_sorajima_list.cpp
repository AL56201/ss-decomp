#include "toBeSorted/unk_sorajima_list.h"

#include "d/a/npc/d_a_npc.h"
#include "d/a/obj/d_a_obj_base.h"
#include "f/f_profile_name.h"

dAcObjBase_c *findSMA2() {
    return dAcObjBase_c::findObject(fProfile::NPC_SMA2, &dAcNpc_c::NPC_ACTOR_LIST, nullptr);
}

dAcObjBase_c *findSMA3() {
    return dAcObjBase_c::findObject(fProfile::NPC_SMA3, &dAcNpc_c::NPC_ACTOR_LIST, nullptr);
}
