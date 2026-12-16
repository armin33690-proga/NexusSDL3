/*
 * @file NexusSDL3.h
 * @author armin33980-proga(Armin)
 * @brief A lightweight, high-level wrapper for SDL3 to simplify window and renderer management.
 * @version v0.1.0Alpha
 * @date 2026-12-16
 * 
 * @copyright Copyright (c) 2026 Armin
 * 
 * This library is designed to provide a more intuitive interface for SDL3,
 * focusing on the RAII pattern and ease of use to facilitate rapid prototyping of SDL3-related tasks.
 */

#ifndef NEXUSSDL3_H
#define NEXUSSDL3_H

#include <SDL3/SDL.h>
#include <iostream>

class NexusSDL3
{
    private:
    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_render = nullptr;
    public:
    
    bool Sdl_Init(void)
    {
        if(!SDL_Init(SDL_INIT_VIDEO))
        {
            std::cerr << "error = " << SDL_GetError() << '\n';
            return false;
        }
        return true;
    }
    
    //For convenience when writing boolean parameters, I used the names 'tf' and 't' stands for 'true', and 'f' stands for 'false'.
    SDL_Window* Create_Window(const char* TITLE , int width , int height , bool enable_OpenGL, bool fullscrean, bool resizable)
    {
        SDL_PropertiesID props = SDL_CreateProperties();
        //I used this conditional command to check if the props was created, and if it was not created, the program would not crash and return the nullptr. I also used the bets.
        if (props == 0)
        {
            std::cerr << "error = " << SDL_GetError() << '\n';
            return nullptr;
        }
        SDL_SetStringProperty(props , SDL_PROP_WINDOW_CREATE_TITLE_STRING , TITLE);
        SDL_SetNumberProperty(props , SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER , width);
        SDL_SetNumberProperty(props , SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER , height);
        SDL_SetBooleanProperty(props , SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN , enable_OpenGL);
        SDL_SetBooleanProperty(props , SDL_PROP_WINDOW_CREATE_FULLSCREEN_BOOLEAN , fullscrean);
        SDL_SetBooleanProperty(props , SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN , resizable);
        
        m_window = SDL_CreateWindowWithProperties(props);
        //Using a conditional statement again for checking.
        if (m_window == nullptr)
        {
            std::cerr << "error = " << SDL_GetError() << '\n';
            SDL_DestroyProperties(props);
            return nullptr;
        }
        SDL_DestroyProperties(props);
        return m_window;
    }
    
    SDL_Renderer* Create_Render(void)
    {
        m_render = SDL_CreateRenderer(m_window , nullptr);
        if(m_render == nullptr)
        {
            std::cerr << "error = " << SDL_GetError() << '\n';
            //I also used this command so that if the renderer fails to be created, the window is destroyed as well, preventing a memory leak in the system.
            SDL_DestroyWindow(m_window);
            return nullptr;
        }
        return m_render;
    }
    
    //I used a separate function to shut down SDL rather than a destructor, because there might be other objects—besides the window and the renderer—that still require SDL3.
    void Sdl_Quit(void)
    {
        SDL_Quit();
    }
    
    //I used a destructor to ensure that the resources associated with the window and the renderer are released when the class instance's lifetime ends.
    ~NexusSDL3()
    {
        if (m_render) SDL_DestroyRenderer(m_render);
        if (m_window) SDL_DestroyWindow(m_window);
    }
};
#endif
