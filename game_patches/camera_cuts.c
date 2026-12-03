// Camera cuts, for frame interpolation. RT64 blends the world projection
// between the game's frames; across a cut (a camera reset, copied over by
// another, moved straight to its target) that blend is a frame of the camera
// flying between two places. The host (src/recomp_api.cpp) is told about each
// cut here and leaves that frame's projection unblended.
//
// After Tooie3D's camera identity (patches/camera_identity.c there, itself
// after the Scurvy Dog port's): the same functions, with their C checked
// against the decomp's asm. Pod cameras (a dialogue's, a user camera's) are
// not covered: their overlay has no patch point here yet.
#include "patches.h"

// Host: tooie_camera_event(event, camera, other).
void tooie_camera_event(s32 event, u32 camera, u32 other);
#define CAMERA_CUT 0        // a cut: the next frame is not blended
#define CAMERA_BORN 1       // a new camera (counts as a cut)
#define CAMERA_FREED 2
#define CAMERA_MOVED 3      // the heap moved a camera: camera -> other

void* heap_alloc(s32 size);
void heap_free(void* mem);
void* defrag(void* mem);
void aligned4_memcpy(void* dst, void* src, int length);
void func_800CA5F8(void*, f32, f32, f32);
void func_800CA688(void*, f32, f32, f32);
void func_800CA6C0(void*, f32, f32);
void func_800CA6F0(void*, f32);
f32 func_800139F8(f32);
void func_800CA218(void*, f32);
void func_800CA2A8(void*, f32);
s32 func_800CAF34(void*);
s32 func_800CA440(void*);
extern f32 D_80125970;

// The backup func_800E41CC makes of the current camera, which func_800E4208
// copies back: not a cut.
static u32 backup_source, backup_copy;

// @recomp A copy over a camera is a cut, unless it is the backup's restore.
RECOMP_PATCH void func_800CA314(void* dst, void* src) {
    aligned4_memcpy(dst, src, 0x168);
    if (!((u32)dst == backup_source && (u32)src == backup_copy)) {
        tooie_camera_event(CAMERA_CUT, (u32)dst, 0);
    }
}

// @recomp A new camera.
RECOMP_PATCH void* func_800CA334(void) {
    void* camera = heap_alloc(0x168);
    func_800CA440(camera);
    tooie_camera_event(CAMERA_BORN, (u32)camera, 0);
    return camera;
}

// @recomp A freed camera.
RECOMP_PATCH void func_800CA364(void* camera) {
    heap_free(camera);
    tooie_camera_event(CAMERA_FREED, (u32)camera, 0);
}

// @recomp A camera the heap moves keeps its record.
RECOMP_PATCH void* func_800CA384(void* camera) {
    void* moved = defrag(camera);
    tooie_camera_event(CAMERA_MOVED, (u32)camera, (u32)moved);
    return moved;
}

// @recomp A camera's reset is a cut.
RECOMP_PATCH s32 func_800CA440(void* camera) {
    u8* c = (u8*)camera;
    f32 half_angle;
    s32 result;
    func_800CA5F8(camera, 0.0f, 0.0f, 0.0f);
    func_800CA688(camera, 0.0f, 0.0f, 0.0f);
    func_800CA6C0(camera, 1.0f, 10000.0f);
    func_800CA6F0(camera, 1.0f);
    *(f32*)(c + 0xE4) = 40.0f;
    half_angle = 40.0f * 0.5f;
    *(f32*)(c + 0xF4) = 1.0f / func_800139F8(half_angle);
    *(f32*)(c + 0xE8) = D_80125970;
    func_800CA218(camera, half_angle);
    func_800CA2A8(camera, half_angle);
    result = func_800CAF34(camera);
    tooie_camera_event(CAMERA_CUT, (u32)camera, 0);
    return result;
}

extern void* D_8012D500;
extern void* D_8012D504;

// @recomp The current camera's backup, whose restore is not a cut.
RECOMP_PATCH void func_800E41CC(void) {
    D_8012D504 = func_800CA334();
    func_800CA314(D_8012D504, D_8012D500);
    backup_source = (u32)D_8012D500;
    backup_copy = (u32)D_8012D504;
}

RECOMP_PATCH void func_800E4208(void) {
    func_800CA314(D_8012D500, D_8012D504);
    func_800CA364(D_8012D504);
    D_8012D504 = NULL;
    backup_source = 0;
    backup_copy = 0;
}

s32 func_8010FC38(void*);

// @recomp A camera wrapper's update with the jump flag (+0x19) set moves the
// camera straight to its target: a cut of the wrapper's camera (+0).
RECOMP_PATCH s32 func_8010FD08(void* wrapper) {
    u8* w = (u8*)wrapper;
    s32 result;
    w[0x19] = 1;
    result = func_8010FC38(wrapper);
    tooie_camera_event(CAMERA_CUT, *(u32*)w, 0);
    w[0x19] = 0;
    return result;
}
