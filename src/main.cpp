#include <iostream>
#include <stdexcept>
#include <string>
#include <SDL.h>
#include <SDL_gamecontroller.h>
#include <res_path.hpp>
#include "utils.hpp"
#include <scene.hpp>
#include <objects/sphere.hpp>
#include <objects/plane.hpp>
#include <objects/rectangle.hpp>
#include <objects/cube.hpp>
#include <input_handler.hpp>
#include <chrono>

using namespace std::chrono;

SDL_GameController *findController() {
	std::cout << SDL_NumJoysticks() << " joysticks" << std::endl; 
	for (int i = 0; i < SDL_NumJoysticks(); i++) {
		if (SDL_IsGameController(i)) {
			return SDL_GameControllerOpen(i);
		}
	}

	return nullptr;
};

int main(int, char**){
	SDL_Window *win = nullptr;
	SDL_Renderer *ren = nullptr;

	// C) Throwing and catching at least two types of exception.

	// shutdown helper to remove redundancy, gets rid of window and renderer if they exist
	auto shutdown = [&]() {
		if (ren != nullptr) SDL_DestroyRenderer(ren);
		if (win != nullptr) SDL_DestroyWindow(win);
		InputHandler::get_instance().CleanupInputHandler();
		SDL_Quit();
	};

	try {
		//First we need to start up SDL, and make sure it went ok
		if (SDL_Init(SDL_INIT_VIDEO) != 0){
			throw std::runtime_error(std::string("SDL_Init error: ") + SDL_GetError());
		}
		

		//Now create a window with title "Hello World" at 100, 100 on the screen with w:640 h:480 and show it
		win = SDL_CreateWindow("Hello World!", 100, 100, 1920, 1080, SDL_WINDOW_SHOWN);
		//Make sure creating our window went ok
		if (win == nullptr){
			throw std::runtime_error(std::string("SDL_CreateWindow error: ") + SDL_GetError());
		}

		//Create a renderer that will draw to the window, -1 specifies that we want to load whichever
		//video driver supports the flags we're passing
		//Flags: SDL_RENDERER_ACCELERATED: We want to use hardware accelerated rendering
		//SDL_RENDERER_PRESENTVSYNC: We want the renderer's present function (update screen) to be
		//synchronized with the monitor's refresh rate
		ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
		if (ren == nullptr){
			throw std::runtime_error(std::string("SDL_CreateRenderer error: ") + SDL_GetError());
		}

		Scene test_scene = Scene(ren);
		test_scene.add_object(make_unique<Sphere>(Vec3(0, 0, 400), 50.0f, Color(255,0,0,255)));

		test_scene.add_object(make_unique<Sphere>(Vec3(100, 100, 150), 25.0f, Color(0,255,0,255)));

		test_scene.add_object(make_unique<Sphere>(Vec3(-200, -200, 250), 105.0f, Color(0,0,255,255)));

		test_scene.set_light_source(Vec3(0,000,250));

		test_scene.add_object(make_unique<Sphere>(Vec3(50, 250, 250), 25.0f, Color(255,255,255,255)));


		test_scene.add_object(
			make_unique<Plane>(
				Vec3(0, 300, 0),
				Color(100, 100, 100, 255),
				Color(255, 255, 255, 255)
			)
		);

		test_scene.add_object(
			make_unique<Plane>(
				Vec3(0, -700, 0),
				Color(100, 100, 100, 255),
				Color(255, 255, 255, 255)
			)
		);

		unique_ptr<Plane> wallz1 = make_unique<Plane>(
			Vec3(0, 0, 500),
			Color(100, 100, 100, 255),
			Color(255, 255, 255, 255)
		);
		wallz1->set_coordinate(PlaneCoordinate::Z);

		test_scene.add_object(std::move(wallz1));

		unique_ptr<Plane> wallz2 = make_unique<Plane>(
			Vec3(0, 0, -500),
			Color(100, 100, 100, 255),
			Color(255, 255, 255, 255)
		);
		wallz2->set_coordinate(PlaneCoordinate::Z);

		test_scene.add_object(std::move(wallz2));

		unique_ptr<Plane> wallx1 = make_unique<Plane>(
			Vec3(500, 0, 0),
			Color(100, 100, 100, 255),
			Color(255, 255, 255, 255)
		);
		wallx1->set_coordinate(PlaneCoordinate::X);

		test_scene.add_object(std::move(wallx1));

		unique_ptr<Plane> wallx2 = make_unique<Plane>(
			Vec3(-500, 0, 0),
			Color(100, 100, 100, 255),
			Color(255, 255, 255, 255)
		);
		wallx2->set_coordinate(PlaneCoordinate::X);

		test_scene.add_object(std::move(wallx2));

		// make a rectangle on the floor
		test_scene.add_object(make_unique<Rectangle>(Vec3(0, 299, 500), 200.0f, 120.0f, Color(255,165,0,255)));

		// make a square on the floor 
		test_scene.add_object(make_unique<Rectangle>(Vec3(-250, 299, 400), 120.0f, 120.0f, Color(128,0,128,255)));

		// make a floating box
		test_scene.add_object(make_unique<Cube>(Vec3(150, 120, 350), 100.0f, 60.0f, 60.0f, Color(255,255,0,255)));

		// make a floating cube (all sides equal)
		test_scene.add_object(make_unique<Cube>(Vec3(-150, 100, 300), 70.0f, Color(0,200,100,255)));

		test_scene.set_background_color({200,200,200,255});

		test_scene.set_ambient_light(0.2f);

		SDL_Event e;
		InputHandler input_handler = InputHandler::get_instance();
		auto last_timestamp = high_resolution_clock::now();
		auto timestamp = high_resolution_clock::now();
		float delta = 0.167;

		bool quit = false;
		while (!quit){
			while (SDL_PollEvent(&e)){
				switch (e.type) {
					case SDL_QUIT:
						quit = true; break;
					case SDL_KEYDOWN:
					case SDL_KEYUP:
						input_handler.handle_keyboard_event(e); break;
					case SDL_CONTROLLERBUTTONDOWN:
						std::cout << "The bottom face button (A on Xbox) was pressed!" << std::endl;
						break;
				}
			}

			delta = std::max(
				duration_cast<milliseconds>(timestamp - last_timestamp).count()/1000.0f,
				0.0f
			);

			last_timestamp = timestamp;
			timestamp = high_resolution_clock::now();

			test_scene.rotate_camera_x( input_handler.get_x_rotation(), delta);
			test_scene.rotate_camera_y( input_handler.get_y_rotation(), delta);
			test_scene.move_camera(input_handler.get_movement_vector(), delta);

			if (test_scene.get_held_object_ptr() != nullptr) {
				if (!input_handler.holding_object()) {
					test_scene.drop_object();
				}
			} else if (input_handler.holding_object()) {
				test_scene.grab_object();
			}
	
			test_scene.render();
		}
	} catch (const std::invalid_argument &e) {
		// Thrown whenever an object like a sphere is made with invalid arguments
		std::cerr << "Invalid scene setup: " << e.what() << std::endl;
		shutdown();
		return 1;
	} catch (const std::runtime_error &e) {
		// Thrown when SDL fails to initialize or create the window/renderer.
		std::cerr << "SDL failure: " << e.what() << std::endl;
		shutdown();
		return 1;
	}

	//Clean up our objects and quit
	shutdown();

	return 0;
}
