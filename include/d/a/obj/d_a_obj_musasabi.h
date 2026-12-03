#ifndef D_A_OBJ_MUSASABI_H
#define D_A_OBJ_MUSASABI_H

#include "d/a/obj/d_a_obj_base.h"
#include "s/s_State.hpp"

class dAcOmusasabi_c : public dAcObjBase_c {
public:
    dAcOmusasabi_c() : mStateMgr(*this) {}
    virtual ~dAcOmusasabi_c() {}

    STATE_FUNC_DECLARE(dAcOmusasabi_c, Wait);
    STATE_FUNC_DECLARE(dAcOmusasabi_c, Approach);
    STATE_FUNC_DECLARE(dAcOmusasabi_c, Near);
    STATE_FUNC_DECLARE(dAcOmusasabi_c, Far);
    STATE_FUNC_DECLARE(dAcOmusasabi_c, Formation);
    STATE_FUNC_DECLARE(dAcOmusasabi_c, Away);
    STATE_FUNC_DECLARE(dAcOmusasabi_c, Disappear);
    STATE_FUNC_DECLARE(dAcOmusasabi_c, FormNotPlayer);

    void setField_0x9AC(f32 v) {
        field_0x9AC = v;
    }

    /** Number of musasabi currently alive; the musasabi tag only spawns one when this is 0. */
    static u8 sCount;

private:
    /* 0x330 */ u8 _0x330[0x92C - 0x330];
    /* 0x92C */ STATE_MGR_DECLARE(dAcOmusasabi_c);
    /* 0x968 */ u8 _0x968[0x9A8 - 0x968];
    /* 0x9A8 */ f32 field_0x9A8;
    /* 0x9AC */ f32 field_0x9AC;
    /* 0x9B0 */ u8 _0x9B0[0xA6C - 0x9B0];
};

#endif
