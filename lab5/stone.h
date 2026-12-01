#pragma once
#include <iostream>
#include <array>
#include <vector>
#include <SFML/Graphics.hpp>



class Stone : public sf::RectangleShape
{
	

private:

	int m_hp;
	bool m_isAlive;
	static const std::array<sf::Color, 4> m_colorLUT;
	

public:

	void set(sf::Vector2f position, sf::Vector2f size, int hp);



	void hit();
	

	void updatecolor();
	

	bool isDestroyed() const;
	

	void draw(sf::RenderWindow& window);

	int getHP() const { return m_hp; }
	bool isAlive() const { return m_isAlive; }
	static const std::array<sf::Color, 4>& getColorLUT() { return m_colorLUT; }

	


};

