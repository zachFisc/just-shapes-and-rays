#include <iostream>
#include <string>
#include <SDL.h>
#include <textures/texture.hpp>

#pragma once

/**
* Log an SDL error with some error message to the output stream of our choice
* @param os The output stream to write the message to
* @param msg The error message to write, format will be msg error: SDL_GetError()
*/
void logSDLError(std::ostream &os, const std::string &msg);

/** Loads an image file as an SDL texture for the given renderer. */
SDL_Texture* loadTexture(const std::string &file, SDL_Renderer *ren);

/** Draws an SDL texture at the given top-left screen coordinate. */
void renderTexture(SDL_Texture *tex, SDL_Renderer *ren, int x, int y);

/** Releases an SDL window. */
void cleanup(SDL_Window *win);

/** Releases the given textures, renderer, and window. */
void cleanup(SDL_Texture *a, SDL_Texture *b, SDL_Renderer *ren, SDL_Window *win);

/** Draws a single pixel in the given color. */
void DrawColoredPixel(SDL_Renderer *ren, int x, int y, Color c);