#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Paletka
{
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    void set()
    {
        x = 300.0f;
        y = 400.0f;
        wysokosc = 10.0f;
        szerokosc = 100.0f;
        predkosc = 5.0f;

        shape.setSize(sf::Vector2f(szerokosc, wysokosc));
        shape.setOrigin(sf::Vector2f(szerokosc / 2.0f, wysokosc / 2.0f));
        shape.setPosition(sf::Vector2f(x, y));
        shape.setFillColor(sf::Color::Blue);
    }

    void move_left()
    {
        x -= predkosc; 
        shape.setPosition(x, y);
    }

    void move_right()
    {
        x += predkosc; 
        shape.setPosition(x, y);
    }

    void borders(float width)
    {
        
        if (x - szerokosc / 2.0f < 0)
        {
            x = szerokosc / 2.0f;
        }
        else if (x + szerokosc / 2.0f > width)
        {
            x = width - szerokosc / 2.0f;
        }

        shape.setPosition(x, y);
    }

    void draw(sf::RenderTarget& target)
    {
        target.draw(shape);
    }

	void setPosition(float newX, float newY)
	{
		x = newX;
		y = newY;
		shape.setPosition(x, y);
	}

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};