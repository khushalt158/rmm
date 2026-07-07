#include "nk_backend.h"

#include "glad/gl.h"
#include <SDL.h>
#include <SDL_opengl.h>

#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT

#include "nuklear.h"
#include "nuklear_sdl_gl3.h"


#define MAX_VERTEX_BUFFER 512 * 1024
#define MAX_ELEMENT_BUFFER 128 * 1024


static SDL_Window *window;
static SDL_GLContext gl_context;

static struct nk_context *ctx;


bool nk_backend_init(const char *title, int width, int height)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_EVENTS) != 0)
        return false;


    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_FLAGS,
        0
    );

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_PROFILE_MASK,
        SDL_GL_CONTEXT_PROFILE_CORE
    );

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_MAJOR_VERSION,
        3
    );

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_MINOR_VERSION,
        3
    );


    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_OPENGL |
        SDL_WINDOW_SHOWN |
        SDL_WINDOW_ALLOW_HIGHDPI
    );

    if (!window)
        return false;


    gl_context = SDL_GL_CreateContext(window);

    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        return -1;
    }

    if (!gl_context)
        return false;


    SDL_GL_SetSwapInterval(1);


    ctx = nk_sdl_init(
        window
    );


    struct nk_font_atlas *atlas;

    nk_sdl_font_stash_begin(&atlas);
    nk_sdl_font_stash_end();


    return true;
}


bool nk_backend_poll(void)
{
    SDL_Event evt;

    while (SDL_PollEvent(&evt))
    {
        if (evt.type == SDL_QUIT)
            return false;

        nk_sdl_handle_event(&evt);
    }

    return true;
}


void nk_backend_begin(void)
{
    nk_input_begin(ctx);

    // SDL events are processed here normally
    // nk_sdl_handle_event() already feeds input

    nk_input_end(ctx);
}


void nk_backend_end(void)
{
    int width;
    int height;

    SDL_GetWindowSize(
        window,
        &width,
        &height
    );


    glViewport(
        0,
        0,
        width,
        height
    );


    glClearColor(
        0.1f,
        0.1f,
        0.1f,
        1.0f
    );

    glClear(GL_COLOR_BUFFER_BIT);


    nk_sdl_render(
        NK_ANTI_ALIASING_ON,
        MAX_VERTEX_BUFFER,
        MAX_ELEMENT_BUFFER
    );


    SDL_GL_SwapWindow(window);
}


struct nk_context *nk_backend_context(void)
{
    return ctx;
}


void nk_backend_shutdown(void)
{
    nk_sdl_shutdown();

    SDL_GL_DeleteContext(gl_context);

    SDL_DestroyWindow(window);

    SDL_Quit();
}
