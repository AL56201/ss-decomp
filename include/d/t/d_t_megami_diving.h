#ifndef D_T_MEGAMI_DIVING_H
#define D_T_MEGAMI_DIVING_H

#include "d/t/d_tg.h"
#include "toBeSorted/actor_event.h"

// Watches the player's dive from the Goddess Statue: landing on the target
// counts as success, falling past it triggers a void-out
class dTgMegamiDiving_c : public dTg_c {
public:
    dTgMegamiDiving_c() : mEventRelated(*this, nullptr) {}
    virtual ~dTgMegamiDiving_c() {}

    virtual int create() override;
    virtual int doDelete() override;
    virtual int draw() override;
    virtual int actorExecute() override;

private:
    bool isDiveActive() const;

    /* 0x0FC */ ActorEventRelated mEventRelated;
    /* 0x14C */ f32 mFallDistance;
    /* 0x150 */ u8 mSceneflag;
    /* 0x151 */ bool mPlayerFlying;
    /* 0x152 */ bool mStartedDive;
};

#endif
