#include "Pipe.h"
#include "Globals.h"

Pipe::Pipe(int yPosition) :
	spriteDown(textureDown),
	spriteUp(textureUp),
	hasScored(false)
{
	spriteDown.setTexture(textureDown, true);
	spriteUp.setTexture(textureUp, true);
	spriteDown.setColor(sf::Color::White);
	spriteUp.setColor(sf::Color::White);

	spriteDown.setScale({ ScaleFactor, 2.5f });
	spriteUp.setScale({ ScaleFactor, 2.5f });

	float spawnX = (float)WinWidth;

	spriteUp.setPosition({ spawnX, (float)yPosition - spriteUp.getGlobalBounds().size.y });
	spriteDown.setPosition({ spawnX, (float)yPosition + (float)pipeDistance });
}

void Pipe::loadTextures()
{
	(void)textureDown.loadFromFile("E:/VS Comunity/FlappyBird/NewProj/assets/pipe.png");
	(void)textureUp.loadFromFile("E:/VS Comunity/FlappyBird/NewProj/assets/pipedown.png");
}

void Pipe::update(const sf::Time& dt)
{
	float speed = -(float)moveSpeed * dt.asSeconds();
	spriteUp.move({ speed, 0.f });
	spriteDown.move({ speed, 0.f });
}

float Pipe::getRightBound()
{
	auto bounds = spriteDown.getGlobalBounds();
	return bounds.position.x + bounds.size.x;
}

sf::Texture Pipe::textureDown, Pipe::textureUp;
int Pipe::pipeDistance = 150, Pipe::moveSpeed = 300;
