#include "Bullet.h"
#include <cmath>

// The constructor
Bullet::Bullet()
{
	m_BulletShape.setSize(sf::Vector2f(2, 2));
}

void Bullet::stop()
{
	m_InFlight = false;
}

bool Bullet::isInFlight()
{
	return m_InFlight;
}

FloatRect Bullet::getPosition()
{
	return m_BulletShape.getGlobalBounds();
}

RectangleShape Bullet::getShape()
{
	return m_BulletShape;
}

void Bullet::shoot(float startX, float startY, float targetX, float targetY) {
	// Keep track of the bullet
	m_InFlight = true;
	m_Position.x = startX;
	m_Position.y = startY;

	// Calculate the direction vector
	float deltaX = targetX - startX;
	float deltaY = targetY - startY;

	// Calculate the distance
	float distance = sqrt(deltaX * deltaX + deltaY * deltaY);

	// Normalize the direction and multiply by speed
	if (distance != 0) {
		m_BulletDistanceX = (deltaX / distance) * m_BulletSpeed;
		m_BulletDistanceY = (deltaY / distance) * m_BulletSpeed;
	}
	else {
		m_BulletDistanceX = 0;
		m_BulletDistanceY = 0;
	}

	// Set range boundaries
	float range = 1000;
	m_MinX = startX - range;
	m_MaxX = startX + range;
	m_MinY = startY - range;
	m_MaxY = startY + range;
}

void Bullet::update(float elapsedTime)
{
	// Update the bullet position variables
	m_Position.x += m_BulletDistanceX * elapsedTime;
	m_Position.y += m_BulletDistanceY * elapsedTime;

	// Move the bullet
	m_BulletShape.setPosition(m_Position);

	// Has the bullet gone out of range?
	if (m_Position.x < m_MinX || m_Position.x > m_MaxX ||
		m_Position.y < m_MinY || m_Position.y > m_MaxY)
	{
		m_InFlight = false;
	}
}