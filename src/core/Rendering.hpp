#ifndef RENDERING_HPP
#define RENDERING_HPP

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL.h>
#include <cstdio>
#include <vector>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_filesystem.h>
#include <string>

namespace Core {
	class Sprite;

	typedef struct {
		SDL_Texture* background;
		std::vector<Sprite*> sprites; // moet sprite class instances opslaan
	} render_targets_t;

	typedef struct {
		std::vector<char*>* poses;
		std::vector<char*>* expressions;
	} enumerate_dir_args;

	bool is_in_vector(char* str, std::vector<char*> vector) {
		for (char* i : vector) {
			if (strcmp(str, i) == 0)
				return false;
		}
		return true;
	}

	SDL_EnumerationResult enumerate_sprite_dir(void* userdata, const char* dirname, const char* filename) {
		enumerate_dir_args args = *((enumerate_dir_args*)userdata);
		std::vector<char*> expressions = *args.expressions;
		std::vector<char*> poses = *args.poses;

		char* token = strtok((char*)filename, "_");

		if (token != nullptr && !is_in_vector(token, expressions)) {
			expressions.push_back(token);
		}
		// printf("%s\n", token);

		token = strtok(nullptr, "_");

		if (token != nullptr && !is_in_vector(token, poses)) {
			token = strtok(token, ".");
			poses.push_back(token);
		}

		// alles voor _ en alles na _
		// get emotion and pose
		// add pose to poses and expression to expressions if they are not yet in the vector
		// you can add these by dereferencing the pointer to the vectors

		// res = find(_) find first _
		//    	// token = substr(0, res) // get everything to _
		//    	// erase(0, res + 1) remove everything before _ including _

		for (char* i : *args.expressions) {
			printf("%s\n", i);
		}

		printf("/////////////////////////////////////////\n");
		// for (char* i : *args.poses)
		// 	printf("%s\n", i);

		return SDL_ENUM_CONTINUE;
	}

	class Sprite {
	private:
		int x = 0;
		int y = 0;
		int z = 0;
		char* sprite_name;
		std::vector<char*> pose_types;
		std::vector<char*> expression_types;
		int index_expression = 0;
		int index_pose = 0;
		SDL_Texture* texture;

	public:
		Sprite(char* sprite/*, SDL_Texture* texture*/) {
			sprite_name = sprite;
			char* buffer = nullptr;
			this->texture = texture;

			SDL_asprintf(&buffer, "assets/%s", sprite);
			// if (surface == nullptr) {
			//   printf("Could not load file at %s as surface: %s\n", path, SDL_GetError());
			//   return nullptr;
			// }

			enumerate_dir_args args = (enumerate_dir_args){ .poses = &pose_types, .expressions = &expression_types };

			SDL_EnumerateDirectory(buffer, enumerate_sprite_dir, (void*)(&args));
			printf("hello\n");

			SDL_free(buffer);
		}

		inline void set_x_pos(int position) {
			x = position;
			// -> adress func
			// inline -> body van func plak waar word aangeroepen
		}

		inline void set_y_pos(int position) {
			y = position;
		}

		inline void set_position(int x_position, int y_position) {
			x = x_position;
			y = y_position;
		}

		inline void set_expression() {

		}

		inline void set_pose() {

		}

		inline SDL_Texture* get_texture() {
			return texture;
		}

		void render() {

		}

	};

	static render_targets_t render_targets;

	// render update function
	// elke keer opnieuw renderen clear renderer
	// render buffer cleanup function

	// set background of render targets
    void set_background(SDL_Renderer* renderer, char* path) {
    	if (render_targets.background != nullptr) {
    		SDL_DestroyTexture(render_targets.background);
    	}

    	SDL_Surface* surface = SDL_LoadSurface(path);

		if (surface == nullptr) {
			printf("Could not load file at %s as surface: %s\n", path, SDL_GetError());
			return;
		}

    	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

    	if (texture == nullptr) {
    		printf("Could not convert surface to texture: %s\n", SDL_GetError());
    		return;
    	}

		render_targets.background =  texture;
		SDL_DestroySurface(surface);
		// SDL_DestroyTexture(texture);
    }

	// add new sprite to render
	Sprite* add_sprite(SDL_Renderer* renderer, char* name) {

  //   	const char* path = strcat("assets/", name);
	 //
  //   	SDL_Surface* surface = SDL_LoadSurface(path);
	 //
		// printf("%s\n", path); //debug line
  // 		if (surface == nullptr) {
  // 			printf("Could not load file at %s as surface: %s\n", path, SDL_GetError());
  // 			return nullptr;
  // 		}

	    // SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

    	Sprite* sprite = new Sprite(name);

  		render_targets.sprites.push_back(sprite);
  		return sprite;
    }

	void move_sprite() {

    }

	void update_renderer(SDL_Renderer* renderer) {
    	SDL_RenderClear(renderer);
	    if (render_targets.background != nullptr) {
	    	if (!SDL_RenderTexture(renderer, render_targets.background, nullptr, nullptr)) {
	    		printf("Could not write texture to renderer: %s\n", SDL_GetError());
	    		return;
	    	}
	    }

    	// for (Sprite* sprite: render_targets.sprites) {
    	// 	// SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, sprite);
    	// 	SDL_Texture* texture = sprite->get_texture();
    	// 	if (!SDL_RenderTexture(renderer, texture, nullptr, nullptr)) {
    	// 		printf("Could not write texture to renderer: %s\n", SDL_GetError());
    	// 		return;
    	// 	}
    	// 	SDL_DestroyTexture(texture);
    	// }

    	SDL_RenderPresent(renderer);
    }

	void clean_buffer() {
	    if (render_targets.background != nullptr) {
	    	SDL_DestroyTexture(render_targets.background);
	    }

	    for (Sprite* sprite: render_targets.sprites) {
	    	if (sprite != nullptr) {
	    		delete sprite;
	    	}
	    }
    }
}

#endif
