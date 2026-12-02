#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "stone.h"
#include "Pilka.h"
#include "Paletka.h"
#include "GameState.h"
#include "Scoring.h"


class game
{
private:
    sf::RenderWindow& m_window; 
    sf::Clock m_deltaClock;

    const float width = 640.f;
    const float height = 480.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> blocks;


    
    

public:
    game(sf::RenderWindow& window); 
    void update(Scoring& score);
    void render();
	void load(const sf::Vector2f paletka, const sf::Vector2f pilkav, const sf::Vector2f pilkap, const std::vector<Stone>& blocks);
    void reset(Scoring& score);

	Paletka getPaddle() const { return m_paletka; }
	Pilka getBall() const { return m_pilka; }
	std::vector<Stone> getBlocks() const { return blocks; }
                      
};