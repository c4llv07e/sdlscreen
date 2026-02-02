#ifndef CSDL_PROC_H
#define CSDL_PROC_H

typedef int (proc_main_t)(SDL_Window *window, SDL_Renderer *renderer);

extern proc_main_t sdlscreen_main;

#endif /* CSDL_PROC_H */
