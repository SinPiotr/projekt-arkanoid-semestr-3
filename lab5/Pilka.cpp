#include <iostream>
#include <SFML/Graphics.hpp>
#include "Pilka.h"
#include "stone.h"
#include "Paletka.h"



void Pilka::set()
{
	x = 380.0;
	y = 200.0;
	promien = 10.0;
	predkosc_x = 3.0;
	predkosc_y = 3.0;

	shape.setRadius(promien);
	shape.setPosition(sf::Vector2f(x, y));
	shape.setOrigin(sf::Vector2f(promien, promien));
	shape.setFillColor(sf::Color::Red);
}

void Pilka::move()
{
	x += predkosc_x;
	y += predkosc_y;
	shape.setPosition(x, y);
}

void Pilka::bouncey()
{
	predkosc_y = -predkosc_y;
}

void Pilka::bouncex()
{
	predkosc_x = -predkosc_x;
}

bool Pilka::lose(float height)
{
	if (y + promien >= height)
	{
		return true;
	}
	return false;
}


void Pilka::colision(float width, float height)
{
	if (x - promien <= 0 || x + promien >= width)
	{
		bouncex();
	}
	if (y - promien <= 0)
	{
		bouncey();
	}
}

bool Pilka::colidePaddle(const Paletka& paletka)
{
	float paddleX = paletka.getX();
	float paddleY = paletka.getY();
	float paddleWidth = paletka.getSzerokosc();
	float paddleHeight = paletka.getWysokosc();
	if (x >= paddleX - paddleWidth / 2 && x <= paddleX + paddleWidth / 2 && y + promien >= paddleY - paddleHeight / 2 && y - promien < paddleY + paddleHeight / 2)
	{
		bouncey();
		y = (paddleY - paddleHeight / 2) - promien;
		shape.setPosition(x, y);
		return true;
	}
	return false;
}


bool Pilka::colideBlock(const Stone& block)
{
	if (block.isDestroyed())
	{
		return false;
	}
	sf::FloatRect blockBounds = block.getGlobalBounds();
	sf::FloatRect ballBounds = shape.getGlobalBounds();
	if (ballBounds.intersects(blockBounds))
	{
		bouncey();
		return true;
	}
	return false;
}

void Pilka::draw(sf::RenderTarget& target)
{
	target.draw(shape);
}

void Pilka::setPosition(float newX, float newY, float newPredkoscX, float newPredkoscY)
{
	x = newX;
	y = newY;
	predkosc_x = newPredkoscX;
	predkosc_y = newPredkoscY;
	shape.setPosition(x, y);
}