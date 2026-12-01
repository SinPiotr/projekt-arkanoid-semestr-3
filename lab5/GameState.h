#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include "stone.h"
#include "Pilka.h"
#include <fstream>
#include "Game.h"

class GameState
{
public:
	
	void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& blocks);

	bool saveToFile(const std::string& filename);

	bool loadFromFile(const std::string& filename);

	sf::Vector2f getPaddlePosition() const { return padelPosition; }
	sf::Vector2f getBallPosition() const { return ballPosition; }
	sf::Vector2f getBallVelocity() const { return ballVelocity; }
	std::vector<Stone> getBlocks() const { return blocks; }


private:
	sf::Vector2f padelPosition;
	sf::Vector2f ballPosition;
	sf::Vector2f ballVelocity;
	std::vector<Stone> blocks;
};

