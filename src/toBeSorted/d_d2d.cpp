#include "d/d_d2d.h"

#include "d/d_gfx.h"
#include "egg/gfx/eggScreen.h"
#include "m/m2d.h"
#include "m/m_allocator.h"
#include "m/m_mtx.h"
#include "m/m_vec.h"
#include "nw4r/lyt/lyt_layout.h"
#include "rvl/GX.h"
#include "rvl/MTX.h"

namespace d2d {

mAllocator_c *l_allocator;

void defaultSet() {
    EGG::Screen screen;
    screen.SetProjectionType(EGG::Frustum::PROJ_ORTHO);
    screen.SetNearFar(0.0f, 500.0f);
    if (dGfx_c::isTvMode4To3() && dGfx_c::GetInstance()->isLetterboxEnabled()) {
        screen.Reset(
            0.0f, dGfx_c::getEFBHeightDifferenceF(), dGfx_c::getCurrentScreenWidthF(), dGfx_c::getHeightScaledF(),
            EGG::Screen::CANVASMODE_0
        );
        screen.SetScale(mVec3_c(1.0f, dGfx_c::getCurrentScreenHeightF() / dGfx_c::getHeightScaledF(), 1.0f));
    } else {
        screen.SetCanvasMode(EGG::Screen::CANVASMODE_0);
        screen.SetScale(mVec3_c(dGfx_c::getWidth4x3F() / dGfx_c::getCurrentScreenWidthF(), 1.0f, 1.0f));
    }
    screen.SetProjectionGX();
    m2d::defaultSet();
}

void draw() {
    defaultSet();
    m2d::draw(0x82);
}

void drawBefore() {
    defaultSet();
    m2d::drawBefore(0x84);
}

ColorRect_c::ColorRect_c(f32 top, f32 bottom, f32 left, f32 right, GXColor &color, u8 priority) {
    mTop = top;
    mBottom = bottom;
    mLeft = left;
    mRight = right;
    mColor = color;
    setPriority(priority);
}

void ColorRect_c::draw() {
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZCompLoc(GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetFog(GX_FOG_NONE, (GXColor){0}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetFogRangeAdj(GX_FALSE, 0, nullptr);
    GXSetCullMode(GX_CULL_NONE);
    GXSetClipMode(GX_CLIP_ENABLE);
    GXLoadPosMtxImm(mMtx_c::Identity, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    Mtx44 proj;
    C_MTXOrtho(
        proj, dGfx_c::getCurrentScreenTopF(), dGfx_c::getCurrentScreenBottomF(), dGfx_c::getWidth4x3LeftF(),
        dGfx_c::getWidth4x3RightF(), 0.0f, 500.0f
    );
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetTevColor(GX_TEVREG0, mColor);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(mLeft, mTop);
    GXPosition2f32(mRight, mTop);
    GXPosition2f32(mRight, mBottom);
    GXPosition2f32(mLeft, mBottom);
    GXEnd();
}

void ColorRect_c::addToDrawListIfVisible() {
    if (mColor.a != 0) {
        addToDrawList();
    }
}

bool create(EGG::Heap *heap) {
    l_allocator = new (heap, 4) mAllocator_c();
    l_allocator->attach(heap, 4);
    return true;
}

void setLytAllocator() {
    nw4r::lyt::Layout::mspAllocator = l_allocator;
}

} // namespace d2d
