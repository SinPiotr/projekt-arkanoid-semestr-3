#include <iostream>
#include "GameState.h"
#include "Paletka.h"
#include "Pilka.h"
#include "stone.h"
#include <fstream>
#include "Game.h"
#include <string>

void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& blocks)
{
	
	ballVelocity = sf::Vector2f(pilka.getPredkoscX(), pilka.getPredkoscY());
	padelPosition = sf::Vector2f(paletka.getX(), paletka.getY());
	ballPosition = sf::Vector2f(pilka.getX(), pilka.getY());

	this->blocks.clear();
	for (const auto& b : blocks)
	{
		if (b.isAlive()) 
		{
			this->blocks.push_back(b);
		}
	}
	
	
}


bool GameState::saveToFile(const std::string& filename)
{
	std::ofstream file(filename);
	if (!file.is_open())
	{
		std::cerr << "Nie można otworzyć pliku do zapisu: " << filename << std::endl;
		return false;
	}
	file << "Paddle " << padelPosition.x << " " << padelPosition.y << std::endl;
	file << "Ball" << ballPosition.x << " " << ballPosition.y << " " << ballVelocity.x << " " << ballVelocity.y << std::endl;
	file << "Blocks count: " << blocks.size() << std::endl;
	for (const auto& block : blocks)
	{
		file << block.getPosition().x << " " << block.getPosition().y << " " << block.getHP() << std::endl;
	}
	file.close();
	return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
	{
		std::cerr << "Nie można otworzyć pliku do odczytu: " << filename << std::endl;
		return false;
	}
	string line;
	
	return true;
}