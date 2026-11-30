#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "stone.h"
#include "Pilka.h"
#include "Paletka.h"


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
    void update();
    void render();
                      
};