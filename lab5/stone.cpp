#include "stone.h"
#include <iostream>
#include <array>
#include <vector>
#include <SFML/Graphics.hpp>


const std::array<sf::Color, 4> Stone::m_colorLUT = {
		sf::Color::Transparent, // L = 0
		sf::Color::Red,         // L = 1
		sf::Color::Yellow,      // L = 2
		sf::Color::Blue         // L = 3
};

void Stone::set(sf::Vector2f position, sf::Vector2f size, int hp)
{
	this->setPosition(position);
	this->setSize(size);
	m_hp = hp;
	m_isAlive = true;
	setOutlineThickness(2.f);
	updatecolor();
}

void Stone::hit()
{
	if (m_isAlive)
	{
		m_hp -= 1;
		updatecolor();
		if (m_hp <= 0)
		{
			m_isAlive = false;
		}
	}
}

void Stone::updatecolor()
{
	this->setFillColor(m_colorLUT[m_hp]);
}

bool Stone::isDestroyed() const
{
	return !m_isAlive;
}

void Stone::draw(sf::RenderWindow& window)
{
	if (m_isAlive)
	{
		window.draw(*this);
	}
}