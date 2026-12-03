#ifndef D_T_MINIGAME_INSECT_CAPTURE_H
#define D_T_MINIGAME_INSECT_CAPTURE_H

#include "d/a/d_a_base.h"
#include "d/t/d_tg.h"

class dTgMinigameInsectCapture_c : public dTg_c {
public:
    struct InsectCount {
        /* 0x0 */ u16 mItemId;
        /* 0x2 */ u8 mCount;
    };

    static const s32 NUM_INSECTS = 12;

    dTgMinigameInsectCapture_c();
    virtual ~dTgMinigameInsectCapture_c();

    virtual int create() override;

    static dTgMinigameInsectCapture_c *GetInstance() {
        return sInstance.get();
    }

    void recordCollectedInsect(s32 id, s32 count);
    u8 getCollectedCount(s32 id);

private:
    s32 getBugIndex(s32 id);

    static bool isValidIndex(s32 idx) {
        return 0 <= idx && idx <= NUM_INSECTS - 1;
    }

    /* 0x0FC */ InsectCount mInsects[NUM_INSECTS];

    static dAcRef_c<dTgMinigameInsectCapture_c> sInstance;
};

#endif
