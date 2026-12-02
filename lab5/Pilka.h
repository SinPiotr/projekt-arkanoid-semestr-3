#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Paletka.h"
#include "stone.h"


using namespace std;

class Pilka
{
private:
	float x;
	float y;
	float promien;
	float predkosc_x;
	float predkosc_y;
	sf::CircleShape shape;

public:
	void set();

	void move();

	void bouncex();

	void bouncey();

	bool lose(float height);

	void colision(float width, float height);
	

	bool colidePaddle(const Paletka& paletka);
	
	bool colideBlock(const Stone& block);
	

	void draw(sf::RenderTarget& target);
	

	void setPosition(float newX, float newY, float newPredkoscX, float newPredkoscY);
	


	float getX() const { return x; }
	float getY() const { return y; }
	float getPromien() const { return promien; }
	float getPredkoscX() const { return predkosc_x; }
	float getPredkoscY() const { return predkosc_y; }
};