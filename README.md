ZLight is a header only library for 3D graphics.

It's focus is depth, light and shadows.

Writen in C99, from scratch, without graphic API.

Inspired by Raylib.

Used in https://nichitaciuprin.itch.io/frostwhite.

![](.gif)

example
--------
Example uses SysWindow for window and SysHelper for basic loop
```c
#include "SysHelper.h"
#include "SysWindow.h"
#include "ZLight.h"

zlvec3 light = { 0, 1, 0 };

void Draw(zlbitmap* bitmap)
{
    ZlBitmapExtDrawPlane(bitmap);
    ZlBitmapExtDrawCube(bitmap, light, (zlvec3){}, (zlvec3){ 0.1f, 0.1f, 0.1f });

    for (int x = -10; x < +10; x++)
    for (int z = -10; z < +10; z++)
    {
        zlvec3 pos = { (float)x, 0, (float)z };
        zlvec3 rot = { (float)x, (float)z, (float)(x+z) };
        zlvec3 scale = { 0.5f, 0.5f, 0.5f };
        ZlBitmapExtDrawCube(bitmap, pos, rot, scale);
    }
}

int main()
{
    zlbitmap* bitmap = ZlBitmapCreate(256, 256);
    SysWindow* window = SysWindowCreate(1000, 250, 512, 512);
    SysWindowSetFormatBw(window);
    SysWindowShow(window);

    float time = 0;

    while (SysWindowExists(window))
    {
        zlvec3 eye = { -1, 1, -2 };
        zlvec3 up = { 0, 1, 0 };
        zlvec3 target = { 0, 1, 0 };

        light = (zlvec3){ sinf(time), sinf(time*2)/4+1, cosf(time) };

        ZlBitmapReset(bitmap);
        ZlBitmapSetViewByTarget(bitmap, eye, target, up);
        Draw(bitmap);
        ZlLightRemove();
        ZlLightAdd(light, 1.0f);
        ZlLightUpdate(Draw);
        ZlLightApply3(bitmap);

        SysWindowSetPixelsAutoScaleBw1(window, (uint32_t*)bitmap->buffer, bitmap->width, bitmap->height);
        SysWindowUpdate(window);
        SysHelperHaltLoop(20);

        time += 0.020f;
    }

    return 0;
}
```

api
--------
```c
// === Core ===
zlbitmap* ZlBitmapCreate(int width, int height);
void ZlBitmapDestroy(zlbitmap* bitmap);
void ZlBitmapReset(zlbitmap* bitmap);
void ZlBitmapSetViewByEuler(zlbitmap* bitmap, zlvec3 eye, float x, float y, float z);
void ZlBitmapSetViewByPyr(zlbitmap* bitmap, zlvec3 eye, float pitch, float yaw, float roll);
void ZlBitmapSetViewByTarget(zlbitmap* bitmap, zlvec3 eye, zlvec3 target, zlvec3 up);
void ZlBitmapSetProj(zlbitmap* bitmap, float near, float far);
void ZlBitmapSetPixel(zlbitmap* bitmap, int x, int y, uint32_t color);
void ZlBitmapDrawVertex(zlbitmap* bitmap, zlvec3 v0);
void ZlBitmapDrawLine(zlbitmap* bitmap, zlvec3 v0, zlvec3 v1);
void ZlBitmapDrawTriangle(zlbitmap* bitmap, zlvec3 v0, zlvec3 v1, zlvec3 v2);
void ZlBitmapApplyDepth(zlbitmap* bitmap);
void ZlBitmapApplyDepthLinear(zlbitmap* bitmap, float maxDist);
void ZlBitmapApplyDepthScaled(zlbitmap* bitmap, float scale);
void ZlBitmapApplyDepthScaledDiffuse(zlbitmap* bitmap, float scale);

// === Light and Shadow ===
void ZlLightRemove();
void ZlLightAdd(zlvec3 pos, float lum);
void ZlLightUpdate(void (*draw)(zlbitmap* bitmap));
void ZlLightApply1(zlbitmap* bitmap);
void ZlLightApply2(zlbitmap* bitmap);
void ZlLightApply3(zlbitmap* bitmap);

// === Extra Draw ===
void ZlBitmapExtDrawGrid(zlbitmap* bitmap);
void ZlBitmapExtDrawPlane(zlbitmap* bitmap);
void ZlBitmapExtDrawCube(zlbitmap* bitmap, zlvec3 pos, zlvec3 rot, zlvec3 scale);
void ZlBitmapExtDrawCubeWire(zlbitmap* bitmap, zlvec3 pos, zlvec3 rot, zlvec3 scale);
void ZlBitmapExtDrawChar(zlbitmap* bitmap, int x, int y, char c, int scale);
void ZlBitmapExtDrawString(zlbitmap* bitmap, int x, int y, const char* str, int scale);
void ZlBitmapExtDrawText(zlbitmap* bitmap, int x, int y, const char* text, int scale);
```

how to run
--------
```
Windows
Depends on MinGW version x86_64-14.2.0-release-posix-seh-ucrt-rt_v12-rev1
MSVC is not suported, but should work
How to build and run?
cd tests/Scene1
build
run

Linux
Depends on GCC
How to build and run?
cd tests/Scene1
bash build.bash
bash run.bash
```
