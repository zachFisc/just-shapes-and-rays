#include <vec3.hpp>
#include <objects/object.hpp>
#include <objects/plane.hpp>
#include <objects/sphere.hpp>
#include <SDL.h>
#include <vector>
#include <iostream>
#include <memory>
#include <textures/texture.hpp>
#include <thread>
#include <utils.hpp>
#include <res_path.hpp>
#include <algorithm>
#include <chrono>

using namespace std;

constexpr float CAM_MOVE_SPEED = 60.0f;
constexpr float CAM_ROTATION_SPEED = 60.0f;
#define THREAD_COUNT std::thread::hardware_concurrency()

#pragma once

class Scene {
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *frame_texture = nullptr;
    SDL_Texture *crosshair_texture = nullptr;
    SDL_Texture *crosshair_overlap_texture = nullptr;
    SDL_Texture *crosshair_hold_texture = nullptr;
    std::vector<Uint8> pixel_buffer;
    int width, height;
    Object *light_source = nullptr;
    Vec3 light_source_pos;
    float ambient_light;
    Vec3 camera_pos = Vec3(0,0,0);
    
    Vec3 camera_dir = Vec3(0,0,1);

    float camera_yaw = 0.0f;
    float camera_pitch = 0.0f;

    Vec3 camera_forward = Vec3(0,0,0);
    Vec3 camera_right = Vec3(0,0,0);
    Vec3 camera_up = Vec3(0,0,0);

    void update_camera_basis();
    void update_held_object();

    // I) A smart pointer to automatically manage memory, without using new and delete.
    vector<unique_ptr<Object>> objects; 
    vector<Vec3> normalized_device_rays;
    vector<Vec3> camera_space_rays;

    Object * held_object = nullptr;

    Vec3 held_offset_from_camera = Vec3(0,0,0);

    Color background_color = {0,0,0,255};

    bool needs_redraw = true;

    void _initialize_normalized_device_coordinates();

    const Color flash_color();
    Color this_frame_flash_color;
    std::chrono::steady_clock::time_point flash_start =
    std::chrono::steady_clock::now();
    
    public:
        /** Creates a scene using the given SDL renderer and initializes its view. */
        Scene(SDL_Renderer *ren);
        ~Scene() {
            SDL_DestroyTexture(frame_texture);
            SDL_DestroyTexture(crosshair_texture);
            SDL_DestroyTexture(crosshair_overlap_texture);
            SDL_DestroyTexture(crosshair_hold_texture);
        }

        /** Sets the point-light position in world space. */
        void set_light_source(Vec3 pos) {
            light_source_pos = pos;
            light_source->set_position(pos);
        }
        /** Sets the color drawn for rays that miss all objects. */
        void set_background_color(Color col) {background_color = col;}
        /** Sets the minimum brightness contributed by ambient light. */
        void set_ambient_light(float x) {ambient_light = x;}
        /** Renders the scene using its current camera and lighting settings. */
        void render();
        /** Renders the normalized device rays as a diagnostic view. */
        void render_test();
        /** Adds an object to the scene and takes ownership of it. */
        bool add_object(unique_ptr<Object> obj);
        /** Moves the camera by the given world-space offset. */
        
        Vec3 get_camera_dir() {return camera_dir;}
        void move_camera(Vec3 move, float delta_time);
        void rotate_camera_x(float angle, float delta);
        void rotate_camera_y(float angle, float delta);
        Vec3 rotate_to_camera(Vec3& v) {return (camera_right * v.x + camera_up * v.y + camera_forward * v.z);}

        Object* get_held_object_ptr() {
            return held_object;
        }

        void drop_object() {
            held_object = nullptr;
        }

        void grab_object();
};