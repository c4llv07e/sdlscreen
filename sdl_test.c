#include <SDL3/SDL.h>
#include "proc.h"

extern int sdlscreen_main(SDL_Window *window, SDL_Renderer *renderer) {
	int is_running = 1;
	(void) window;
	(void) renderer;
	SDL_Log("Hello world");
	while (is_running) {
		SDL_Event ev;
		while (SDL_PollEvent(&ev)) {
			switch (ev.type) {
			case SDL_EVENT_QUIT: {
				is_running = false;
			} break;
			case SDL_EVENT_KEY_DOWN: {
				if (ev.key.scancode == SDL_SCANCODE_W) {
					is_running = false;
					break;
				}
			} break;
			}
		}
		SDL_SetRenderDrawColor(renderer, 0x99, 0x00, 0x00, 0xff);
		SDL_RenderClear(renderer);
		SDL_RenderPresent(renderer);
	}
	return 0;
}

void _start(void) {
	const char *main_error_msg = "Error, this app can't be runned as default executable\n";
	__asm__ volatile (
		"mov $1, %%rax\n"
		"mov $2, %%rdi\n"
		"mov %0, %%rsi\n"
		"mov $54, %%rdx\n"
		"syscall\n"
		"mov $60, %%rax\n"
		"mov $-1, %%rdi\n"
		"syscall\n"
		:
		: "r"(main_error_msg)
		: "%rax", "%rdi", "%rsi", "%rdx", "memory");
}
