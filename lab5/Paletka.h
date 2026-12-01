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
    void set();

    void move_left();

    void move_right();

    void borders(float width);

    void draw(sf::RenderTarget& target);

    void setPosition(float newX, float newY);

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};