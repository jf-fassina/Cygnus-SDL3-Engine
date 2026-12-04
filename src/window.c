#define SDL_MAIN_USE_CALLBACKS 1 // use this instead of main()
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

// this renderer will draw into window every frame.
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_FPoint points[500];

// this func runs ONCE at startup
SDL_AppResult SDL_AppInit(void **app_state, int argc, char *argv[]) {
  int i;
  SDL_SetAppMetadata("Example Rendering of window", "0.1",
                     "com.example.render-window");

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Could not initialize SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_CreateWindowAndRenderer("cygnus/src/window", 640, 480,
                                   SDL_WINDOW_RESIZABLE, &window, &renderer)) {
    SDL_Log("Could not create window/renderer: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  SDL_SetRenderLogicalPresentation(renderer, 640, 480,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);

  // set up som random points
  for (i = 0; i < SDL_arraysize(points); i++) {
    points[i].x = (SDL_randf() * 440.0f) + 100.0f;
    points[i].y = (SDL_randf() * 280.0f) + 100.0f;
  }

  return SDL_APP_CONTINUE; // continue program
}

// this func runs when a new event occurs.
SDL_AppResult SDL_AppEvent(void *app_state, SDL_Event *event) {
  if (event->type == SDL_EVENT_QUIT)
    return SDL_APP_SUCCESS; // end program, report success to OS
  return SDL_APP_CONTINUE;
}

// this func runs once per frame, and thus is the hearth of the program.
SDL_AppResult SDL_AppIterate(void *app_state) {
  SDL_FRect rect;

  // As you can see from this, rendering draws over whatever was drawn before it
  SDL_SetRenderDrawColor(renderer, 33, 33, 33, SDL_ALPHA_OPAQUE);
  SDL_RenderClear(renderer); // start w/ a blank canvas

  // draw a filled rectangle in the middle of the canvas
  SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);
  rect.x = rect.y = 100;
  rect.w = 440;
  rect.h = 280;
  SDL_RenderFillRect(renderer, &rect);

  // draw some point on canvas
  SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderPoints(renderer, points, SDL_arraysize(points));

  // draw a unfilled rectangle in-set a little bit
  SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE);
  rect.x += 30;
  rect.x += 30;
  rect.w -= 60;
  rect.h -= 60;
  SDL_RenderRect(renderer, &rect);

  // draw two lines in a X across the whole canvas
  SDL_SetRenderDrawColor(renderer, 255, 255, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderLine(renderer, 0, 0, 640, 480);
  SDL_RenderLine(renderer, 0, 480, 640, 0);

  SDL_RenderPresent(renderer); // put it all on screen

  return SDL_APP_CONTINUE;
}

// thi sfunc runs once at shutdown
void SDL_AppQuit(void *app_state, SDL_AppResult result) {
  // sdl will clean up the window/renderer for us!
}
