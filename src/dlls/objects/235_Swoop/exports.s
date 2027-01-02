.option pic2
.section ".exports"
.global _exports
_exports:

# ctor/dtor
.dword Swoop_ctor
.dword Swoop_dtor

# export table
/*0*/ .dword Swoop_obj_Setup
/*1*/ .dword Swoop_obj_Control
/*2*/ .dword Swoop_obj_Update
/*3*/ .dword Swoop_obj_Print
/*4*/ .dword Swoop_obj_Free
/*5*/ .dword Swoop_obj_GetModelFlags
/*6*/ .dword Swoop_obj_GetDataSize
