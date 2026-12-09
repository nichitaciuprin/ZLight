#include "SysHelper.h"
#include "SysWindow.h"
#include "ZLight.h"

#define MSF_GIF_IMPL
#include "msf_gif.h"

const int width = 256;
const int height = 256;

zlvec3 light = { 0, 1, 0 };

void Blit(zlbitmap* bufferSrc, zlbitmap* bufferTarget, int xo, int yo)
{
    int w = bufferSrc->width;
    int h = bufferSrc->height;

    uint32_t* src = (uint32_t*)bufferSrc->buffer;
    uint32_t* dst = (uint32_t*)bufferTarget->buffer;

    for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++)
    {
        int tx = x + xo;
        int ty = y + yo;

        if (tx < 0 || tx >= bufferTarget->width)  continue;
        if (ty < 0 || ty >= bufferTarget->height) continue;

        int i1 = x + y * w;
        int i2 = tx + ty * bufferTarget->width;

        dst[i2] = src[i1];
    }
}

void Draw(zlbitmap* bitmap)
{
    ZlBitmapExtDrawPlane(bitmap);
    ZlBitmapExtDrawCube(bitmap, light, (zlvec3){}, (zlvec3){ 0.1f, 0.1f, 0.1f });

    for (int x = -10; x < 10; x++)
    for (int z = -10; z < 10; z++)
    {
        zlvec3 pos = { (float)x, 0, (float)z };
        zlvec3 rot = { (float)x, (float)z, (float)(x+z) };
        zlvec3 scale = { 0.5f, 0.5f, 0.5f };
        ZlBitmapExtDrawCube(bitmap, pos, rot, scale);
    }
}
void DrawPre(zlbitmap* bitmap, float t)
{
    zlvec3 eye = { -1, 1, -2 };
    zlvec3 up = { 0, 1, 0 };
    zlvec3 target = { 0, 1, 0 };

    ZlBitmapReset(bitmap);
    ZlBitmapSetViewByTarget(bitmap, eye, target, up);
    Draw(bitmap);
}

void DrawFrame1(zlbitmap* bitmap, float t)
{
    ZlBitmapApplyDepth(bitmap);
}
void DrawFrame2(zlbitmap* bitmap, float t)
{
    _ZlBitmapApplyDepthLinear(bitmap, 10.0f);
}
void DrawFrame3(zlbitmap* bitmap, float t)
{
    ZlBitmapApplyDepthScaled(bitmap, 7.0f);
}
void DrawFrame4(zlbitmap* bitmap, float t)
{
    ZlBitmapApplyDepthScaledDiffuse(bitmap, 7.0f);
}
void DrawFrame5(zlbitmap* bitmap, float t)
{
    ZlLightRemove();
    ZlLightAdd(light, 1);
    ZlLightUpdate(Draw);
    ZlLightApply1(bitmap);
}
void DrawFrame6(zlbitmap* bitmap, float t)
{
    ZlLightRemove();
    ZlLightAdd(light, 1);
    ZlLightUpdate(Draw);
    ZlLightApply2(bitmap);
}
void DrawFrame7(zlbitmap* bitmap, float t)
{
    ZlLightRemove();
    ZlLightAdd(light, 1);
    ZlLightUpdate(Draw);
    ZlLightApply3(bitmap);
}

int main()
{
    zlbitmap* bitmapTarget = ZlBitmapCreate(width*4, height*2);
    zlbitmap* bitmapSrc = ZlBitmapCreate(width, height);

    int frame = 0;
    const size_t framemax = 30;

    MsfGifState gifState = {};
    msf_gif_begin(&gifState, width*4, height*2);

    for (size_t i = 0; i < framemax; i++)
    {
        ZlBitmapReset(bitmapTarget);

        float t = (float)frame / framemax;
        float time = _ZL_PI*2*t;
        light = (zlvec3){ sinf(time), sinf(time*2)/4+1, cosf(time) };

        int size = bitmapTarget->width * bitmapTarget->height;
        for (size_t i = 0; i < size; i++)
            ((uint32_t*)bitmapTarget->buffer)[i] = 0;

        int offset = 5;
        int scale = 3;

        DrawPre(bitmapSrc, t); DrawFrame1(bitmapSrc, t); ZlBitmapExtDrawString(bitmapSrc, offset, offset, "FX 1", scale); Blit(bitmapSrc, bitmapTarget, width*0, height*0);
        DrawPre(bitmapSrc, t); DrawFrame2(bitmapSrc, t); ZlBitmapExtDrawString(bitmapSrc, offset, offset, "FX 2", scale); Blit(bitmapSrc, bitmapTarget, width*1, height*0);
        DrawPre(bitmapSrc, t); DrawFrame3(bitmapSrc, t); ZlBitmapExtDrawString(bitmapSrc, offset, offset, "FX 3", scale); Blit(bitmapSrc, bitmapTarget, width*2, height*0);
        DrawPre(bitmapSrc, t); DrawFrame4(bitmapSrc, t); ZlBitmapExtDrawString(bitmapSrc, offset, offset, "FX 4", scale); Blit(bitmapSrc, bitmapTarget, width*3, height*0);
        DrawPre(bitmapSrc, t); DrawFrame5(bitmapSrc, t); ZlBitmapExtDrawString(bitmapSrc, offset, offset, "FX 5", scale); Blit(bitmapSrc, bitmapTarget, width*0, height*1);
        DrawPre(bitmapSrc, t); DrawFrame6(bitmapSrc, t); ZlBitmapExtDrawString(bitmapSrc, offset, offset, "FX 6", scale); Blit(bitmapSrc, bitmapTarget, width*1, height*1);
        DrawPre(bitmapSrc, t); DrawFrame7(bitmapSrc, t); ZlBitmapExtDrawString(bitmapSrc, offset, offset, "FX 7", scale); Blit(bitmapSrc, bitmapTarget, width*2, height*1);

        msf_gif_frame(&gifState, (uint8_t*)bitmapTarget->buffer, 1, 16, bitmapTarget->width*4);

        frame++;
    }

    MsfGifResult result = msf_gif_end(&gifState);
    if (!result.data) return 1;
    FILE* fp = fopen("./../../.gif", "wb");
    fwrite(result.data, result.dataSize, 1, fp);
    fclose(fp);
    msf_gif_free(result);

    return 0;
}
