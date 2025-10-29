#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Zombie.h"
#include "TextureHolder.h"
#include "Bullet.h"
#include "Pickup.h"
#include "HUD.h"
#include "SoundManager.h"
#include <fstream> 
#include <sstream> 
#include <iostream> 
#include <vector> 

using namespace sf;
using namespace std;
class Game
{
	public:
		Game();
		void run();
		Zombie* createHorde(int numZombies, IntRect arena);

		// Prepare for a horde of zombies
		int numZombies;
		int numZombiesAlive;
		Zombie* zombies = NULL;

private:
	
		bool AmmoUpgrade;

		// --- Estadístiques de joc per guardar/carregar ---
		int zombiesKilled;
		int pickupsCollected;

		// --- Funcions per guardar i carregar estadístiques ---
		void saveGameStats();
		void loadGameStats();
		
		//Mini map view
		View miniMapView;

		// 100 bullets should do
		Bullet bullets[100];
		int currentBullet;
		int bulletsSpare;
		int bulletsInClip;
		int clipSize;
		float fireRate;
		int wave;

		//Constructor SoundManager
		SoundManager soundManager;

		//Variables for the score
		int score;
		int hiScore;

		// When was the fire button last pressed?
		Time lastPressed;

		// The game will always be in one of four states
		enum class StateGame { PAUSED, LEVELING_UP, GAME_OVER, PLAYING };
		// Start with the GAME_OVER state
		StateGame Gstate;
		Vector2f resolution;
		RenderWindow window;
		View mainView;

		// Here is our clock for timing everything
		Clock clock;
		// How long has the PLAYING state been active
		Time gameTimeTotal;

		// Where is the mouse in relation to world coordinates
		Vector2f mouseWorldPosition;
		// Where is the mouse in relation to screen coordinates
		Vector2i mouseScreenPosition;

		// Create an instance of the Player class
		Player player;
		TextureHolder holder;
		Texture playerTexture;

		// The boundaries of the arena
		IntRect arena;
		void update();
		void render();
		void processEvents();	

		// Create the background
		VertexArray background;
		// Load the texture for our background vertex array
		Texture textureBackground;
		// Creating a randomly generated scrolling background
		int createBackground(VertexArray& rVA, IntRect& arena, const string&  mapFile);

		// Create the crosshair
		Sprite spriteCrosshair;
		Pickup ammoPickup{ 2 };   // 2 = ammo
		Pickup healthPickup{ 1 }; // 1 = health

		//Create HUD
		View hudView;
		HUD hud;
};

