#ifndef DrawFunctions
#define DrawFunctions
 
#include <SDL2/SDL_video.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <iostream>

SDL_Texture* loadTexture(SDL_Renderer* renderer, std::string path) {
    SDL_Texture* finalText = nullptr;
    SDL_Surface* loadedSurface = IMG_Load(path.c_str());
    if (loadedSurface == nullptr) {
        std::cout << "Image Failed" << SDL_GetError(); 
    } else { 
        finalText = SDL_CreateTextureFromSurface(renderer, loadedSurface);
        if (finalText == nullptr) {
            std::cout << "failure with final text initialization"
                << SDL_GetError();
        } else {
            SDL_FreeSurface(loadedSurface);
        }
    }
    return finalText;
}
void drawSector(SDL_Renderer* renderer, float fx, float fy, float r, float fstang, float fenang) {
    int x = static_cast<int>(fx);
    int y = static_cast<int>(fy);
    float stang = (fstang * (3.141592/180.0));
    float enang = (fenang * (3.141492/180.0));
    for (float cr = r; cr > 0; cr-=1) {
        for (float ang = stang; ang <= enang; ang+=(0.5/r)) {
            int tx = x + (int)(cr*cos(ang));
            int ty = y + (int)(cr*sin(ang));
            SDL_RenderDrawPoint(renderer,tx,ty);
        }
    }
}

#endif
