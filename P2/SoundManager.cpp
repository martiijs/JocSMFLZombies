//SoundManager.cpp
#include "SoundManager.h"

SoundManager::SoundManager():
	shootBuffer("sound/shoot.wav"),
	walkBuffer("sound/walk.wav"),
	reloadBuffer("sound/reload.wav"),
	shootSound(shootBuffer),
	walkSound(walkBuffer),
	reloadSound(reloadBuffer)
{

}

void SoundManager::playShoot()
{
	shootSound.play();
}

void SoundManager::playWalk()
{
	walkSound.play();
}

void SoundManager::playReload()
{
	reloadSound.play();
}


