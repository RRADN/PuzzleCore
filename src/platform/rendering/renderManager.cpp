#include "renderManager.hpp"

Render::Render(SDL_Renderer* renderer, SystemInputs& inputs) : textures{renderer} {
    this->renderer = renderer;
    this->inputs = &inputs;

    SDL_SetRenderLogicalPresentation(renderer, 1920, 1080, SDL_LOGICAL_PRESENTATION_LETTERBOX);
}

void Render::setRenderTarget(){
    SDL_SetRenderTarget(renderer, textures.viewportTexture);
}

void Render::setDefaultTarget() {
    SDL_SetRenderTarget(renderer, nullptr); 
}

void Render::presentViewport() {
    SDL_RenderTexture(renderer, textures.viewportTexture, nullptr, nullptr);
}

SDL_Renderer* Render::getRenderer() {
    return renderer;
}

void Render::clear(SDL_Color color) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(renderer);
}

void Render::fillRect(const SDL_FRect& rect, SDL_Color color) {
    SDL_SetRenderDrawBlendMode(renderer, color.a < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, &rect);
}

void Render::drawRectOutline(const SDL_FRect& rect, SDL_Color color, float thickness) {
    if (thickness <= 0.0f) {
        return;
    }

    SDL_SetRenderDrawBlendMode(renderer, color.a < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    const float t = thickness;
    const SDL_FRect top{rect.x, rect.y, rect.w, t};
    const SDL_FRect bottom{rect.x, rect.y + rect.h - t, rect.w, t};
    const SDL_FRect left{rect.x, rect.y, t, rect.h};
    const SDL_FRect right{rect.x + rect.w - t, rect.y, t, rect.h};

    SDL_RenderFillRect(renderer, &top);
    SDL_RenderFillRect(renderer, &bottom);
    SDL_RenderFillRect(renderer, &left);
    SDL_RenderFillRect(renderer, &right);
}

void Render::draw(TexturesID id, Rect rect) {
    rect.width *= 100;
    rect.height *= 100;
    SDL_FRect destRect = {rect.x, rect.y, rect.width, rect.height};
    SDL_RenderTexture(renderer, textures.textures.getTexure(id), nullptr, &destRect);
    if (inputs->debuging) {
        SDL_RenderTexture(renderer, textures.textures.getTexure(id), nullptr, &destRect);
    }
}

void Render::draw(ScreensID id) {
    SDL_FRect destRect {0.0f, 0.0f, 1920, 1080};
    SDL_RenderTexture(renderer, textures.screens.getTexure(id), nullptr, &destRect);
    if (inputs->debuging) {
       SDL_RenderTexture(renderer, textures.screens.getTexure(id), nullptr, &destRect);
    }
}