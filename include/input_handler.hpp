#include <SDL.h>
#include <vec3.hpp>
#include <unordered_map>

#pragma once

class InputHandler {
    static std::unordered_map<SDL_Keycode, bool> keyState;
    
    

    static bool keyDown(SDL_Keycode key) {
        return keyState.contains(key) && keyState.at(key);
    }
    
    public:
        static InputHandler &get_instance() {
            static InputHandler obj;
            return obj;
        } 
        static void CleanupInputHandler() {
            keyState.clear();
        }
        static void handle_keyboard_event(SDL_Event &event) {
            keyState.insert_or_assign(event.key.keysym.sym, event.type == SDL_KEYDOWN);
        }

        static Vec3 get_movement_vector() {
            Vec3 base = Vec3(0,0,0);
            if (keyDown(SDLK_w)) {
                base.z += 1;
            } else if (keyDown(SDLK_s)) {
                base.z -= 1;
            }

            if (keyDown(SDLK_d)) {
                base.x += 1;
            } else if (keyDown(SDLK_a)) {
                base.x -= 1;
            }

            if (keyDown(SDLK_q)) {
                base.y += 1;
            } else if (keyDown(SDLK_e)) {
                base.y -= 1;
            }
            return base;
        }

        static float get_x_rotation() {
            float base = 0;
            if (keyDown(SDLK_UP)) {
                base += 1;
            } else if (keyDown(SDLK_DOWN)) {
                base -= 1;
            }
            return base;
        }

        static float get_y_rotation() {
            float base = 0;
            if (keyDown(SDLK_RIGHT)) {
                base += 1;
            } else if (keyDown(SDLK_LEFT)) {
                base -= 1;
            }
            return base;
        }

        static bool holding_object() {
            return keyDown(SDLK_SPACE);
        }
};