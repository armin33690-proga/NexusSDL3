# NexusSDL3
This is a wrapper around SDL3 designed to simplify the creation of windows and renderers. This is an alpha version; new features will be added in the future, and any potential issues will be resolved.


✨ Features
Simplified API: Reduces boilerplate code for window and renderer management.
RAII Compliant: Automatic resource management to prevent memory leaks.
Lightweight: Zero overhead, just a clean wrapper over SDL3.


🛠️ Prerequisites
SDL3 Library installed on your system.
A C++ compiler supporting C++17 or higher.

 💻 Quick Start
 Sample code for how to work with a wrapper:
 
 #include <SDL3/SDL.h>
#include "NexusSDL3.h"
//Examples of how to work with Wrapper NexusSDL3.
int main()
{
    //In the first step, we create an object of the NexusSDL3 class to use the wrapper called nexus.
    NexusSDL3 nexus;
    //As in Wrapper himself, to set up SDL3, we use the SDL_init function, which exists in Wrapper, and we also use an if to check the creation of SDL.
    if (nexus.Sdl_Init())
    {
        //Here we call the two functions of window construction and renderer construction, and we give the features of the window as a parameter to the window construction function.
        nexus.Create_Window("Test wrapper SDL3" , 720 , 1600 , true , true , false);
        //Since you may want to use rendering methods such as SDL_SETRenderDrawColor or ..., we create a sdl_render * and then call the window creation function.
        SDL_Renderer* renderer = nexus.Create_Render();
        //Finally, we call the SDL closing function.
        nexus.Sdl_Quit();
    }
}
