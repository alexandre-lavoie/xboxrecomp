/* Optional framebuffer overlay. Register before starting the guest. All
 * callbacks run on the window thread; return nonzero to consume input. */
#ifndef XBOX_FB_OVERLAY_H
#define XBOX_FB_OVERLAY_H

#ifdef _WIN32
#include <d3d11.h>
typedef struct xbox_fb_overlay {
    int (*event)(HWND, UINT, WPARAM, LPARAM);
    void (*draw)(HWND, ID3D11Device *, ID3D11DeviceContext *, int *vsync,
                 void (*toggle_fullscreen)(HWND));
    void (*shutdown)(void);
} xbox_fb_overlay;
#else
#include <SDL.h>
typedef struct xbox_fb_overlay {
    int (*event)(const SDL_Event *);
    void (*draw)(SDL_Renderer *);
    void (*shutdown)(void);
} xbox_fb_overlay;
#endif

/* The callback table must stay alive until the presenter stops. */
#ifdef __cplusplus
extern "C"
#endif
void xbox_FramebufferSetOverlay(const xbox_fb_overlay *overlay);

#endif
