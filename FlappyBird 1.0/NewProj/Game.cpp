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
	titleText(font),
	startText(font),
	customText(font),
	exitText(font),
	currentState(GameState::MainMenu),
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

	// Hubungkan semua teks ke font secara manual agar muncul di SFML 3
	titleText.setFont(font);
	startText.setFont(font);
	customText.setFont(font);
	exitText.setFont(font);
	scoreText.setFont(font);
	restartText.setFont(font);

	titleText.setCharacterSize(50);
	titleText.setFillColor(sf::Color::Yellow);
	titleText.setOutlineColor(sf::Color::Black);
	titleText.setOutlineThickness(3.f);
	titleText.setString("Anjay Jalu");
	titleText.setOrigin({ titleText.getLocalBounds().size.x / 2.0f, titleText.getLocalBounds().size.y / 2.0f });
	titleText.setPosition({ (float)WinWidth / 2.0f, 150.f });

	startText.setCharacterSize(35);
	startText.setFillColor(sf::Color::White);
	startText.setString("Start");
	sf::FloatRect startBounds = startText.getLocalBounds();
	startText.setOrigin({ startBounds.position.x + startBounds.size.x / 2.0f, startBounds.position.y + startBounds.size.y / 2.0f });
	startText.setPosition({ (float)WinWidth / 2.0f, 300.f });

	customText.setCharacterSize(35);
	customText.setFillColor(sf::Color::White);
	customText.setString("Customisation");
	sf::FloatRect customBounds = customText.getLocalBounds();
	customText.setOrigin({ customBounds.position.x + customBounds.size.x / 2.0f, customBounds.position.y + customBounds.size.y / 2.0f });
	customText.setPosition({ (float)WinWidth / 2.0f, 390.f });

	exitText.setCharacterSize(35);
	exitText.setFillColor(sf::Color::White);
	exitText.setString("Exit");
	sf::FloatRect exitBounds = exitText.getLocalBounds();
	exitText.setOrigin({ exitBounds.position.x + exitBounds.size.x / 2.0f, exitBounds.position.y + exitBounds.size.y / 2.0f });
	exitText.setPosition({ (float)WinWidth / 2.0f, 480.f });

	sf::Color buttonBgColor(255, 230, 100, 120);
	sf::Color outlineColor(255, 200, 50, 200);

	startButtonBg.setSize({ startText.getGlobalBounds().size.x + 60.f, startText.getGlobalBounds().size.y + 30.f });
	startButtonBg.setFillColor(buttonBgColor);
	startButtonBg.setOutlineColor(outlineColor);
	startButtonBg.setOutlineThickness(2.f);
	startButtonBg.setOrigin({ startButtonBg.getSize().x / 2.f, startButtonBg.getSize().y / 2.f });
	startButtonBg.setPosition(startText.getPosition());

	customButtonBg.setSize({ customText.getGlobalBounds().size.x + 60.f, customText.getGlobalBounds().size.y + 30.f });
	customButtonBg.setFillColor(buttonBgColor);
	customButtonBg.setOutlineColor(outlineColor);
	customButtonBg.setOutlineThickness(2.f);
	customButtonBg.setOrigin({ customButtonBg.getSize().x / 2.f, customButtonBg.getSize().y / 2.f });
	customButtonBg.setPosition(customText.getPosition());

	exitButtonBg.setSize({ exitText.getGlobalBounds().size.x + 60.f, exitText.getGlobalBounds().size.y + 30.f });
	exitButtonBg.setFillColor(buttonBgColor);
	exitButtonBg.setOutlineColor(outlineColor);
	exitButtonBg.setOutlineThickness(2.f);
	exitButtonBg.setOrigin({ exitButtonBg.getSize().x / 2.f, exitButtonBg.getSize().y / 2.f });
	exitButtonBg.setPosition(exitText.getPosition());

	scoreText.setCharacterSize(30);
	scoreText.setFillColor(sf::Color::Black);
	scoreText.setPosition({ 15.f, 15.f });
	scoreText.setString("Score: 0");

	restartText.setCharacterSize(35);
	restartText.setFillColor(sf::Color::White);
	restartText.setString("Click here to Restart");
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
				if (currentState == GameState::Playing && runGame) {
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
				if (mousePressed->button == sf::Mouse::Button::Left) {
					sf::Vector2f mousePos = { (float)mousePressed->position.x, (float)mousePressed->position.y };

					if (currentState == GameState::MainMenu) {
						handleMenuClick(mousePos);
					}
					else if (currentState == GameState::GameOver) {
						if (restartText.getGlobalBounds().contains(mousePos)) {
							restartGame();
						}
					}
				}
			}
		}
		doProcessing(dt);
		draw();
		win.display();
	}
}

void Game::handleMenuClick(sf::Vector2f mousePos) {
	if (startButtonBg.getGlobalBounds().contains(mousePos)) {
		currentState = GameState::Playing;
		startGame = true;
		bird.setShouldFly(true);
	}
	else if (exitButtonBg.getGlobalBounds().contains(mousePos)) {
		win.close();
	}
}

void Game::doProcessing(const sf::Time& dt) {
	if (currentState == GameState::Playing && startGame) {
		moveGround(dt);
		if (pipeCounter >= pipeSpawnTime) {
			std::uniform_int_distribution<int> dist(100, 400);
			pipes.push_back(Pipe(dist(gen)));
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

	if (currentState == GameState::Playing) {
		bird.update(dt);
	}
}

void Game::draw() {
	win.clear(sf::Color::Cyan);
	win.draw(bgSprite);

	if (currentState == GameState::MainMenu) {
		win.draw(groundSprite1);
		win.draw(groundSprite2);
		win.draw(titleText);
		win.draw(startButtonBg);
		win.draw(customButtonBg);
		win.draw(exitButtonBg);
		win.draw(startText);
		win.draw(customText);
		win.draw(exitText);
	}
	else {
		for (Pipe& pipe : pipes) {
			win.draw(pipe.spriteDown);
			win.draw(pipe.spriteUp);
		}
		win.draw(groundSprite1);
		win.draw(groundSprite2);
		win.draw(bird.birdSprite);
		win.draw(scoreText);

		if (currentState == GameState::GameOver) {
			win.draw(restartText);
		}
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
			currentState = GameState::GameOver;
		}
	}
}

void Game::restartGame() {
	bird.resetBirdPosition();
	bird.setShouldFly(false);
	runGame = true;
	startGame = false;
	currentState = GameState::Playing;
	pipeCounter = 0;
	pipes.clear();
	score = 0;
	scoreText.setString("Score: 0");
	startMonitoring = false;
}

void Game::countScore() {
	for (auto& currentPipe : pipes) {
		float pipeX = currentPipe.spriteDown.getGlobalBounds().position.x;
		float birdX = bird.birdSprite.getGlobalBounds().position.x;

		if (birdX > pipeX && !currentPipe.hasScored) {
			score++;
			scoreText.setString("Score: " + std::to_string(score));
			currentPipe.hasScored = true;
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
