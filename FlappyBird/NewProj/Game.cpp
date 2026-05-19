#include "Game.h"
#include "Globals.h"
#include <string>

Game::Game(sf::RenderWindow& window) :
	win(window),
	bgSprite(bgTexture),
	groundSprite1(groundTexture),
	groundSprite2(groundTexture),
	restartText(font),
	scoreText(font),
	startGame(false), runGame(true), pipeCounter(0), pipeSpawnTime(150), score(0), startMonitoring(false)
{
	win.setFramerateLimit(60);

	(void)bgTexture.loadFromFile("E:/VS Comunity/FlappyBird/NewProj/assets/bg.png");
	bgSprite.setTexture(bgTexture, true);
	bgSprite.setScale({ (float)WinWidth / bgTexture.getSize().x, (float)WinHeight / bgTexture.getSize().y });
	bgSprite.setPosition({ 0.f, 0.f });

	(void)groundTexture.loadFromFile("E:/VS Comunity/FlappyBird/NewProj/assets/ground.png");
	groundSprite1.setTexture(groundTexture, true);
	groundSprite2.setTexture(groundTexture, true);
	float gScale = (float)WinWidth / groundTexture.getSize().x;
	groundSprite1.setScale({ gScale, gScale });
	groundSprite2.setScale({ gScale, gScale });
	groundSprite1.setPosition({ 0.f, 600.f });
	groundSprite2.setPosition({ groundSprite1.getGlobalBounds().size.x, 600.f });

	(void)font.openFromFile("E:/VS Comunity/FlappyBird/NewProj/assets/arial.ttf");

	scoreText.setFont(font);
	scoreText.setCharacterSize(30);
	scoreText.setFillColor(sf::Color::Black);
	scoreText.setPosition({ 15.f, 15.f });
	scoreText.setString("Score: 0");

	restartText.setFont(font);
	restartText.setCharacterSize(35);
	restartText.setFillColor(sf::Color::White);
	restartText.setString("Click here to Restart");

	// Logika centering tepat di tengah area coklat
	sf::FloatRect textRect = restartText.getLocalBounds();
	restartText.setOrigin({ textRect.size.x / 2.0f, textRect.size.y / 2.0f });
	restartText.setPosition({ (float)WinWidth / 2.0f, 685.f });

	Pipe::loadTextures();
}

void Game::startGameLoop() {
	sf::Clock clock;
	while (win.isOpen()) {
		sf::Time dt = clock.restart();
		while (const std::optional event = win.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				win.close();
			}
			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
				if (runGame) {
					if (keyPressed->code == sf::Keyboard::Key::Enter && !startGame) {
						startGame = true;
						bird.setShouldFly(true);
					}
					if (keyPressed->code == sf::Keyboard::Key::Space && startGame) {
						bird.flapBird(dt);
					}
				}
			}
			else if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
				if (mousePressed->button == sf::Mouse::Button::Left && !runGame) {
					sf::Vector2f mousePos = { (float)mousePressed->position.x, (float)mousePressed->position.y };
					if (restartText.getGlobalBounds().contains(mousePos)) {
						restartGame();
					}
				}
			}
		}
		doProcessing(dt);
		draw();
		win.display();
	}
}

void Game::draw() {
	win.clear(sf::Color::Cyan);
	win.draw(bgSprite);
	for (Pipe& pipe : pipes) {
		win.draw(pipe.spriteDown);
		win.draw(pipe.spriteUp);
	}
	win.draw(groundSprite1);
	win.draw(groundSprite2);
	win.draw(bird.birdSprite);
	win.draw(scoreText);

	if (!runGame) {
		win.draw(restartText);
	}
}

void Game::checkCollisions() {
	auto birdBounds = bird.birdSprite.getGlobalBounds();
	for (auto& pipe : pipes) {
		if (pipe.spriteDown.getGlobalBounds().findIntersection(birdBounds) ||
			pipe.spriteUp.getGlobalBounds().findIntersection(birdBounds) ||
			birdBounds.position.y >= 570.f) {
			startGame = false;
			runGame = false;
		}
	}
}

void Game::restartGame() {
	bird.resetBirdPosition();
	bird.setShouldFly(false);
	runGame = true;
	startGame = false;
	pipeCounter = 0;
	pipes.clear();
	score = 0;
	scoreText.setString("Score: 0");
	startMonitoring = false;
}

void Game::doProcessing(const sf::Time& dt) {
	if (startGame) {
		moveGround(dt);
		if (pipeCounter >= pipeSpawnTime) {
			std::uniform_int_distribution<int> dist(-350, -100);
			pipes.push_back(Pipe(dist(rd)));
			pipeCounter = 0;
		}
		pipeCounter++;
		for (int i = 0; i < (int)pipes.size(); i++) {
			pipes[i].update(dt);
			if (pipes[i].getRightBound() < 0) {
				pipes.erase(pipes.begin() + i);
				i--;
			}
		}
		checkCollisions();
		countScore();
	}
	bird.update(dt);
}

void Game::countScore() {
	if (!pipes.empty()) {
		float pipeRightEdge = pipes[0].getRightBound();
		float birdLeftEdge = bird.birdSprite.getGlobalBounds().position.x;

		if (!startMonitoring) {
			if (birdLeftEdge > pipes[0].spriteDown.getGlobalBounds().position.x && birdLeftEdge < pipeRightEdge) {
				startMonitoring = true;
			}
		}
		else {
			if (birdLeftEdge > pipeRightEdge) {
				score++;
				scoreText.setString("Score: " + std::to_string(score));
				startMonitoring = false;
			}
		}
	}
}


void Game::moveGround(const sf::Time& dt) {
	float speed = 200.f * dt.asSeconds();
	groundSprite1.move({ -speed, 0.0f });
	groundSprite2.move({ -speed, 0.0f });

	if (groundSprite1.getGlobalBounds().position.x + groundSprite1.getGlobalBounds().size.x < 0) {
		groundSprite1.setPosition({ groundSprite2.getGlobalBounds().position.x + groundSprite2.getGlobalBounds().size.x, 600.f });
	}
	if (groundSprite2.getGlobalBounds().position.x + groundSprite2.getGlobalBounds().size.x < 0) {
		groundSprite2.setPosition({ groundSprite1.getGlobalBounds().position.x + groundSprite1.getGlobalBounds().size.x, 600.f });
	}
}
