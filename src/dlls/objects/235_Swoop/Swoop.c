#include "common.h"
#include "dlls/engine/18_objfsa.h"
#include "dlls/objects/common/weapon.h"
#include "dlls/objects/210_player.h"
#include "game/objects/setups/29_Baddie.h"
#include "sys/objtype.h"
#include "sys/objmsg.h"
#include "sys/objlib.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    Vec3f unk18;
    f32 unk24[3];
    f32 unk30[3];
    f32 unk3C[3];
    f32 unk48[3];
    f32 unk54[3];
    f32 unk60[3];
    u8 _unk6C[0x74 - 0x6C];
    Object* unk74; // DR_HighTop
    Object* unk78; // player
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u16 unk82;
    u8 _unk84[0x88 - 0x84];
    u16 unk88;
    u8 _unk8A[0x8B - 0x8A];
    u8 unk8B;
    u8 unk8C_0 : 1;
    u8 unk8C_1 : 1;
    u8 unk8C_2 : 2;
    u8 unk8C_4 : 1;
} Swoop_Data;

/*0x0*/ static s8 data_0[] = {
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1, -1, -1, 
    -1, -1
};
/*0x1C*/ static s32 data_1C[] = {2};
/*0x20*/ static s16 data_20[] = {
    0x0206, 0x0167, 0x0165, 0x0206
};
/*0x28*/ static DLTri data_28[] = {
    {0x40, 2, 1, 0, {0}}, 
    {0x40, 3, 1, 2, {0}}
};

/*0x0*/ static ObjFSA_StateCallback bss_0[7];
/*0x1C*/ static ObjFSA_StateCallback bss_1C[1];

s32 Swoop_func_1CC0(Object* self, ObjFSA_Data* fsa, f32 updateRate);
s32 Swoop_func_1E74(Object* self, ObjFSA_Data* fsa, f32 updateRate);
s32 Swoop_func_2880(Object* self, ObjFSA_Data* fsa, f32 updateRate);
s32 Swoop_func_2A94(Object* self, ObjFSA_Data* fsa, f32 updateRate);
s32 Swoop_func_2BC4(Object* self, ObjFSA_Data* fsa, f32 updateRate);
s32 Swoop_func_2CFC(Object* self, ObjFSA_Data* fsa, f32 updateRate);
s32 Swoop_func_2058(Object* self, ObjFSA_Data* fsa, f32 updateRate);

s32 Swoop_func_2E64(Object* self, ObjFSA_Data* fsa, f32 updateRate);


// offset: 0x0 | func: 0
#if 1
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/235_Swoop/Swoop_func_0.s")
#else
void Swoop_func_0(void) {
    bss_0[0] = Swoop_func_1CC0;
    bss_0[1] = Swoop_func_1E74;
    bss_0[2] = Swoop_func_2880;
    bss_0[3] = Swoop_func_2A94;
    bss_0[4] = Swoop_func_2BC4;
    bss_0[5] = Swoop_func_2CFC;
    bss_0[6] = Swoop_func_2058;

    bss_1C[0] = Swoop_func_2E64;
}
#endif

// offset: 0x80 | ctor
#if 1
void Swoop_ctor(void* dll);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/235_Swoop/Swoop_ctor.s")
#else
void Swoop_ctor(void* dll) {
    Swoop_func_0();
}
#endif

// offset: 0xC0 | dtor
void Swoop_dtor(void* dll) { }

// offset: 0xCC | func: 1 | export: 0
void Swoop_obj_Setup(Object* self, Baddie_Setup* setup, s32 reset) {
    Baddie* baddie;
    u8 baddieFlag;
    Swoop_Data* objdata;

    baddie = self->data;
    baddieFlag = 0x16;
    if (reset != 0) {
        baddieFlag |= 1;
    }
    if (!(setup->unk2B & 0x20)) {
        baddieFlag |= 8;
    }
    gDLL_33_BaddieControl->vtbl->setup(self, setup, baddie, 7, 1, 0x108, baddieFlag, 20.0f);
    self->animCallback = NULL;
    objAnimSet(self, 0, 1.0f, 0);
    objdata = baddie->objdata;
    bzero(objdata, sizeof(Swoop_Data));
    objdata->unk8C_0 = 1;
    objdata->unk7E = 0;
    objdata->unk8C_2 = 0;
    objdata->unk4 = 10.0f;
    objdata->unk18.x = -666.666f;
    objdata->unk10 = 1000000.0f;
    objdata->unk82 = 0;
    baddie->fsa.state = 0;
    baddie->fsa.aiState = 0;
    baddie->fsa.flags |= OBJFSA_Disable_Physics;
    baddie->fsa.hitpoints = 12;
    baddie->unk3B6 = 0;
    baddie->unk3B4 = 0;
    baddie->fsa.unk4.mode = 0;
    func_800267A4(self);
}

// offset: 0x230 | func: 2
static void Swoop_func_230(Object* self, Swoop_Data* objdata) {
    Object* sender;
    u32 mesgID;
    ObjMesg mesgArg;

    mesgArg = NULL;
    while (objRecvMesg(self, &mesgID, &sender, &mesgArg) != 0) {
        if (sender->id == OBJ_TriggerCylinder) {
            switch (mesgID) {
            case 0x80:
                objdata->unk8C_2 = 1;
                break;
            case 0x81:
                objdata->unk8C_2 = 0;
                break;
            }
        }
    }
}

// offset: 0x344 | func: 3
static void Swoop_func_344(s32 arg0, SRT* arg1, Object* self) {
    s32 var_s0;

    if (self != NULL) {
        if (arg0 > 3) {
            arg0 = 3;
        }
        arg1->scale = data_20[arg0];
        gDLL_17_partfx->vtbl->spawn(self, PARTICLE_323, arg1, PARTFXFLAG_200000 | PARTFXFLAG_1, -1, NULL);
        arg1->transl.x -= self->srt.transl.x;
        arg1->transl.y -= self->srt.transl.y;
        arg1->transl.z -= self->srt.transl.z;
        arg1->scale = data_20[arg0];
        var_s0 = 4;
        while (var_s0--) {
            gDLL_17_partfx->vtbl->spawn(self, PARTICLE_324, arg1, PARTFXFLAG_2, -1, NULL);
        }
    }
}

// offset: 0x494 | func: 4 | export: 1
void Swoop_obj_Control(Object* self) {
    Baddie_Setup* setup;
    Baddie* baddie;
    Swoop_Data* objdata;
    Object* temp_a0;
    f32 dist;
    SRT sp4C;

    baddie = self->data;
    setup = (Baddie_Setup*)self->setup;
    objdata = baddie->objdata;
    dist = 1000000.0f;
    if (objdata->unk74 == NULL) {
        objdata->unk74 = objFindClosestObject(self, OBJ_DR_HighTop, &dist);
    }
    if (objdata->unk78 == NULL) {
        objdata->unk78 = objGetPlayer();
    }
    if (self->unkDC == 0) {
        if (self->unkE0 == 0) {
            self->srt.transl.x = setup->base.x;
            self->srt.transl.y = setup->base.y;
            self->srt.transl.z = setup->base.z;
            gDLL_3_Animation->vtbl->start_obj_sequence(setup->unk2E, self, -1);
            self->unkE0 = 1;
            return;
        }
        objdata->unk8C_1 = objAnimAdvance(self, objdata->unk0, gUpdateRateF, NULL);
        if (!(baddie->unk3B0 & 0x20)) {
            gDLL_33_BaddieControl->vtbl->func14(self, &baddie->fsa, &baddie->unk3B2, -1, -1, baddie->unk3A6, baddie->unk3A4);
        }
        Swoop_func_230(self, objdata);
        if (baddie->fsa.hitpoints > 0) {
            if (gDLL_33_BaddieControl->vtbl->check_hit(self, &baddie->fsa, &baddie->unk34C, baddie->unk39E, NULL, data_0, 0, &baddie->unk3A8, &sp4C) != 0) {
                temp_a0 = objdata->unk78->linkedObject;
                Swoop_func_344(((DLL_IWeapon*)temp_a0->dll)->vtbl->func19(temp_a0), &sp4C, self);
            }
        } else {
            if ((baddie->fsa.state != 5) && (baddie->fsa.state != 4)) {
                gDLL_18_objfsa->vtbl->SetState(self, &baddie->fsa, 4);
                objdata->unk8C_0 = 1;
                baddie->fsa.target = NULL;
            }
        }
        gDLL_33_BaddieControl->vtbl->func10(self, &baddie->fsa, 0.0f, -1);
        baddie->unk3AC = self->animObj;
        self->animObj = NULL;
        gDLL_18_objfsa->vtbl->Tick(self, &baddie->fsa, gUpdateRateF, gUpdateRateF, bss_0, bss_1C);
        self->animObj = baddie->unk3AC;
    }
}

// offset: 0x7CC | func: 5 | export: 2
void Swoop_obj_Update(Object* self) {
    ObjectHitInfo* hit = self->objhitInfo;
    
    if (hit->unk9D != 0) {
        self->srt.transl.x = hit->unk34;
        self->srt.transl.y = hit->unk38;
        self->srt.transl.z = hit->unk3C;
        self->opacity = 0;
        self->velocity.x = 0.0f;
        self->velocity.y = 0.0f;
        self->velocity.z = 0.0f;
        func_800267A4(self);
    }
}

// offset: 0x840 | func: 6
static void Swoop_func_840(Gfx** gdl, Vtx** vtxs, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    Gfx* dl;
    Vtx* vtx;
    s32 i;

    dl = *gdl;
    vtx = *vtxs;
    gSPVertex(dl++, OS_PHYSICAL_TO_K0(vtx), 4, 0);
    vtx += 4; // @bug? shouldn't this be done after setting the vertices?
    i = 4;
    while (i--) {
        vtx[i].v.cn[0] = 255;
        vtx[i].v.cn[1] = 255;
        vtx[i].v.cn[2] = 0;
        vtx[i].v.cn[3] = 127;
        vtx[i].v.flag = 0;
    }
    vtx[0].v.ob[0] = arg2;
    vtx[0].v.ob[1] = arg3;
    vtx[0].v.ob[2] = arg4;

    vtx[1].v.ob[0] = arg5;
    vtx[1].v.ob[1] = arg6;
    vtx[1].v.ob[2] = arg7;
    
    vtx[2].v.ob[0] = arg2;
    vtx[2].v.ob[1] = arg3 + 10.0f;
    vtx[2].v.ob[2] = arg4;
    
    vtx[3].v.ob[0] = arg5;
    vtx[3].v.ob[1] = arg6 + 10.0f;
    vtx[3].v.ob[2] = arg7;
    dlTriangles(&dl, data_28, ARRAYCOUNT(data_28));
    *gdl = dl;
    *vtxs = vtx;
}

// offset: 0x9AC | func: 7
f32 Swoop_func_9AC(f32* arg0, f32* arg1, f32* arg2, f32* arg3, s32 arg4) {
    s32 var_s0;
    f32 temp_fs0;
    f32 temp_fs2;
    f32 temp_fv0;
    s32 _pad;
    f32 sp88;
    f32 var_fs4;
    f32 sp80;
    f32 var_fs5;
    f32 var_fs1;

    sp88 = 0.0f;
    var_fs1 = 0.0f;
    var_fs4 = splinePos(arg0[0], arg1[0], arg2[0], arg3[0], 0.0f);
    sp80 = splinePos(arg0[1], arg1[1], arg2[1], arg3[1], 0.0f);
    var_fs5 = splinePos(arg0[2], arg1[2], arg2[2], arg3[2], 0.0f);
    var_s0 = arg4;
    while (var_s0--) {
        var_fs1 += 1.0f / (f32) arg4;
        temp_fs0 = splinePos(arg0[0], arg1[0], arg2[0], arg3[0], var_fs1);
        temp_fs2 = splinePos(arg0[1], arg1[1], arg2[1], arg3[1], var_fs1);
        temp_fv0 = splinePos(arg0[2], arg1[2], arg2[2], arg3[2], var_fs1);
        sp88 += sqrtf(SQ(temp_fs0 - var_fs4) + SQ(temp_fs2 - sp80) + SQ(temp_fv0 - var_fs5));
        var_fs4 = temp_fs0;
        var_fs5 = temp_fv0;
    }
    return sp88;
}

// offset: 0xB9C | func: 8
void Swoop_func_B9C(Gfx** gdl, Mtx** mtxs, Vtx** vtxs, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12, f32 arg13, f32 arg14) {
    Gfx* spD4;
    Vtx* spD0;
    Camera* temp_v0;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fs1;
    f32 temp_ft5;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 var_fs2;
    f32 var_fs4;
    f32 var_fs5;
    f32 spA0;
    s32 var_s0;
    s32 var_s3;
    f32 sp74;
    SRT sp7C;

    spD4 = *gdl;
    spD0 = *vtxs;
    temp_v0 = camGetMain();
    temp_fv0 = temp_v0->srt.transl.x - arg6;
    temp_fv1 = temp_v0->srt.transl.f[1] - arg7;
    temp_fa1 = temp_v0->srt.transl.f[2] - arg8;
    temp_ft5 = 6000.0f / sqrtf((temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1) + (temp_fa1 * temp_fa1));
    sp7C.yaw = 0;
    sp7C.pitch = 0;
    sp7C.roll = 0;
    sp7C.scale = 1.0f;
    sp7C.transl.x = 0.0f;
    sp7C.transl.y = 0.0f;
    sp7C.transl.z = 0.0f;
    var_s3 = (s32) temp_ft5;
    camSetupObjectSRTMatrix(&spD4, mtxs, &sp7C, 1.0f, 0, NULL);
    Swoop_func_840(&spD4, &spD0, arg6 - 20.0f, arg7, arg8, arg6 + 20.0f, arg7, arg8);
    Swoop_func_840(&spD4, &spD0, arg6, arg7, arg8 - 20.0f, arg6, arg7, arg8 + 20.0f);
    if (var_s3 < 2) {
        var_s3 = 2;
    }
    var_fs2 = 0.0f;
    if (var_s3 > 16) {
        var_s3 = 16;
    }
    var_fs4 = splinePos(arg3, arg6, arg9, arg12, 0.0f);
    var_fs5 = splinePos(arg4, arg7, arg10, arg13, 0.0f);
    spA0 = splinePos(arg5, arg8, arg11, arg14, 0.0f);
    sp74 = 1.0f / (f32) var_s3;
    var_s0 = var_s3;
    while (var_s0--) {
        var_fs2 += sp74;
        temp_fs0 = splinePos(arg3, arg6, arg9, arg12, var_fs2);
        temp_fs1 = splinePos(arg4, arg7, arg10, arg13, var_fs2);
        temp_fv0_2 = splinePos(arg5, arg8, arg11, arg14, var_fs2);
        Swoop_func_840(&spD4, &spD0, var_fs4, var_fs5, spA0, temp_fs0, temp_fs1, temp_fv0_2);
        var_fs4 = temp_fs0;
        var_fs5 = temp_fs1;
        spA0 = temp_fv0_2;
    }
    *gdl = spD4;
    *vtxs = spD0;
}

// offset: 0xF0C | func: 9 | export: 3
#if 1
void Swoop_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility);
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/235_Swoop/Swoop_obj_Print.s")
#else
void Swoop_obj_Print(Object* self, Gfx** gdl, Mtx** mtxs, Vtx** vtxs, DLTri** pols, s8 visibility) {
    Baddie* baddie;
    Swoop_Data* objdata;
    ModelInstance* modelInst;
    MtxF* mtxA;
    MtxF* mtxB;
    Vec3f v;
    s8 bone;
    f32* sp70[7];
    s32 i;

    baddie = self->data;
    objdata = baddie->objdata;
    
    if ((visibility != 0) && (self->unkDC == 0)) {
        objprintDrawModel(self, gdl, mtxs, vtxs, pols, 1.0f);
        
        sp70[0] = objdata->unk30;
        sp70[1] = objdata->unk3C;
        sp70[2] = objdata->unk48;
        sp70[3] = objdata->unk24;
        sp70[4] = objdata->unk54;
        sp70[5] = objdata->unk3C;
        sp70[6] = objdata->unk60;
        
        dlSetPrimColor(gdl, 255, 255, 0, 127);
        texDPTextures(gdl, NULL, NULL, 0x80000406, 0, 0, 1);
        
        for (i = 0; i < 4; i++) {
            Swoop_func_B9C(gdl, mtxs, vtxs, 
                sp70[i + 0][0], sp70[i + 0][1], sp70[i + 0][2], 
                sp70[i + 1][0], sp70[i + 1][1], sp70[i + 1][2], 
                sp70[i + 2][0], sp70[i + 2][1], sp70[i + 2][2], 
                sp70[i + 3][0], sp70[i + 3][1], sp70[i + 3][2]);
        }

        modelInst = self->modelInsts[self->modelInstIdx];
        bone = self->def->pAttachPoints[0].bones[self->modelInstIdx];
        mtxA = (MtxF *)&((f32 **)modelInst->matrices[modelInst->unk34 & 1])[bone << 4];
        bone = self->def->pAttachPoints[1].bones[self->modelInstIdx];
        mtxB = (MtxF *)&((f32 **)modelInst->matrices[modelInst->unk34 & 1])[bone << 4];

        v.x = 0.5f * (mtxA->m[3][0] + mtxB->m[3][0]) + gWorldX;
        v.y = 0.5f * (mtxA->m[3][1] + mtxB->m[3][1]);
        v.z = 0.5f * (mtxA->m[3][2] + mtxB->m[3][2]) + gWorldZ;

        v.x -= self->srt.transl.x;
        v.y -= self->srt.transl.y;
        v.z -= self->srt.transl.z;

        objdata->unk18.x = self->srt.transl.x + ((v.x) * 1.8f);
        objdata->unk18.y = self->srt.transl.y + ((v.y) * 1.8f);
        objdata->unk18.z = self->srt.transl.z + ((v.z) * 1.8f);
    }
}
#endif

// offset: 0x11D4 | func: 10 | export: 4
void Swoop_obj_Free(Object* self, s32 onlySelf) {
    Baddie* baddie = self->data;

    objFreeObjectType(self, OBJTYPE_Baddie);
    if (self->linkedObject != NULL) {
        objFreeObject(self->linkedObject);
        self->linkedObject = NULL;
    }
    gDLL_33_BaddieControl->vtbl->free(self, baddie, 0x20);
}

// offset: 0x1278 | func: 11 | export: 5
u32 Swoop_obj_GetModelFlags(Object* self) {
    return MODFLAGS_1 | MODFLAGS_8;
}

// offset: 0x1288 | func: 12 | export: 6
u32 Swoop_obj_GetDataSize(Object* self, u32 offsetAddr) {
    return sizeof(Baddie) + sizeof(Swoop_Data);
}

// offset: 0x129C | func: 13
static void Swoop_func_129C(Object* self, Baddie* baddie, Swoop_Data* objdata, s32 arg3) {
    s32 _pad;
    UnkCurvesStruct* sp58;
    CurvesStruct* temp;
    s32 _pad2;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s32 new_var;
    s16 var_a2;

    sp58 = baddie->unk3F8;
    temp = &sp58->unk0;
    if (objdata->unk8C_0) {
        gDLL_26_Curves->vtbl->func_4288(baddie->unk3F8, self, 500.0f, data_1C, -1);
        baddie->unk3B2 |= 8;
    }
    if (baddie->unk3B2 & 8) {
        sp4C = temp->unk68.x - self->srt.transl.x;
        sp44 = temp->unk68.z - self->srt.transl.z;
        if (((curves_func_800053B0(temp, 50.0f / sqrtf(SQ(sp4C) + SQ(sp44))) != 0) || (temp->unk10 != 0)) 
                && (gDLL_26_Curves->vtbl->func_4704(sp58) != 0)) {
            gDLL_26_Curves->vtbl->func_4288(baddie->unk3F8, self, 500.0f, data_1C, -1);
        }
        sp4C = temp->unk68.x - self->srt.transl.x;
        sp48 = temp->unk68.y - self->srt.transl.y;
        sp44 = temp->unk68.z - self->srt.transl.z;
        baddie->fsa.flags |= OBJFSA_Disable_Upright;
        new_var = Arctanf(sp4C, sp44);
        var_a2 = mathDiffAngle(self->srt.yaw, new_var) >> 3;
        if (var_a2 > 0x800) {
            var_a2 = 0x800;
        } else if (var_a2 < -0x800) {
            var_a2 = -0x800;
        }
        objdata->unk7C = self->srt.yaw + var_a2;
        objdata->unk7E = -(mathDiffAngle(self->srt.yaw, objdata->unk7C) * 0x10);
        if (gUpdateRate < objdata->unk8B) {
            objdata->unk8B -= gUpdateRate;
            objdata->unk80 = -0x2000;
        } else {
            objdata->unk8B = 0;
            objdata->unk80 = -Arctanf(sp48, sqrtf(sp4C * sp4C * sp44 * sp44));
        }
        self->srt.yaw = objdata->unk7C;
        self->srt.roll += (objdata->unk7E - self->srt.roll) >> 4;
        self->srt.pitch += (objdata->unk80 - self->srt.pitch) >> 5;
        self->velocity.x = Cosf(-self->srt.pitch) * Sinf(self->srt.yaw) * objdata->unk4;
        self->velocity.y = Sinf(-self->srt.pitch) * objdata->unk4;
        self->velocity.z = Cosf(-self->srt.pitch) * Cosf(self->srt.yaw) * objdata->unk4;
        objdata->unk4 += self->velocity.y * -0.02f;
        if (objdata->unk4 > 10.0f) {
            objdata->unk4 -= 0.5f;
        }
    }
    if (arg3 != 0) {
        func_80026128(self, 0xA, 1, -1);
        self->objhitInfo->unk5D = 0xA;
        self->objhitInfo->unk5E = 1;
        func_80028D2C(self);
    }
    objMove(self, self->velocity.x, self->velocity.y, self->velocity.z);
}

// offset: 0x1714 | func: 14
static s32 Swoop_func_1714(Object* self, Baddie* baddie, Swoop_Data* objdata) {
    Vec3f sp24;

    if (objdata->unk18.x == -666.666f) {
        return 0;
    }
    objdata->unk14 = objdata->unk10;
    sp24.f[0] = objdata->unk18.x - objdata->unk24[0];
    sp24.f[1] = objdata->unk18.y - objdata->unk24[1];
    sp24.f[2] = objdata->unk18.z - objdata->unk24[2];
    objdata->unk10 = sqrtf(SQ(sp24.f[0]) + SQ(sp24.f[1]) + SQ(sp24.f[2]));
    return objdata->unk14 < objdata->unk10;
}

// offset: 0x17F0 | func: 15
static s32 Swoop_func_17F0(Object* self, Baddie* baddie, Swoop_Data* objdata, f32* arg3) {
    s32 _pad;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 var_fv0;
    s16 var_v1;
    s32 temp;

    sp44 = arg3[0] - objdata->unk18.x;
    sp40 = arg3[1] - objdata->unk18.y;
    sp3C = arg3[2] - objdata->unk18.z;
    sp48 = sqrtf((sp44 * sp44) + (sp3C * sp3C));
    baddie->fsa.flags |= 0x4000;
    temp = Arctanf(sp44, sp3C);
    var_v1 = mathDiffAngle(self->srt.yaw, temp) & 0xFFFF;
    var_fv0 = (objdata->unk10 * (1.0f / 700.0f));
    var_fv0 = 1.0f - (0.9375f * var_fv0);
    if (var_fv0 < 0.0625f) {
        var_fv0 = 0.0625f;
    } else if (var_fv0 > 1.0f) {
        var_fv0 = 1.0f;
    }
    var_v1 = (s16) (var_v1 * var_fv0);
    
    if (1){} // @fake
    
    if (var_v1 > 0x400) {
        var_v1 = 0x400;
    } else if (var_v1 < -0x400) {
        var_v1 = -0x400;
    }
    objdata->unk7C = self->srt.yaw + var_v1;
    objdata->unk7E = -(mathDiffAngle(self->srt.yaw, objdata->unk7C) * 0x10);
    objdata->unk80 = -Arctanf(sp40, sp48);
    self->srt.yaw = objdata->unk7C;
    self->srt.roll += (objdata->unk7E - self->srt.roll) >> 4;
    self->srt.pitch = objdata->unk80;
    if (objdata->unk10 < 350.0f) {
        var_fv0 = objdata->unk10 * (1.0f / 350.0f);
        self->srt.roll *= var_fv0;
        objdata->unk8C_4 = 1;
    }
    if ((objdata->unk8C_4) && (objdata->unk14 < objdata->unk10)) {
        gDLL_18_objfsa->vtbl->SetState(self, &baddie->fsa, 0);
        objdata->unk8C_0 = 1;
        objdata->unk82 = 0x12C;
        baddie->fsa.target = NULL;
    }
    self->velocity.x = Cosf(-self->srt.pitch) * Sinf(self->srt.yaw) * objdata->unk4;
    self->velocity.y = Sinf(-self->srt.pitch) * objdata->unk4;
    self->velocity.z = Cosf(-self->srt.pitch) * Cosf(self->srt.yaw) * objdata->unk4;
    objdata->unk4 += self->velocity.y * -0.02f;
    if (objdata->unk4 < 17.0f) {
        objdata->unk4 += 0.5f;
    }
    objMove(self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (Swoop_func_1714(self, baddie, objdata) != 0) {
        return 1;
    }

    return 0;
}

// offset: 0x1BE0 | func: 16
static void Swoop_func_1BE0(Object* self, Baddie* baddie, Swoop_Data* objdata, s32 arg3) {
    if (arg3 != 0) {
        func_80026128(self, 0xA, 1, -1);
        self->objhitInfo->unk5D = 0xA;
        self->objhitInfo->unk5E = 1;
        func_80028D2C(self);
    }
    self->velocity.y += 0.1f;
    self->velocity.x *= 0.98f;
    self->velocity.y *= 0.98f;
    self->velocity.z *= 0.98f;
    objMove(self, self->velocity.x, self->velocity.y, self->velocity.z);
}

// offset: 0x1CC0 | func: 17
s32 Swoop_func_1CC0(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    Swoop_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 0;
    objdata->unk8B = 0;
    Swoop_func_129C(self, baddie, objdata, 1);
    if (objdata->unk8C_0) {
        objdata->unk8C_0 = 0;
        baddie->unk3B4 = 0;
        baddie->unk3B6 = 0;
        objdata->unk0 = 0.007f;
        func_8002674C(self);
        objAnimSet(self, 0, 0.0f, 0);
    }
    if (objdata->unk82 != 0) {
        if (gUpdateRate < objdata->unk82) {
            objdata->unk82 -= gUpdateRate;
        } else {
            objdata->unk82 = 0;
        }
    } else {
        if (mainGetBits(BIT_779) == 0) {
            mainSetBits(BIT_779, 1);
            gDLL_18_objfsa->vtbl->SetState(self, fsa, 1);
            fsa->target = objdata->unk78;
        } else {
            gDLL_18_objfsa->vtbl->SetState(self, fsa, 6);
            fsa->target = objdata->unk74;
        }
        objdata->unk8C_0 = 1;
    }
    return 0;
}

// offset: 0x1E74 | func: 18
s32 Swoop_func_1E74(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    Swoop_Data* objdata;
    f32 temp_fv0;
    f32 temp_fv1;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 1;
    if (objdata->unk8C_0) {
        objdata->unk8C_0 = 0;
        objdata->unk8C_4 = 0;
        objdata->unk0 = 0.01f;
        objdata->unk88 = mathRnd(240, 420);
        objdata->unk8 = self->globalPosition.y;
        temp_fv0 = self->globalPosition.x - fsa->target->globalPosition.x;
        temp_fv1 = self->globalPosition.z - fsa->target->globalPosition.z;
        objdata->unkC = sqrtf(SQ(temp_fv0) + SQ(temp_fv1));
        objAnimSet(self, 6, 0.0f, 0);
    }
    objdata->unk24[0] = objdata->unk78->globalPosition.x;
    objdata->unk24[1] = objdata->unk78->globalPosition.y;
    objdata->unk24[2] = objdata->unk78->globalPosition.z;
    Swoop_func_17F0(self, baddie, objdata, objdata->unk24);
    if (objdata->unk8C_2 == 0) {
        gDLL_18_objfsa->vtbl->SetState(self, fsa, 0);
        objdata->unk8C_0 = 1;
        fsa->target = NULL;
    }
    if (objdata->unk10 < 20.0f) {
        gDLL_18_objfsa->vtbl->SetState(self, fsa, 2);
        objdata->unk8C_0 = 1;
    }
    return 0;
}

// offset: 0x2058 | func: 19
#if 1
#pragma GLOBAL_ASM("asm/nonmatchings/dlls/objects/235_Swoop/Swoop_func_2058.s")
#else
s32 Swoop_func_2058(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    void* spB4;
    void* spB0;
    void* spAC;
    void* spA8;
    f32 sp8C;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    void* sp6C;
    Object* temp_s1;
    f32 temp_fa1;
    f32 temp_fs1;
    f32 temp_fs1_2;
    f32 temp_fs2;
    f32 temp_fs3;
    f32 temp_ft5;
    f32 temp_fv0;
    s16 temp_s2;
    s16 temp_v0_2;
    s16 temp_v1_3;
    s32 temp_t2;
    s32 temp_t4_2;
    s32 var_fp;
    s8 temp_t4;
    s8 temp_t6;
    s8 temp_v1;
    u8 temp_t9;
    Swoop_Data* temp_s0;
    void* temp_s7;
    void* temp_v0;
    void* temp_v1_2;

    baddie = self->data;
    temp_s0 = baddie->objdata;
    var_fp = 0;
    temp_s1 = temp_s0->unk74;
    fsa->unk341 = 1;
    temp_s7 = temp_s0 + 0x24;
    (*temp_s1->dll)->unk20(temp_s1, temp_s7);
    temp_s0->unk28 = (f32) (temp_s0->unk28 + 95.0f);
    if (((u32) temp_s0->unk8C >> 0x1F) != 0) {
        temp_t4 = (u8) temp_s0->unk8C & 0xFF7F;
        temp_t6 = temp_t4 & 0xF7;
        temp_s0->unk8C = temp_t4;
        temp_s0->unk8C = temp_t6;
        temp_s0->unk8C = (s8) (temp_t6 & 0xF8);
        temp_s0->unk70 = 0.0f;
        temp_s0->unk6C = 3.0f;
        temp_s2 = temp_s1->srt.yaw + 0x8000;
        temp_s0->unk84 = (s16) (temp_s2 + (mathDiffAngle((s32) temp_s2, (s32) Arctanf(self->globalPosition.x - temp_s0->unk24, self->globalPosition.f[2] - temp_s0->unk2C)) / 2));
        temp_s0->unk86 = (s16) (mathRnd(-0x800, 0x800) + temp_s2 + 0x8000);
        temp_s0->unk3C = (f32) self->globalPosition.x;
        temp_s0->unk40 = (f32) self->globalPosition.f[1];
        temp_s0->unk44 = (f32) self->globalPosition.f[2];
        temp_s0->unk30 = (f32) (self->globalPosition.x - (self->velocity.x * 20.0f));
        temp_s0->unk34 = (f32) (self->globalPosition.f[1] - (self->velocity.f[1] * 20.0f));
        temp_s0->unk38 = (f32) (self->globalPosition.f[2] - (self->velocity.f[2] * 20.0f));
        temp_s0->unk60 = (f32) (self->globalPosition.x + (self->velocity.x * 20.0f));
        temp_s0->unk64 = (f32) (self->globalPosition.f[1] + (self->velocity.f[1] * 20.0f));
        temp_s0->unk68 = (f32) (self->globalPosition.f[2] + (self->velocity.f[2] * 20.0f));
        if (self->curModAnimId != 0) {
            objAnimSet(self, 0, 0.0f, 0U);
            temp_s0->unk0 = 0.007f;
        }
    }
    temp_ft5 = Sinf((s32) temp_s0->unk84) * 250.0f;
    temp_s0->unk4C = (f32) temp_s0->unk28;
    temp_s0->unk48 = (f32) (temp_ft5 + temp_s0->unk24);
    temp_v0 = temp_s0->unk78;
    temp_s0->unk50 = (f32) ((Cosf((s32) temp_s0->unk84) * 250.0f) + temp_s0->unk2C);
    temp_s0->unk54 = (f32) temp_v0->unk18;
    temp_s0->unk58 = (f32) (temp_v0->unk1C + 25.0f + 60.0f);
    temp_s0->unk5C = (f32) temp_v0->unk20;
loop_4:
    if (temp_s0->unk70 >= 1.0f) {
        var_fp = 1;
loop_6:
        temp_t9 = (u8) temp_s0->unk8C;
        temp_v1 = ((temp_t9 + 1) & 7) | (temp_t9 & 0xFFF8);
        temp_t4_2 = temp_v1 & 7;
        temp_s0->unk70 = (f32) (temp_s0->unk70 - 1.0f);
        temp_s0->unk8C = temp_v1;
        switch (temp_t4_2) {                        /* switch 1; irregular */
        case 2:                                     /* switch 1 */
            func_8002635C(temp_s0->unk74, NULL, 0xF, 1, 0);
        default:                                    /* switch 1 */
            if (!(temp_s0->unk70 >= 1.0f)) {
                goto block_12;
            }
            goto loop_6;
        case 4:                                     /* switch 1 */
            gDLL_18_objfsa->vtbl->SetState(self, fsa, 0);
            temp_s0->unk8C = (s8) ((u8) temp_s0->unk8C | 0x80);
            temp_s0->unk82 = 0x12C;
            return 0;
        }
    } else {
block_12:
        temp_t2 = (u8) temp_s0->unk8C & 7;
        switch (temp_t2) {                          /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            spA8 = temp_s0 + 0x30;
            spAC = temp_s0 + 0x3C;
            spB0 = temp_s0 + 0x48;
            spB4 = temp_s7;
            break;
        case 1:                                     /* switch 2 */
            if (temp_s0->unk70 < 0.75f) {
                temp_v0_2 = self->curModAnimId;
                if ((temp_v0_2 != 4) && (temp_v0_2 != 5)) {
                    objAnimSet(self, 4, 0.0f, 0U);
                    temp_s0->unk0 = 0.007f;
                }
            } else if (self->curModAnimId != 6) {
                objAnimSet(self, 6, 0.0f, 0U);
                temp_s0->unk0 = 0.01f;
            }
            spA8 = temp_s0 + 0x3C;
            spAC = temp_s0 + 0x48;
            spB0 = temp_s7;
            spB4 = temp_s0 + 0x54;
            break;
        case 2:                                     /* switch 2 */
            spA8 = temp_s0 + 0x48;
            spAC = temp_s7;
            spB0 = temp_s0 + 0x54;
            spB4 = temp_s0 + 0x3C;
            break;
        case 3:                                     /* switch 2 */
            temp_v1_2 = temp_s0 + 0x60;
            if (self->curModAnimId != 0) {
                sp6C = temp_v1_2;
                objAnimSet(self, 0, 0.0f, 0U);
                temp_s0->unk0 = 0.007f;
            }
            spA8 = temp_s7;
            spAC = temp_s0 + 0x54;
            spB0 = temp_s0 + 0x3C;
            spB4 = temp_v1_2;
            break;
        }
        if (var_fp == 0) {
            sp84 = splinePos(spA8->unk0, spAC->unk0, spB0->unk0, spB4->unk0, temp_s0->unk70);
            sp80 = splinePos(spA8->unk4, spAC->unk4, spB0->unk4, spB4->unk4, temp_s0->unk70);
            sp7C = splinePos(spA8->unk8, spAC->unk8, spB0->unk8, spB4->unk8, temp_s0->unk70);
        }
        temp_fs1 = temp_s0->unk6C * gUpdateRateF;
        temp_s0->unk70 = (f32) (temp_s0->unk70 + (temp_fs1 / Swoop_func_9AC(spA8, spAC, spB0, spB4, 8)));
        if (!(temp_s0->unk70 >= 1.0f) || (var_fp != 0)) {
            if (self->animProgress == 1.0f) {
                temp_v1_3 = self->curModAnimId;
                switch (temp_v1_3) {                /* switch 3; irregular */
                case 4:                             /* switch 3 */
                    objAnimSet(self, 5, 0.0f, 0U);
                    temp_s0->unk0 = 0.007f;
                    break;
                case 6:                             /* switch 3 */
                    objAnimSet(self, 0, 0.0f, 0U);
                    temp_s0->unk0 = 0.007f;
                    break;
                }
            }
            temp_fs3 = splinePos(spA8->unk0, spAC->unk0, spB0->unk0, spB4->unk0, temp_s0->unk70);
            temp_fs1_2 = splinePos(spA8->unk4, spAC->unk4, spB0->unk4, spB4->unk4, temp_s0->unk70);
            temp_fv0 = splinePos(spA8->unk8, spAC->unk8, spB0->unk8, spB4->unk8, temp_s0->unk70);
            sp8C = temp_fv0;
            self->velocity.x = temp_fs3 - self->srt.transl.x;
            self->velocity.f[2] = temp_fv0 - self->srt.transl.f[2];
            temp_fa1 = temp_fv0 - sp7C;
            temp_fs2 = temp_fs3 - sp84;
            self->srt.yaw = Arctanf(temp_fs2, temp_fa1);
            self->velocity.f[1] = temp_fs1_2 - self->srt.transl.f[1];
            self->srt.pitch = -Arctanf(temp_fs1_2 - sp80, sqrtf((temp_fs2 * temp_fs2) + (temp_fa1 * temp_fa1)));
            self->srt.roll = 0;
            self->srt.transl.x = temp_fs3;
            self->srt.transl.f[1] = temp_fs1_2;
            self->srt.transl.f[2] = sp8C;
            return 0;
        }
        goto loop_4;
    }
}
#endif

// offset: 0x2880 | func: 20
s32 Swoop_func_2880(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    Swoop_Data* objdata;
    ObjFSA_Data* targetFsa;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 1;
    if (objdata->unk8C_0) {
        objdata->unk8C_0 = 0;
        objdata->unk8B = 0x3C;
        if (dll_player(fsa->target)->Func35(fsa->target) != 0) {
            dll_player(fsa->target)->Func33(fsa->target, 1);
        } else {
            fsa->target = NULL;
            gDLL_18_objfsa->vtbl->SetState(self, fsa, 0);
            objdata->unk8C_0 = 1;
        }
    }
    Swoop_func_129C(self, baddie, objdata, 0);
    if (fsa->target != NULL) {
        Object* target;
        target = fsa->target;
        target->srt.transl.x = objdata->unk18.x;
        target->srt.transl.y = objdata->unk18.y;
        target->srt.transl.z = objdata->unk18.z;
        target->srt.yaw = self->srt.yaw;
        target->srt.pitch = self->srt.pitch;
        target->srt.roll = self->srt.roll;
        target->velocity.x = 0.0f;
        target->velocity.y = 0.0f;
        target->velocity.z = 0.0f;
        targetFsa = target->data;
        targetFsa->speed = 0.0f;
        targetFsa->unk27C = 0.0f;
        targetFsa->unk278 = 0.0f;
    }
    if (objdata->unk8C_1) {
        objdata->unk0 = 0.02f;
        objAnimSet(self, 0, 1.0f, 0);
    }
    if (gUpdateRate < objdata->unk88) {
        objdata->unk88 -= gUpdateRate;
    } else {
        gDLL_18_objfsa->vtbl->SetState(self, fsa, 3);
        objdata->unk88 = 0;
        objdata->unk8C_0 = 1;
    }
    return 0;
}

// offset: 0x2A94 | func: 21
s32 Swoop_func_2A94(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    Swoop_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 0;
    if (objdata->unk8C_0) {
        objdata->unk8C_0 = 0;
        objdata->unk0 = 0.007f;
        objAnimSet(self, 0, 0.0f, 0);
        // TODO: this could also possibly be a DR high top?
        dll_player(fsa->target)->Func33(fsa->target, 0);
    }
    Swoop_func_129C(self, baddie, objdata, 0);
    if (objdata->unk8C_1) {
        gDLL_18_objfsa->vtbl->SetState(self, fsa, 0);
        objdata->unk8C_0 = 1;
        fsa->target = NULL;
    }
    return 0;
}

// offset: 0x2BC4 | func: 22
s32 Swoop_func_2BC4(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    Swoop_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 0;
    if (objdata->unk8C_0) {
        objdata->unk8C_0 = 0;
        objdata->unk0 = 0.0042f;
        objAnimSet(self, 3, 0.0f, 0);
        func_8002674C(self);
    }
    Swoop_func_1BE0(self, baddie, objdata, 0);
    if ((self->curModAnimId == 3) && (self->animProgress == 1.0f)) {
        gDLL_18_objfsa->vtbl->SetState(self, fsa, 5);
        objdata->unk8C_0 = 1;
        fsa->target = NULL;
    }
    return 0;
}

// offset: 0x2CFC | func: 23
s32 Swoop_func_2CFC(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    Baddie* baddie;
    Swoop_Data* objdata;

    baddie = self->data;
    objdata = baddie->objdata;
    fsa->unk341 = 3;
    if (objdata->unk8C_0) {
        objdata->unk8C_0 = 0;
        gDLL_33_BaddieControl->vtbl->drop_collectable(self, baddie->unk3E0, -1, 0);
        gDLL_18_objfsa->vtbl->SpawnParticles(self, fsa, PARTICLE_3C, 10, 0);
        baddie->unk3B4 = 0;
        if (self->setup == NULL) {
            objFreeObject(self);
        }
        objSendMesgMany(0, OBJMSG_SEND_IGNORE_SENDER | OBJMSG_SEND_ALL, self, MSG_Clear_Target, self);
    }
    Swoop_func_1BE0(self, baddie, objdata, 0);
    if (self->opacity >= (gUpdateRate * 3)) {
        self->opacity -= (gUpdateRate * 3);
    } else {
        self->opacity = 0;
    }
    return 0;
}

// offset: 0x2E64 | func: 24
s32 Swoop_func_2E64(Object* self, ObjFSA_Data* fsa, f32 updateRate) {
    return 0;
}
