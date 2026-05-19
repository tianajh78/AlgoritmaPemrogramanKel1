#pragma once
#include <SFML/Graphics.hpp>

class Pipe
{
public:
	Pipe(int yPosition);
	sf::Sprite spriteUp, spriteDown;
	static void loadTextures();
	void update(const sf::Time& dt);
	float getRightBound();

private:
	static sf::Texture textureDown, textureUp;
	static int pipeDistance, moveSpeed;
};
