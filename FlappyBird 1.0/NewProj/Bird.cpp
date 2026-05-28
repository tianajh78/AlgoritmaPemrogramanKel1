#include "Bird.h"
#include "Globals.h"

Bird::Bird() :
	gravity(20),
	flapSpeed(450),
	anim_counter(0),
	textureSwitch(0),
	shouldFly(false),
	birdSprite(textures[0])
{
	(void)textures[0].loadFromFile("E:/VS Comunity/FlappyBird/NewProj/assets/birddown.png");
	(void)textures[1].loadFromFile("E:/VS Comunity/FlappyBird/NewProj/assets/birdup.png");

	birdSprite.setTexture(textures[0], true);
	birdSprite.setColor(sf::Color::White);
	birdSprite.setScale({ ScaleFactor, ScaleFactor });

	resetBirdPosition();
}

void Bird::setShouldFly(bool fly)
{
	this->shouldFly = fly;
}

void Bird::flapBird(const sf::Time& dt)
{
	velocity_y = -450.f;
}

void Bird::resetBirdPosition()
{
	birdSprite.setPosition({ 100.f, 300.f });
	velocity_y = 0;
}

void Bird::update(const sf::Time& dt)
{
	if (shouldFly) {
		velocity_y += 18.f;
		if (velocity_y > 600.f) velocity_y = 600.f;

		birdSprite.move({ 0.f, velocity_y * dt.asSeconds() });

		anim_counter++;
		if (anim_counter >= 10) {
			textureSwitch = (textureSwitch + 1) % 2;
			birdSprite.setTexture(textures[textureSwitch], true);
			anim_counter = 0;
		}

		auto bounds = birdSprite.getGlobalBounds();
		if (bounds.position.y < 0) birdSprite.setPosition({ 100.f, 0.f });

		if (bounds.position.y > 570.f) {
			birdSprite.setPosition({ 100.f, 570.f });
			shouldFly = false;
		}
	}
}

float Bird::getRightBound()
{
	auto bounds = birdSprite.getGlobalBounds();
	return bounds.position.x + bounds.size.x;
}
