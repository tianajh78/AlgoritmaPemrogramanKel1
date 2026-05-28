#pragma once
#include <SFML/Graphics.hpp>
#include "Bird.h"
#include "Pipe.h"
#include <vector>
#include <random>

enum class GameState { MainMenu, Playing, GameOver };

class Game
{
public:
	Game(sf::RenderWindow& window);
	void startGameLoop();

private:
	sf::RenderWindow& win;
	sf::Texture bgTexture, groundTexture;
	sf::Sprite bgSprite, groundSprite1, groundSprite2;
	Bird bird;

	GameState currentState;
	bool startGame, runGame, startMonitoring;
	void draw();
	void moveGround(const sf::Time& dt);
	void doProcessing(const sf::Time& dt);
	void checkCollisions();
	void restartGame();
	void countScore();
	void handleMenuClick(sf::Vector2f mousePos); 

	int pipeCounter, pipeSpawnTime, score;
	std::vector<Pipe> pipes;

	std::random_device rd;
	std::mt19937 gen{ rd() };
	std::uniform_int_distribution<int> dist{ -350, -100 };

	sf::RectangleShape startButtonBg, customButtonBg, exitButtonBg;
	sf::Font font;
	sf::Text restartText, scoreText;

	sf::Text titleText, startText, customText, exitText;
};
