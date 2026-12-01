#pragma once
#include <iostream>
#include <ostream>

#include "Vector2.h"
#include <SDL3/SDL.h>


class Drawable
{
public:
    Vector2 m_position{0,0};
    Vector2 m_anchor{0,0};
    
    Vector2 m_size{0,0};
    
    
    Drawable(const Vector2& size) : m_position(0,0), m_size(size) {} 
    
    virtual ~Drawable() = default;
    
    virtual void Draw(SDL_Renderer* renderer)const = 0;
    
    void SetPosition(Vector2 newPosition, Vector2 anchor);
    
};



class Rectangle : public Drawable
{
    public:
    
    Rectangle(float width, float height) : Drawable(Vector2{width,height}) {}
    
    void Draw(SDL_Renderer* renderer)const override
    {        
        SDL_RenderLine(renderer,m_position.x, m_position.y, m_size.x, m_position.y);
        SDL_RenderLine(renderer,m_position.x, m_position.y, m_position.x, m_size.y);
        SDL_RenderLine(renderer,m_size.x, m_position.y, m_size.x, m_size.y);
        SDL_RenderLine(renderer,m_position.x, m_size.y, m_size.x, m_size.y);
    }
    
};


class Circle : public Drawable
{
public:
    float _width = 0;
    float _height = 0;
    
    Circle(float width, float height) : _height(height), _width(width),  Drawable(Vector2{width,height}) {}
    
    void Draw(SDL_Renderer* renderer)const override
    {
        double angle = 0.0;
        float radius = _width / 2;
        
        int prevX = radius + radius;
        int prevY = radius;
    
        for (int i = 0; i < 21; i++)
        {
            angle = i * 0.314f;
            int x = radius + (radius * cos(angle));
            int y = radius + (radius * sin(angle));
            SDL_RenderLine(renderer, prevX, prevY, x, y);
            prevX = x;
            prevY = y;
        }
    }
    
    void test(){std::cout << "Draw Rectangle";}
};