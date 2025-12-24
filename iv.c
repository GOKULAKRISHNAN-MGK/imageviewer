#include<stdio.h>
#include<stdlib.h>
#include<SDL2/SDL.h>

int main()
{
	FILE *in = stdin;
	char *pthrowaway = calloc(1000, sizeof(char));
	// Read the first line (Specifier P3 or P6)
	fgets(pthrowaway, 1000, in);
	// Read the second line (Comment)
	fgets(pthrowaway, 1000, in);
	// Read the third line (Dimensions - Width X Height)
	char *pdimensions = calloc(1000, sizeof(char));
	fgets(pdimensions, 1000, in);
	// Read the fourth line (Max Color Value - Ignore it)
	fgets(pthrowaway, 1000, in);
	free(pthrowaway);
	int width = -1;
	int height = -1;
	sscanf(pdimensions, "%d %d\n", &width, &height);
	free(pdimensions);
	printf("Width: %d, Height: %d\n", width, height);
        SDL_Window *pWindow =  SDL_CreateWindow("Image Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);    
     	SDL_Surface *pSurface =  SDL_GetWindowSurface(pWindow);
	
	Uint32 color = 0;
	SDL_Rect pixel = (SDL_Rect){0,0,1,1};
	for(int y=0; y<height; y++) {
		for (int x=0; x<width; x++) {
			Uint8 r,g,b;
			r = (char) getchar();
			g = (char) getchar();
			b = (char) getchar();
			color = SDL_MapRGB(pSurface->format, r, g, b);
			pixel.x=x;
			pixel.y=y;
			SDL_FillRect(pSurface, &pixel, color);
		}
	}
        SDL_UpdateWindowSurface(pWindow);
	
	int app_running = 1;	
	while (app_running) {
   		SDL_Event event;
    		while (SDL_PollEvent(&event)) {          
			if(event.type == SDL_QUIT) {
				app_running = 0;
			}
		}
		SDL_Delay(100);
	}	
}
