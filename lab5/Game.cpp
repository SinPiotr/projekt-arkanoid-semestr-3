#include "Game.h" 
#include <iostream>
#include "Scoring.h"


game::game(sf::RenderWindow& window) : m_window(window)
{
    m_paletka.set();
    m_pilka.set();

    const int rows = 6;
    const int cols = 7;
    const float blockWidth = (width - (cols - 1) * 2.f) / cols;
    const float blockHeight = 25.f;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            Stone stone;
            int L = (i < 1) ? 3 : (i < 3) ? 2 : 1;
            stone.set(sf::Vector2f(j * (blockWidth + 2.f), i * (blockHeight + 2.f)), sf::Vector2f(blockWidth, blockHeight), L);
            blocks.push_back(stone);
        }
    }
}



void game::reset(Scoring& score)
{
    m_paletka.set();
    m_pilka.set();

    const int rows = 6;
    const int cols = 7;
    const float blockWidth = (width - (cols - 1) * 2.f) / cols;
    const float blockHeight = 25.f;
    blocks.clear();
	score.resetScore();

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            Stone stone;
            int L = (i < 1) ? 3 : (i < 3) ? 2 : 1;
            stone.set(sf::Vector2f(j * (blockWidth + 2.f), i * (blockHeight + 2.f)), sf::Vector2f(blockWidth, blockHeight), L);
            blocks.push_back(stone);
        }
    }
}

void game::update(Scoring& score)
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.move_left();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.move_right();
    }

    m_paletka.borders(width);

    m_pilka.move();
    m_pilka.colision(width, height);

    for (auto& block : blocks)
    {
        bool BlockColission = m_pilka.colideBlock(block);
        if (BlockColission)
        {
            block.hit();
			score.addScore();
        }
    }

    if (m_pilka.colidePaddle(m_paletka))
    {
        std::cout << "Kolizja z paletką!" << std::endl;
    }

    if (m_pilka.lose(height))
    {
        std::cout << "Przegrałeś!" << std::endl;
    }
}

void game::render()
{
    
    for (auto& block : blocks)
    {
        block.draw(m_window);
    }

    m_paletka.draw(m_window);
    m_pilka.draw(m_window);
    
}

void game::load(const sf::Vector2f paletka, const sf::Vector2f pilkav, const sf::Vector2f pilkap, const std::vector<Stone>& blocks)
{
	m_paletka.setPosition(paletka.x, paletka.y);
	m_pilka.setPosition(pilkap.x, pilkap.y, pilkav.x, pilkav.y);
	this->blocks = blocks;
}