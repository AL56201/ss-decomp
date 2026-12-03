#ifndef D_T_MUSASABI_H
#define D_T_MUSASABI_H

#include "d/d_area.h"
#include "d/t/d_tg.h"

// Spawns a musasabi (flying squirrel) group near the player while they are
// skydiving in the first area, or on Loftwing in the second area
class dTgMusasabi_c : public dTg_c {
public:
    dTgMusasabi_c() {}
    virtual ~dTgMusasabi_c() {}

    virtual int create() override;
    virtual int doDelete() override;
    virtual int draw() override;
    virtual int actorExecute() override;

private:
    /* 0x0FC */ dArea_c mFallArea;
    /* 0x12C */ dArea_c mLoftwingArea;
    /* 0x15C */ u8 mSpawnParam;
    /* 0x15E */ s16 mSpawnTimer;
    /* 0x160 */ s16 mDistance;
    /* 0x162 */ bool mSpawnedFalling;
    /* 0x163 */ bool mSpawnedLoftwing;
};

#endif
