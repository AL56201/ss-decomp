#ifndef D_T_AT0_H
#define D_T_AT0_H

#include "d/a/d_a_player.h"
#include "d/d_area.h"
#include "d/t/d_tg.h"

// Attention tag: after the player holds the stick inside the area for a while,
// switches the game camera to a room camera or faces it along this tag's Y rotation
class dTgAt0_c : public dTg_c {
public:
    dTgAt0_c() {}
    virtual ~dTgAt0_c() {}

    virtual int create() override;
    virtual int doDelete() override;
    virtual int draw() override;
    virtual int actorExecute() override;

private:
    int getCameraId() const {
        return mParams & 0xFF;
    }
    int getSceneflag() const {
        return mParams >> 8 & 0xFF;
    }
    int getSceneflagEnables() const {
        return mParams >> 16 & 1;
    }
    int getHoldDuration() const {
        return mParams >> 17;
    }

    /* 0x0FC */ dArea_c mArea;
    /* 0x12C */ s16 mCameraId;
    /* 0x12E */ s16 mSceneflag;
    /* 0x130 */ bool mSceneflagDisables;
    /* 0x134 */ s32 mHoldDuration;
    /* 0x138 */ s32 mHoldTimer;
    /* 0x13C */ bool mStartedInArea;
    /* 0x13D */ bool mTriggered;
    /* 0x140 */ s32 field_0x140;
    /* 0x144 */ dAcPy_c *mpPlayer;
};

#endif
