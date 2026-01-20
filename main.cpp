#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]) {
	SDL_SetLogPriorities(SDL_LOG_PRIORITY_VERBOSE);

	// Initialize SDL
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
		return 1;
	}
	// Create a window
	SDL_Window* window = SDL_CreateWindow("SDL3 Window",
										  800, 600,
										  0);
	if (!window) {
		SDL_Log("Could not create window: %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        NULL
    );

    bool running = true;
    SDL_Event event;

    // 定义三个顶点
    SDL_Vertex vertices[3];

    // 顶点 1（红色）
    vertices[0].position = { 400.0f, 100.0f };
    vertices[0].color = { 255, 0, 0, 255 };
    vertices[0].tex_coord = { 0.0f, 0.0f };

    // 顶点 2（绿色）
    vertices[1].position = { 200.0f, 500.0f };
    vertices[1].color = { 0, 255, 0, 255 };
    vertices[1].tex_coord = { 0.0f, 0.0f };

    // 顶点 3（蓝色）
    vertices[2].position = { 600.0f, 500.0f };
    vertices[2].color = { 0, 0, 255, 255 };
    vertices[2].tex_coord = { 0.0f, 0.0f };

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        // 绘制三角形
        SDL_RenderGeometry(
            renderer,
            NULL,       // 无纹理
            vertices,
            3,
            NULL,
            0
        );

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
	return 0;
}




