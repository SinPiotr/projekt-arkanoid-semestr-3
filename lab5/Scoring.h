#pragma once
#include <iostream>
#include <vector>
#include <SFML/Graphics.hpp>

class Scoring
{
private:

	int CurentScore, HighScore;
	std::vector<int> AllScores;



public:
	
	void loadingScores();

	void savingScores();

	void addScore();
	
	void updateHighScore();

	void saveCurentScore();

	void resetScore();

	void displayScores(sf::RenderWindow& window);

	void PrintCurrentScore(sf::RenderWindow& window);


};

