#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Scoring.h"
#include <fstream>

void Scoring::resetScore()
{
	CurentScore = 0;
}


void Scoring::addScore()
{
	CurentScore += 1;
}

void Scoring::updateHighScore()
{
	if (CurentScore > HighScore)
	{
		HighScore = CurentScore;
	}
}

void Scoring::savingScores()
{
	AllScores.push_back(CurentScore);
	std::ofstream file("scores.txt");
	if (file.is_open())
	{
		for (const auto& score : AllScores)
		{
			file << score << std::endl;
		}
		file.close();
	}
	else
	{
		std::cerr << "Nie można otworzyć pliku do zapisu wyników." << std::endl;
	}
}


void Scoring::loadingScores()
{
	std::ifstream file("scores.txt");
	AllScores.clear();
	if (file.is_open())
	{
		int score;
		while (file >> score)
		{
			AllScores.push_back(score);
			if (score > HighScore)
			{
				HighScore = score;
			}
		}
		file.close();
	}
	else
	{
		std::cerr << "Nie można otworzyć pliku do odczytu wyników." << std::endl;
	}
}


void Scoring::saveCurentScore()
{
	AllScores.push_back(CurentScore);
}

void Scoring::displayScores(sf::RenderWindow& window)
{
	sf::Font font;
	if (!font.loadFromFile("arial.ttf"))
	{
		std::cerr << "Nie można załadować czcionki." << std::endl;
		return;
	}
	sf::Text text;
	text.setFont(font);
	text.setCharacterSize(24);
	text.setFillColor(sf::Color::White);
	float yOffset = 50.f; 
	for (const auto& score : AllScores)
	{
		text.setString("Wynik: " + std::to_string(score));
		text.setPosition(50.f, yOffset);
		window.draw(text);
		yOffset += 30.f;
	}
}

void Scoring::PrintCurrentScore(sf::RenderWindow& window)
{
	sf::Font font;
	if (!font.loadFromFile("arial.ttf"))
	{
		std::cerr << "Nie można załadować czcionki." << std::endl;
		return;
	}
	sf::Text text;
	text.setFont(font);
	text.setCharacterSize(24);
	text.setFillColor(sf::Color::White);
	text.setString("Aktualny wynik: " + std::to_string(CurentScore));
	text.setPosition(50.f, 420.f);
	window.draw(text);
}