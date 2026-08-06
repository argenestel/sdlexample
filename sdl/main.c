#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define HEIGHT 200
#define WIDTH 320

uint32_t framebuffer[WIDTH * HEIGHT];

void put_pixel(int x, int y, uint32_t color) {
  if( x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT){
    return;
  }
  framebuffer[WIDTH * y + x] = color;
}

void clear(uint32_t color)
{
  for (int i = 0; i < WIDTH * HEIGHT; i++) framebuffer[i] = color;
}
int main(void){
  
  if(!SDL_Init(SDL_INIT_VIDEO)){
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return EXIT_FAILURE;
  }
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
  SDL_Event event;
  const double target_frame = 1.0/ 60.0;
  window = SDL_CreateWindow("SDL3 Window", WIDTH * 4, HEIGHT * 4, 0);
  renderer = SDL_CreateRenderer(window, NULL);
  texture = SDL_CreateTexture(
    renderer, SDL_PIXELFORMAT_XRGB8888,
    SDL_TEXTUREACCESS_STREAMING,
    WIDTH,
    HEIGHT
  );
  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
  uint8_t is_running = 1;
  while(is_running){
     uint64_t start = SDL_GetPerformanceCounter();
    while(SDL_PollEvent(&event)){
      if(event.type == SDL_EVENT_QUIT){
        is_running =0;
      }
    }
  clear(0xFFFFFF);
  for ( int y = 0; y < HEIGHT; y++){
      for (int x = 0; x < WIDTH; x++){
        if(x % 5 == 0){
          put_pixel(x, y, 0x00FFFF);
        }
      }
    }
  // put_pixel(WIDTH/2, HEIGHT/2, 0x00FF00);
  SDL_UpdateTexture(
      texture,
      NULL,
      framebuffer,
      WIDTH * sizeof(uint32_t)
    );
  
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, texture, NULL, NULL);
  SDL_RenderPresent(renderer);
    uint64_t end = SDL_GetPerformanceCounter();
    double elapsed =  (double)(end - start) / (double)SDL_GetPerformanceFrequency();
    if (elapsed < target_frame){
      SDL_Delay((target_frame - elapsed) * 1000.0);
    }
  };

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
