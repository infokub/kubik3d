#pragma once

#include <cstdint>

#include <graphics/rendering/Camera.h>

namespace Kubik::LowLevel::Graphics
{
    // Rectangle de rendu en pixels, dans la cible de rendu de la View.
    struct Viewport
    {
        uint16_t x = 0;
        uint16_t y = 0;
        uint16_t width = 0;
        uint16_t height = 0;
    };

    struct View
    {
        const Camera* camera = nullptr;
        Viewport viewport;

        // Pas de "cible de rendu" explicite pour l'instant : la cible par
        // défaut est le backbuffer. Un type RenderTarget viendra avec le
        // système de render passes (hors périmètre actuel, cf. GRAPHICS.md §16).
    };
}