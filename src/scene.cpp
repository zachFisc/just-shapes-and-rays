#include <scene.hpp>

using namespace std::chrono;


Scene::Scene(SDL_Renderer *ren) {
    renderer = ren;
    
    SDL_Window * win = SDL_RenderGetWindow(renderer);
    SDL_GetWindowSize(win, &width, &height);
    _initialize_normalized_device_coordinates();
    update_camera_basis();

    crosshair_texture = loadTexture(getResourcePath("") + "crosshair.png",renderer);
    crosshair_overlap_texture = loadTexture(getResourcePath("") + "crosshair_overlap.png",renderer);
    crosshair_hold_texture = loadTexture(getResourcePath("") + "crosshair_hold.png",renderer);
    

    frame_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );
    if (!frame_texture) {
        throw std::runtime_error(SDL_GetError());
    }

    pixel_buffer.resize( // Since every pixel needs to store 4 numbers from 0 to 255 (R, G, B, A), we size the buffer so it can store a color for each pixel.  
        static_cast<std::size_t>(width * height * 4)
    );
    

    auto light = make_unique<Sphere>(Vec3(0, 0, 0), 10.0f, Color(255,255,0,255));
    light_source = light.get();
    add_object(std::move(light));
}

void Scene::update_camera_basis() {
    needs_redraw = true;
    const float yaw_rad = camera_yaw * PI / 180.0f;
    const float pitch_rad = camera_pitch * PI / 180.0f;

    camera_forward = Vec3(
        std::sin(yaw_rad) * std::cos(pitch_rad),
        std::sin(pitch_rad),
        std::cos(yaw_rad) * std::cos(pitch_rad)
    ).normalize();

    camera_right = Vec3(
        std::cos(yaw_rad), 0.0f, -std::sin(yaw_rad)
    );

    camera_up = Vec3::cross(camera_forward, camera_right).normalize();

    camera_space_rays.resize(normalized_device_rays.size());
    for (std::size_t i = 0; i < normalized_device_rays.size(); ++i) {
        camera_space_rays[i] = rotate_to_camera(normalized_device_rays[i]);
    }

    update_held_object();
}

void Scene::_initialize_normalized_device_coordinates() {
    for (int y=0; y < height; ++y) {
        for (int x=0; x < width; ++x) {
            float ndc_x = ((x/static_cast<float>(width)) * 2.0f) - 1.0f;
            float ndc_y = ((y/static_cast<float>(height)) * 2.0f) - 1.0f;
            ndc_x *= static_cast<float>(width)/static_cast<float>(height);
                      
            Vec3 ray = Vec3(ndc_x, ndc_y, 1.0f).normalize();
            normalized_device_rays.push_back(ray);
        }
    }
}

void Scene::rotate_camera_x(float angle, float delta) {
    if (angle == 0.0f) {
        return;
    }
    camera_pitch = std::clamp(camera_pitch - (angle * delta * CAM_ROTATION_SPEED), -89.0f, 89.0f); // Clamp pitch to 89 degrees in either direction so we dont get weird behavior. We also use subtract instead of add here since we're using SDL's top left coordinate system.
    update_camera_basis();
}

void Scene::rotate_camera_y(float angle, float delta) {
    if (angle == 0.0f) {
        return;
    }
    camera_yaw += (angle * delta * CAM_ROTATION_SPEED);
    update_camera_basis();
}

void Scene::move_camera(Vec3 move, float delta_time) {
    if (move.length_squared() == 0.0f) {
        return;
    }
    needs_redraw = true;
    const float yaw_rad = camera_yaw * PI / 180.0f;

    const Vec3 flat_forward(
        std::sin(yaw_rad), 0.0f, std::cos(yaw_rad)
    );
    const Vec3 flat_right(
        std::cos(yaw_rad), 0.0f, -std::sin(yaw_rad)
    );

    Vec3 horizontal =
        flat_right * move.x +
        flat_forward * move.z;

    // Keep diagonal WASD movement from being faster.
    const float length_squared = horizontal.length_squared();
    if (length_squared > 1.0f) {
        horizontal = horizontal * (1.0f / std::sqrt(length_squared));
    }

    const Vec3 vertical(0.0f, move.y, 0.0f);
    camera_pos = camera_pos + (horizontal + vertical) * (CAM_MOVE_SPEED * delta_time);
    
    update_held_object();
}

void Scene::render() {
    if (!needs_redraw) {
        return;
    }

    this_frame_flash_color = flash_color();

    auto raytrace = [this](size_t from, size_t to) { // Raytrace for every ray, starting at index `from` and up to index `to` (exclusive). 
        
        auto write_pixel = [this](size_t i, const Color& c) {
        const std::size_t j = i * 4;

        pixel_buffer[j + 0] = static_cast<Uint8>(std::clamp(c.r, 0.0f, 255.0f));
        pixel_buffer[j + 1] = static_cast<Uint8>(std::clamp(c.g, 0.0f, 255.0f));
        pixel_buffer[j + 2] = static_cast<Uint8>(std::clamp(c.b, 0.0f, 255.0f));
        pixel_buffer[j + 3] = static_cast<Uint8>(std::clamp(c.a, 0.0f, 255.0f));
        };

        for (size_t i = from; i<to; ++from) {
            Vec3 &dir = camera_space_rays.at(i);

            // Find the closest colliding object.
            Object *closest = nullptr;
            float closest_t = std::numeric_limits<float>::infinity();

            // K) An STL algorithm with a functor or lambda function.
            // Uses for_each STL algorithim with a lambda function to get the closest object
            std::for_each(objects.begin(), objects.end(), [&](const unique_ptr<Object> &obj) {
                float t;

                // Check if the ray hits this object and if the hit is the closest one so far
                if (obj->intersect(camera_pos, dir, t) && t <= closest_t) {
                    closest = obj.get();
                    closest_t = t;
                }
            });

            if (closest != nullptr) {
                Vec3 collision_point = camera_pos + dir * closest_t;
                
                Vec3 surface_normal = closest->get_surface_normal(collision_point);

               
            
                // A vector from the position of the light to the collision point.
                Vec3 light_normal = (light_source_pos - collision_point).normalize();

                 if (dynamic_cast<Plane*>(closest) != nullptr &&
                    surface_normal.dot(light_normal) < 0.0f) {
                    surface_normal = -surface_normal;
                }


                // We set the intensity based on the difference between the surface and light normals. 1 means they are facing one another so maximum light, while less than 0 means they are facing away from one another, so no light.
                float intensity = surface_normal.dot(light_normal);

                // Sample the base color from the object at the given point.
                Color c = closest->sample(collision_point);

                // We don't want a negative brightness, so at minimum we want it to be equal to the ambient light.
                float brightness = max(intensity, ambient_light);

                // Check for shadows.
                if (brightness > ambient_light) {
                    // We raise the shadow point slightly to avoid shadow acne. 
                    Vec3 shadow_point = collision_point + surface_normal * 0.001;

                    float t_to_light = std::sqrt((light_source_pos - collision_point).length_squared());
                    Vec3 dir_to_light = (light_source_pos - collision_point).normalize();

                    bool shadow = false;

                    for (size_t i=1; i < objects.size(); ++i) { // Start at 1 to skip the light source
                        Object& obj = *objects[i];     
                                           
                        float t;

                        if (obj.intersect(shadow_point, dir_to_light, t) && t < t_to_light) {
                            shadow = true;
                            break;
                        }
                    };

                    if (shadow) {
                        brightness = ambient_light;
                    }
                }

                if (closest == light_source) {
                    brightness = 1.0f;
                }
                if (closest == held_object) {
                    c = c.modulate(this_frame_flash_color);
                }

                Color ci = c.apply_brightness(brightness);
                write_pixel(i, ci);
            } else { // No object was collided with, so just draw the default background color.
                write_pixel(i, background_color);
            }
            ++i;
        }
    };

    // Split the raytrace process up between however many threads this device has.
    const size_t chunk_size = camera_space_rays.size() / THREAD_COUNT;
    std::vector<thread> threads;
    
    for (size_t i = 0; i < THREAD_COUNT; ++i) {
        threads.push_back(thread(raytrace, chunk_size * i, chunk_size * (i+1)));
    }

    for (size_t i = 0; i < THREAD_COUNT; ++i) {
        threads[i].join();
    }

    if (SDL_UpdateTexture(frame_texture, nullptr, pixel_buffer.data(), width * 4) != 0) { // Try to update frame texture from the pixel buffer data
        throw std::runtime_error(SDL_GetError());
    }

    SDL_RenderCopy(renderer, frame_texture, nullptr, nullptr); // copy the texture into the renderer

    if (held_object != nullptr) {
        renderTexture(crosshair_hold_texture, renderer, width/2, height/2);
    } else {
        renderTexture(crosshair_texture, renderer, width/2, height/2);
    }

    SDL_RenderPresent(renderer); // update renderer
    if (held_object == nullptr) {
        needs_redraw = false;
    }
}

void Scene::render_test() {
    int i = 0;
    for (int y=0; y < height; ++y) {
        for (int x=0; x < width; ++x) {
        Vec3 &ray = normalized_device_rays.at(i);

        Color c = Color(abs(ray.x) * 255, abs(ray.y) * 255, 0, 255);

        DrawColoredPixel(renderer, x, y, c);
        ++i;
        }
    }
}

bool Scene::add_object(unique_ptr<Object> obj) {
    objects.push_back(std::move(obj));
    needs_redraw = true;
    return true;
}

void Scene::grab_object() {
    if (held_object != nullptr) {
        return;
    }

    // Find the closest colliding object.
    Object *closest = nullptr;
    float closest_t = std::numeric_limits<float>::infinity();

    // K) An STL algorithm with a functor or lambda function.
    // Uses for_each STL algorithim with a lambda function to get the closest object
    std::for_each(objects.begin(), objects.end(), [&](const unique_ptr<Object> &obj) {
        float t;

        // Check if the ray hits this object and if the hit is the closest one so far
        if (obj->intersect(camera_pos, camera_forward, t) && t <= closest_t) {
            closest = obj.get();
            closest_t = t;
        }
    });

    if (closest == nullptr) {return;}

    held_object = closest;

    Vec3 offset = held_object->get_position() - camera_pos;
    held_offset_from_camera = Vec3(
        offset.dot(camera_right),
        offset.dot(camera_up),
        offset.dot(camera_forward)
    );
}

void Scene::update_held_object() {
    if (held_object == nullptr) return;

    held_object->set_position(
        camera_pos
        + camera_right * held_offset_from_camera.x
        + camera_up * held_offset_from_camera.y
        + camera_forward * held_offset_from_camera.z
    );

    if (held_object == light_source) {
        light_source_pos = held_object->get_position();
    }
}

const Color Scene::flash_color() {
    const float seconds = std::chrono::duration<float>(
        std::chrono::steady_clock::now() - flash_start
    ).count();

    constexpr float period_seconds = 1.0f;
    constexpr float min_a = 50;
    constexpr float max_a = 255;
    const float strength = (std::sin(2.0f * PI * seconds / period_seconds) + 1.0) * 0.5f;
    return Color(255, 255, 255, min_a + (max_a - min_a) * strength);
}