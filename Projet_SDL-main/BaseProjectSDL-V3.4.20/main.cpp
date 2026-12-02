#include <string>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Drawable.h"
#include <vector>

void DrawHorizontalLine(SDL_Renderer* renderer, int x, int y, int length)
{
    for (int i = 0 ; i < length; i++)
    {
        SDL_RenderPoint(renderer, x + i, y);
    }
}

void DrawVerticalLine(SDL_Renderer* renderer, int x, int y, int length)
{
    for (int i = 0 ; i < length; i++)
    {
        SDL_RenderPoint(renderer, x, y + i);
    }
}

void DrawRectangle(SDL_Renderer* renderer, int x, int y, int width, int height)
{

    SDL_RenderLine(renderer,x, y, x, y + width);
    

    SDL_RenderLine(renderer,x, y + width, x + height, y + width);
    
    
    SDL_RenderLine(renderer,x, y, x + width, y);
    
    SDL_RenderLine(renderer,x + width, y, x + width, y + height);
    
}

void DrawCircle(SDL_Renderer* renderer, int centerX, int centerY, int radius, int precision) {
    if (precision < 0) { precision = 3; }
    
    double step = (2 * 3.14) / precision;
    
    double angle = 0.0;
    
    int prevX = centerX + radius;
    int prevY = centerY;
    
    for (int i = 0; i < precision; i++)
    {
        angle = i * step;
        int x = centerX + radius * cos(angle);
        int y = centerY + radius * sin(angle);
        SDL_RenderLine(renderer, prevX, prevY, x, y);
        prevX = x;
        prevY = y;
    }
}

int main(int argc, char* argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation impossible : %s", SDL_GetError());
        return 1;
    }


    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (!SDL_CreateWindowAndRenderer(
        "Test SDL3", 800, 600, 0, &window, &renderer)) {
        SDL_Log("Creation impossible : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    bool running = true;
        Uint8 red = 0;
    int addColor = 10;
    
    int i = 1;
    
    
    Drawable* draw[10];

    for (int j = 1; j < 12; j++)
    {
        std::string path = "image" + std::to_string(j) + ".bmp";
        draw[j] = new Image(800,600,path);
    }
    
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            
                red += addColor;
                if (red > 240)
                {
                    addColor = -10;
                }
                else if (red < 10)
                {
                    addColor = 10;
                }
            if (i < 11)
            {
                i++;
            }
            else
            {
                i = 1;
            }

            
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, red, 40, 60, 255);
        SDL_RenderClear(renderer);

        draw[i]->Draw(renderer);
        //SDL_RenderPresent(renderer);
        
        Drawable* cir = new Circle(100,100);
        Drawable* cir2 = new Circle(100,100);
        Drawable* cir3 = new Circle(100,100);
        Drawable* cir4 = new Circle(100,100);
        
        Drawable* rec = new Rectangle(100,100);
        Drawable* rec2 = new Rectangle(100,100);
        Drawable* rec3 = new Rectangle(100,100);
        Drawable* rec4 = new Rectangle(100,100);
        Drawable* rec5 = new Rectangle(100,100);
        
        //Drawable* im = new Image(200,200,"image1.bmp");
        
        if (i < 11)
        {
            i++;
        }
        else
        {
            i = 1;
        }
        
        //SDL_SetRenderDrawColor(renderer, 10, 250, 60, 255);
        
        // DrawHorizontalLine(renderer, 100 , 100, 50);
        // DrawVerticalLine(renderer, 100 , 100, 50);
        //
        // DrawCircle(renderer, 400, 400, 50, 100);
        //
        //
        // SDL_RenderLine(renderer, 100, 100, 100, 50);
        //  
        //DrawRectangle(renderer, 200, 200, 50, 50);

        
       

        
        rec->SetPosition(Vector2(0, 0) , Vector2(0.0, 0.0));
        rec2->SetPosition(Vector2(799, 0) , Vector2(1, 0.0));
        rec3->SetPosition(Vector2(0, 599) , Vector2(0, 1));
        rec4->SetPosition(Vector2(799, 599) , Vector2(1, 1));
        rec5->SetPosition(Vector2(400, 300) , Vector2(0.5, 0.5));
        
        cir->SetPosition(Vector2(400, 300) , Vector2(0, 0));
        cir2->SetPosition(Vector2(400, 300) , Vector2(0, 1));
        cir3->SetPosition(Vector2(400, 300) , Vector2(1, 0));
        cir4->SetPosition(Vector2(400, 300) , Vector2(1, 1));
        
       // im->SetPosition(Vector2(400, 300) , Vector2(0.5, 0.5));
        //im->Draw(renderer);
        
        cir->Draw(renderer);
        cir2->Draw(renderer);
        cir3->Draw(renderer);
        cir4->Draw(renderer);
        
        
        rec->Draw(renderer);
        rec2->Draw(renderer);
        rec3->Draw(renderer);
        rec4->Draw(renderer);
        rec5->Draw(renderer);
        
        
        
      
        SDL_RenderPresent(renderer);
        
       
        SDL_Delay(16);
    }


    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
