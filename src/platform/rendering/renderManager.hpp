#pragma once

#include <SDL3/SDL.h>

#include "textures/textureManager.hpp"

#include "../../core/dataTipes/viewPort.hpp"

#include "../../core/dataTipes/inputs.hpp"

#include "../../core/dataTipes/resolution.hpp"

#include "../../core/dataTipes/rect.hpp"

class Render{
public:
    Render(SDL_Renderer* renderer, SystemInputs& inputs);
    ~Render() = default;

    void draw(TexturesID id, Rect rect);
    void draw(ScreensID id);

    void setRenderTarget();
    void setDefaultTarget();
    void presentViewport();
    
    SDL_Renderer* getRenderer();

    void clear(SDL_Color color);
    void fillRect(const SDL_FRect& rect, SDL_Color color);
    void drawRectOutline(const SDL_FRect& rect, SDL_Color color, float thickness = 1.0f);
    
private:
    SystemInputs* inputs;

    SDL_Renderer* renderer;

    TextureManager textures;
};