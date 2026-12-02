#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include "stone.h"
#include "Pilka.h"
#include "Paletka.h"
#include "Game.h"
#include "Menu.h"
#include "GameState.h"
#include "Scoring.h"

using namespace std;

int main()
{
	const float width = 640;
	const float height = 480;

	sf::RenderWindow m_window;
	m_window.create(sf::VideoMode(static_cast<unsigned int>(width), static_cast<unsigned int>(height)), "arkanoid");
	m_window.setFramerateLimit(60);

	game Game(m_window);

	enum class GameStatus { Menu, Playing, Scores, Load, Exiting };

	GameState gameState;
	
	Scoring score;
	score.loadingScores();


	Menu menu(width, height);
	GameStatus currentState = GameStatus::Menu;

	while (m_window.isOpen())
	{
		sf::Event event;
		while (m_window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				m_window.close();
			}

			if (event.type == sf::Event::KeyPressed)
			{
				if (currentState == GameStatus::Menu)
				{
					if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W)
					{
						menu.przesunG();
					}
					else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S)
					{
						menu.przesunD();
					}
					else if (event.key.code == sf::Keyboard::Enter)
					{
						switch (menu.getSelectedItem())
						{
						case 0: // Nowa gra
							currentState = GameStatus::Playing;
							Game.reset(score);
							break;
						case 1: // Ostatnie wyniki
							currentState = GameStatus::Scores;
							score.loadingScores();
							break;
						case 2: // Wczytaj stan gry
							currentState = GameStatus::Load;
							break;
						case 3: // Wyjscie
							currentState = GameStatus::Exiting;
							break;
						}
					}
				}
				else if (event.key.code == sf::Keyboard::Escape)
				{
					// Powrót do menu z rozgrywki lub ekranu wyników
					currentState = GameStatus::Menu;
				}
	
			}
			if (event.key.code == sf::Keyboard::P)
			{
				gameState.capture(Game.getPaddle(), Game.getBall(), Game.getBlocks());
				if(!gameState.saveToFile("game_state.txt"))
				{
					cout << "Błąd podczas zapisu stanu gry." << std::endl;
				}
				else
				{
					cout << "Stan gry zapisany pomyślnie." << std::endl;
				}
			}
		}

		m_window.clear(sf::Color(20, 20, 30));

		switch (currentState)
		{
		case GameStatus::Menu:
			menu.draw(m_window);
			break;

		case GameStatus::Playing:
			Game.update(score);
			Game.render();
			score.PrintCurrentScore(m_window);
			break;

		case GameStatus::Scores:
			
			score.displayScores(m_window);
			break;

		case GameStatus::Load:
			gameState.loadFromFile("game_state.txt");
			Game.load(gameState.getPaddlePosition(), gameState.getBallVelocity(), gameState.getBallPosition(), gameState.getBlocks());
			currentState = GameStatus::Playing;
			break;
		case GameStatus::Exiting:
			m_window.close();
			break;
		}

		m_window.display();
	}

	return 0;
}