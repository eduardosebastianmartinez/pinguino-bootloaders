#include "display.h"

#include <SDL2/SDL.h>
#include <iostream>

#include "display_config.h"

namespace pdf::display {
namespace {

bool InitSdl() {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::cerr << "SDL_Init fallo: " << SDL_GetError() << std::endl;
    return false;
  }

  return true;
}

}  // namespace

bool RunBackground(const std::string &image_path) {
  if (!InitSdl()) {
    return false;
  }

  SDL_Window *window =
      SDL_CreateWindow("PDF Avion", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, kScreenWidth, kScreenHeight, 0);
  if (!window) {
    std::cerr << "SDL_CreateWindow fallo: " << SDL_GetError() << std::endl;
    SDL_Quit();
    return false;
  }

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer) {
    std::cerr << "SDL_CreateRenderer fallo: " << SDL_GetError() << std::endl;
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }

  SDL_Surface *surface = SDL_LoadBMP(image_path.c_str());
  if (!surface) {
    std::cerr << "SDL_LoadBMP fallo: " << SDL_GetError() << std::endl;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);
  if (!texture) {
    std::cerr << "SDL_CreateTextureFromSurface fallo: " << SDL_GetError()
              << std::endl;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }

  int texture_width = 0;
  int texture_height = 0;
  if (SDL_QueryTexture(texture, nullptr, nullptr, &texture_width,
                       &texture_height) != 0) {
    std::cerr << "SDL_QueryTexture fallo: " << SDL_GetError() << std::endl;
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return false;
  }
  SDL_Rect destination_rect{0, 0, texture_width, texture_height};

  bool running = true;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, &destination_rect);
    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return true;
}

}  // namespace pdf::display
