#ifndef D_T_PLAYER_RESTART_H
#define D_T_PLAYER_RESTART_H

#include "d/d_area.h"
#include "d/t/d_tg.h"
#include "m/m_angle.h"
#include "m/m_vec.h"

// Sets the player's void-out respawn point while they stand inside the area
class dTgPlayerRestart_c : public dTg_c {
public:
    enum Flags_e {
        FLAG_0x1 = 0x1,
        // Instead of a respawn point, sets File B info (e.g. for a game over)
        FLAG_SET_FILE_B = 0x2,
        FLAG_FILE_B_SET = 0x4,
        FLAG_GAME_OVER = 0x8,
        FLAG_ENTRANCE_READ = 0x10,
        FLAG_0x20 = 0x20,
    };

    dTgPlayerRestart_c() {}
    virtual ~dTgPlayerRestart_c() {}

    virtual int create() override;
    virtual int actorExecute() override;

private:
    bool checkFlag(u32 flag) const {
        return mFlags & flag;
    }
    void onFlag(u32 flag) {
        mFlags |= flag;
    }
    void offFlag(u32 flag) {
        mFlags &= ~flag;
    }

    /* 0x0FC */ dArea_c mArea;
    /* 0x12C */ u8 mPriority;
    /* 0x12D */ u8 mRespawnRoom;
    /* 0x12E */ u8 mEnableSceneflag;
    /* 0x12F */ u8 mDisableSceneflag;
    /* 0x130 */ u32 mFlags;
    /* 0x134 */ mAng mRespawnAngle;
    /* 0x138 */ mVec3_c mRespawnPos;
};

#endif
