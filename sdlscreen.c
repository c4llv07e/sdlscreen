#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <dlfcn.h>
#include <unistd.h>

#include "proc.h"

typedef struct Ctx {
	SDL_Window *window;
	SDL_Renderer *renderer;
} Ctx;

static Ctx _static_ctx;

extern SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
	(void) argc;
	(void) argv;
	Ctx *ctx;
	*appstate = (void *)&_static_ctx;
	ctx = *appstate;
	if (ctx == NULL) {
		return SDL_APP_FAILURE;
	}
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Error, can't init video: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}
	SDL_DisplayID did = SDL_GetPrimaryDisplay();
	SDL_Rect bounds = {
		.w = 0x400,
		.h = 0x300,
	};
	if (did == 0) {
		SDL_Log("Error, can't get primary display id: %s",
			SDL_GetError());
	} else {
		if (!SDL_GetDisplayBounds(did, &bounds)) {
			SDL_Log("Error, can't get display bounds: %s",
				SDL_GetError());
		}
	}
	if (!SDL_CreateWindowAndRenderer("SDL Screen", bounds.w, bounds.h, SDL_WINDOW_RESIZABLE, &ctx->window, &ctx->renderer)) {
		SDL_Log("Error, can't open output: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}
	return SDL_APP_CONTINUE;
}

extern SDL_AppResult SDL_AppIterate(void *appstate) {
	Ctx *ctx = (Ctx *)appstate;
	SDL_SetRenderDrawColor(ctx->renderer, 0x12, 0x12, 0x12, 0xff);
	SDL_RenderClear(ctx->renderer);
	SDL_RenderPresent(ctx->renderer);
	return SDL_APP_CONTINUE;
}

static int spawn_process(Ctx *ctx, const char *path) {
	(void) ctx;
	void *handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
	if (handle == NULL) {
		SDL_Log("Error, can't open executable %s: %s", path, dlerror());
		return -1;
	}
	proc_main_t *process_main;
	*(void **)&process_main = dlsym(handle, "sdlscreen_main");
	if (process_main == NULL) {
		SDL_Log("Error, can't find sdlscreen_main in executable %s",
			path);
		return -1;
	}
	SDL_Window *subwindow;
	SDL_Renderer *subrenderer;
	if (!SDL_CreateWindowAndRenderer("process", 0x400, 0x300,
			SDL_WINDOW_RESIZABLE, &subwindow, &subrenderer)) {
		SDL_Log("Error, can't create window for subprocess: %s",
			SDL_GetError());
		return -1;
	}
	if (!SDL_SetWindowParent(subwindow, ctx->window)) {
		SDL_Log("Error, can't set window parent: %s",
			SDL_GetError());
		return -1;
	}
	int pid = fork();
	if (pid == -1) {
		dlclose(handle);
		SDL_Log("Error, can't fork");
		return -1;
	}
	if (pid == 0) {
		_exit(process_main(subwindow, subrenderer));
	}
	dlclose(handle);
	return pid;
}

extern SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	Ctx *ctx = (Ctx *)appstate;
	(void) ctx;
	switch (event->type) {
	case SDL_EVENT_KEY_DOWN: {
		if (event->key.scancode == SDL_SCANCODE_Q && (event->key.mod & SDL_KMOD_CTRL))
			return SDL_APP_SUCCESS;
		if (event->key.scancode == SDL_SCANCODE_RETURN && (event->key.mod & SDL_KMOD_CTRL)) {
			spawn_process(ctx, "./sdl_test.so");
		}
	} break;
	case SDL_EVENT_QUIT: {
		return SDL_APP_SUCCESS;
	} break;
	}
	return SDL_APP_CONTINUE;
}

extern void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	(void) appstate;
	(void) result;
	return;
}
