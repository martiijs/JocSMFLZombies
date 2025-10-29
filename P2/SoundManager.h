//SoundManager.h
#pragma once
#include <SFML/Audio.hpp>
#include <iostream>
using namespace sf;

class SoundManager
{
private:
	SoundBuffer shootBuffer;
	SoundBuffer walkBuffer;
	SoundBuffer reloadBuffer;
	Sound shootSound;
	Sound walkSound;
	Sound reloadSound;
public:
	SoundManager();
	void playShoot();
	void playWalk();
	void playReload();
};
