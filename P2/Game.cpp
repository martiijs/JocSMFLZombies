#include "Game.h"
#include <fstream>   // Assegura't que també estigui inclòs aquí
#include <iostream>
using namespace std;

Game::Game() :window(VideoMode({ 1920,1080 }), "Zombie Arena", State::Fullscreen)
, mainView(sf::FloatRect({ 0, 0 }, { 1920,1080 }))
, hudView(sf::FloatRect({ 0, 0 }, { 1920,1080 }))
, spriteCrosshair(TextureHolder::GetTexture("graphics/crosshair.png"))
,  healthPickup(1)
,  ammoPickup(2)
{
	//playerTexture.loadFromFile("./graphics/player.png");

	textureBackground = TextureHolder::GetTexture("graphics/background_sheet.png");

	spriteCrosshair.setOrigin({ 25, 25 });

	Gstate = StateGame::LEVELING_UP;
	resolution = { 1920,1080 };

	currentBullet = 0;
	bulletsSpare = 24;
	bulletsInClip = 6;
	clipSize = 6;
	fireRate = 1;

	miniMapView.setViewport(FloatRect({ 0.75f,0.12f }, { 0.23f, 0.23f }));
	miniMapView.setSize({ 1920, 1080 });
	miniMapView.setCenter({ 960, 540 });

	loadGameStats();
	AmmoUpgrade = false;
}



void Game::run()
{

	//player = new Player(playerTexture);

	// The main game loop
	while (window.isOpen())
	{
		processEvents();
		update();
		render();
	}
}
void Game::processEvents()
{
	/*	************	Handle input	************	*/
	// Handle events
	while (const std::optional event = window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			window.close();
		}
		else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) window.close();

			// Pause a game while playing
			if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && Gstate == StateGame::PLAYING)
			{
				Gstate = StateGame::PAUSED;
			}
			// Restart while paused
			else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && Gstate == StateGame::PAUSED)
			{
				Gstate = StateGame::PLAYING;
				// Reset the clock so there isn't a frame jump
				clock.restart();
			}
			// Start a new game while in GAME_OVER state
			else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && Gstate == StateGame::GAME_OVER)
			{
				Gstate = StateGame::LEVELING_UP;

			}

			if (Gstate == StateGame::PLAYING)
			{
				// Configure the pick-ups
				healthPickup.setArena(arena);
				ammoPickup.setArena(arena);

				if (keyPressed->scancode == sf::Keyboard::Scancode::R)
				{
					if (bulletsSpare >= clipSize)
					{
						// Plenty of bullets. Reload.
						bulletsInClip = clipSize;
						bulletsSpare -= clipSize;
						soundManager.playReload();
					}
					else if (bulletsSpare > 0)
					{
						// Only few bullets left
						bulletsInClip = bulletsSpare;
						bulletsSpare = 0;
						soundManager.playReload();
					}
					else
					{
						// More here soon?!
					}
				}
				// Handle the pressing and releasing of the WASD keys
				if (keyPressed->scancode == sf::Keyboard::Scancode::W)
				{
					player.moveUp();
					soundManager.playWalk();
				}
				else { player.stopUp(); }

				if (keyPressed->scancode == sf::Keyboard::Scancode::A)
				{
					player.moveLeft();
					soundManager.playWalk();
				}
				else { player.stopLeft(); }

				if (keyPressed->scancode == sf::Keyboard::Scancode::S)
				{
					player.moveDown();
					soundManager.playWalk();
				}
				else { player.stopDown(); }

				if (keyPressed->scancode == sf::Keyboard::Scancode::D)
				{
					player.moveRight();
					soundManager.playWalk();
				}
				else { player.stopRight(); }
			}

			if (Gstate == StateGame::LEVELING_UP)
			{

				if (keyPressed->scancode == sf::Keyboard::Scancode::Num1)
				{
					bulletsSpare += (3 * clipSize);
					Gstate = StateGame::PLAYING;

				}
				if (keyPressed->scancode == sf::Keyboard::Scancode::Num2)
				{
					bulletsInClip += clipSize;
					Gstate = StateGame::PLAYING;
				}
				if (keyPressed->scancode == sf::Keyboard::Scancode::Num3)
				{
					player.increaseHealth(100);
					Gstate = StateGame::PLAYING;

				}
				if (keyPressed->scancode == sf::Keyboard::Scancode::Num4)
				{
					player.increaseSpeed(200);
					Gstate = StateGame::PLAYING;

				}

				if (keyPressed->scancode == sf::Keyboard::Scancode::Num5)
				{
					AmmoUpgrade = true;
				}

			Gstate = StateGame::PLAYING;

				if (Gstate == StateGame::PLAYING)
				{

					// Prepare thelevel
					// We will modify the next two lines later
					arena.size.x = 500;//arena.width = 500;
					arena.size.y = 500;//arena.height = 500;
					arena.position.x = 0;//arena.left = 0;
					arena.position.y = 0;//arena.top = 0;

					// We will modify this line of code later
					int tileSize = createBackground(background, arena, "mapParameters/mapSize.txt");

					// Spawn the player in the middle of the arena
					player.spawn(arena, resolution, tileSize);

					// Create a horde of zombies
					numZombies = 10;
					// Delete the previously allocated memory (if it exists)a
					delete[] zombies;
					zombies = createHorde(numZombies, arena);
					numZombiesAlive = numZombies;

					// Reset the clock so there isn't a frame jump
					clock.restart();
					Gstate = StateGame::PLAYING;
				}
			}
		}

		// Fire a bullet
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			if (gameTimeTotal.asMilliseconds() - lastPressed.asMilliseconds() > 100 / fireRate && bulletsInClip > 0)
				//if (bulletsInClip > 0)
			{
				// Pass the centre of the player
				// and the centre of the cross-hair
				// to the shoot function
				bullets[currentBullet].shoot(player.getCenter().x, player.getCenter().y, mouseWorldPosition.x, mouseWorldPosition.y);
				currentBullet++;
				soundManager.playShoot();
				if (currentBullet > 99)
				{
					currentBullet = 0;
				}
				lastPressed = gameTimeTotal;
				bulletsInClip--;
			}
		}// End fire a bullet
	}// End event polling
}





int Game::createBackground(VertexArray& rVA, IntRect& arena, const string& mapFile)
{
	const int TILE_SIZE = 50;
	const int VERTS_IN_QUAD = 6;

	ifstream file(mapFile);
	vector<vector<int>> mapData;
	string line;

	// Llegim el fitxer i guardem les files i columnes
	while (getline(file, line))
	{
		istringstream iss(line);
		vector<int> row;
		int tileNum;
		while (iss >> tileNum)
		{
			row.push_back(tileNum);
		}
		mapData.push_back(row);
	}

	// Arena segons mida del mapa
	arena.size.x = mapData[0].size() * TILE_SIZE;
	arena.size.y = mapData.size() * TILE_SIZE;

	int worldWidth = mapData[0].size();
	int worldHeight = mapData.size();

	rVA.setPrimitiveType(PrimitiveType::Triangles);
	rVA.resize(worldWidth * worldHeight * VERTS_IN_QUAD);

	int currentVertex = 0;
	for (int h = 0; h < worldHeight; h++)
	{
		for (int w = 0; w < worldWidth; w++)
		{
			int tile = mapData[h][w];
			int verticalOffset = tile * TILE_SIZE;

			// Triangle 1
			rVA[currentVertex + 0].position = Vector2f(w * TILE_SIZE, h * TILE_SIZE);
			rVA[currentVertex + 1].position = Vector2f((w + 1) * TILE_SIZE, h * TILE_SIZE);
			rVA[currentVertex + 2].position = Vector2f((w + 1) * TILE_SIZE, (h + 1) * TILE_SIZE);

			// Triangle 2
			rVA[currentVertex + 3].position = Vector2f(w * TILE_SIZE, h * TILE_SIZE);
			rVA[currentVertex + 4].position = Vector2f((w + 1) * TILE_SIZE, (h + 1) * TILE_SIZE);
			rVA[currentVertex + 5].position = Vector2f(w * TILE_SIZE, (h + 1) * TILE_SIZE);

			// TexCoords
			rVA[currentVertex + 0].texCoords = Vector2f(0, verticalOffset);
			rVA[currentVertex + 1].texCoords = Vector2f(TILE_SIZE, verticalOffset);
			rVA[currentVertex + 2].texCoords = Vector2f(TILE_SIZE, TILE_SIZE + verticalOffset);

			rVA[currentVertex + 3].texCoords = Vector2f(0, verticalOffset);
			rVA[currentVertex + 4].texCoords = Vector2f(TILE_SIZE, TILE_SIZE + verticalOffset);
			rVA[currentVertex + 5].texCoords = Vector2f(0, TILE_SIZE + verticalOffset);

			currentVertex += VERTS_IN_QUAD;
		}
	}

	return TILE_SIZE;
}


void Game::update()
{
	/*
	**************
	Update the scene
	**************
	*/
	
	if (Gstate == StateGame::PLAYING)
	{

		if (AmmoUpgrade)
		{
			clipSize = 20; // exemple: augmenta la mida del carregador
			fireRate *= 0.8f; // dispar més ràpid
			AmmoUpgrade = false; // s’aplica una sola vegada
		}

		// Update the delta time
		Time dt = clock.restart();
		// Update the total game time
		gameTimeTotal += dt;
		// Make a decimal fraction of 1 from the delta time
		float dtAsSeconds = dt.asSeconds();
		// Where is the mouse pointer
		mouseScreenPosition = Mouse::getPosition();
		// Convert mouse position to world coordinates of mainView
		mouseWorldPosition = window.mapPixelToCoords(
			Mouse::getPosition(), mainView);
		// Update the player
		player.update(dtAsSeconds, Mouse::getPosition());
		// Make a note of the players new position
		Vector2f playerPosition(player.getCenter());
		miniMapView.setCenter(player.getCenter());
		// Make the view centre around the player				
		mainView.setCenter(player.getCenter());
		//// Set the crosshair to the mouse world location
		spriteCrosshair.setPosition(mouseWorldPosition);

		// Update the pickups
		healthPickup.update(dtAsSeconds);
		ammoPickup.update(dtAsSeconds);

		// Loop through each Zombie and update them
		for (int i = 0; i < numZombies; i++)
		{
			if (zombies[i].isAlive())
			{
				zombies[i].update(dt.asSeconds(), playerPosition);
			}
		}

		// Loop through each Zombie and update them
		for (int i = 0; i < 100; i++)
		{
			if (bullets[i].isInFlight())
			{
				bullets[i].update(dt.asSeconds());
			}
		}
		// Collision detection
		// Have any zombies been shot?
		for (int i = 0; i < 100; i++)
		{
			for (int j = 0; j < numZombies; j++)
			{
				if (bullets[i].isInFlight() && zombies[j].isAlive())
				{
					sf::FloatRect bulletsBox = bullets[i].getShape().getGlobalBounds();
					sf::FloatRect zombiesBox = zombies[j].getSprite().getGlobalBounds();
					if (const std::optional intersection = bulletsBox.findIntersection(zombiesBox))
					{
						// Stop the bullet
						bullets[i].stop();
						// Register the hit and see if it was a kill
						if (zombies[j].hit())
						{
							// Not just a hit but a kill too
							score += zombies[j].getScoreValue();
							zombiesKilled++;
							if (score >= hiScore)
							{
								hiScore = score;
							}
							numZombiesAlive--;
							// When all the zombies are dead (again)
							if (numZombiesAlive == 0) {
								Gstate = StateGame::LEVELING_UP;
							}
						}
					}
				}
			}
		}// End zombie being shot

		// Have any zombies touched the player
		sf::FloatRect boundingBox = player.getSprite().getGlobalBounds();
		for (int i = 0; i < numZombies; i++)
		{
			sf::FloatRect zombiesBox = zombies[i].getSprite().getGlobalBounds();
			if (const std::optional intersection = boundingBox.findIntersection(zombiesBox))
			{
				if (zombies[i].isAlive())
				{
					if (player.hit(gameTimeTotal))
					{
						// More here later
					}
					if (player.getHealth() <= 0)
					{
						Gstate = StateGame::GAME_OVER;
					}
				}
			}
		}// End player touched
		
		// Has the player touched a health pickup
		sf::FloatRect otherBox = healthPickup.getSprite().getGlobalBounds();
		if (const std::optional intersection = boundingBox.findIntersection(otherBox))
		{
			if (healthPickup.isSpawned())
			{
				player.increaseHealthLevel(healthPickup.gotIt());
				pickupsCollected++;
			}
		}

		// Has the player touched an ammo pickup
		sf::FloatRect otherBox1 = ammoPickup.getSprite().getGlobalBounds();
		if (const std::optional intersection = boundingBox.findIntersection(otherBox1))
		{
			if (ammoPickup.isSpawned())
			{
				bulletsSpare += ammoPickup.gotIt();
				pickupsCollected++;
			}
		}

		hud.setHealthBarSize(player.getHealth());
		hud.Update(bulletsInClip, bulletsSpare, score, hiScore, wave, numZombiesAlive);

	}// End updating the scene
}

Zombie* createHorde(int numZombies, IntRect arena);
Zombie* Game::createHorde(int numZombies, IntRect arena)
{
	Zombie* zombies = new Zombie[numZombies];
	int maxY = arena.size.y - 20;
	int minY = arena.position.y + 20;
	int maxX = arena.size.x - 20;
	int minX = arena.position.x + 20;

	for (int i = 0; i < numZombies; i++)
	{
		// Which side should the zombie spawn
		srand((int)time(0) * i);
		int side = (rand() % 4);
		float x, y;
		switch (side)
		{
		case 0:
			// left
			x = minX;
			y = (rand() % maxY) + minY;
			break;
		case 1:
			// right
			x = maxX;
			y = (rand() % maxY) + minY;
			break;

		case 2:
			// Up
			y = maxY;
			x = (rand() % maxX) + minX;
			break;

		case 3:
			// Down
			y = minY;
			x = (rand() % maxX) + minX;
			break;
		}

		// Bloater, crawler or runner
		srand((int)time(0) * i * 2);
		int type = (rand() % 3);
		// Spawn the new zombie into the array
		zombies[i].spawn(x, y, type, i);
	}
	return zombies;
}

void Game::render()
{
	if (Gstate == StateGame::PLAYING)
	{
		window.clear();

		// --- MAIN VIEW ---
		window.setView(mainView);

		// 1. Dibuixa el fons
		window.draw(background, &textureBackground);

		// 2. Dibuixa el jugador
		window.draw(player.getSprite());

		// 3. Dibuixa els zombies
		for (int i = 0; i < numZombies; i++)
		{
			window.draw(zombies[i].getSprite());
		}

		// 4. Dibuixa les bales
		for (int i = 0; i < 100; i++)
		{
			window.draw(bullets[i].getShape());
		}

		// 5. Dibuixa els pickups (si estan actius)
		if (ammoPickup.isSpawned())
		{
			window.draw(ammoPickup.getSprite());
		}

		if (healthPickup.isSpawned())
		{
			window.draw(healthPickup.getSprite());
		}

		// 6. Dibuixa el crosshair (normalment al davant de tot)
		window.draw(spriteCrosshair);

		// --- MINIMAP VIEW ---
		window.setView(miniMapView);

		// Dibuixa el mateix fons i elements però a escala del minimapa
		window.draw(background, &textureBackground);
		window.draw(player.getSprite());

		for (int i = 0; i < numZombies; i++)
		{
			window.draw(zombies[i].getSprite());
		}

		// --- HUD VIEW ---
		window.setView(hudView);
		window.draw(hud.getSpriteAmmoIcon());
		window.draw(hud.getAmmoText());
		window.draw(hud.getScoreText());
		window.draw(hud.getHiScoreText());
		window.draw(hud.getHealthBar());
		window.draw(hud.getWaveNumberText());
		window.draw(hud.getZombiesRemainingText());
	}

	else if (Gstate == StateGame::LEVELING_UP)
	{
		window.draw(hud.getSpriteGameOver());
		window.draw(hud.getLevelUpText());
	}

	else if (Gstate == StateGame::PAUSED)
	{
		window.draw(hud.getPausedText());
	}

	else if (Gstate == StateGame::GAME_OVER)
	{
		CircleShape shape(100.f);
		shape.setFillColor(Color::Green);
		window.draw(shape);
		window.draw(hud.getSpriteGameOver());
		window.draw(hud.getScoreText());
		window.draw(hud.getHiScoreText());
		saveGameStats();
		window.draw(hud.getLevelUpText());
		Gstate = StateGame::LEVELING_UP;
	}

	window.display();
}

void Game::saveGameStats()
{
	ofstream outputFile("game_stats.txt");

	if (outputFile.is_open())
	{
		outputFile << "score: " << score << endl;             // Puntuació actual
		outputFile << "High Score: " << hiScore << endl;           // Millor puntuació
		outputFile << "Zombies Killed: " << zombiesKilled << endl;     // Zombis eliminats
		outputFile << "Pickups Collected: " << pickupsCollected << endl;  // Pickups recollits

		outputFile.close();
		cout << "Estadístiques guardades correctament!" << endl;
	}
	else
	{
		cerr << "Error: no s'ha pogut obrir el fitxer game_stats.txt per guardar." << endl;
	}
}

// --- Funció per carregar les estadístiques ---
void Game::loadGameStats()
{
	ifstream inputFile("game_stats.txt");

	if (inputFile.is_open())
	{
		inputFile >> score;
		inputFile >> hiScore;
		inputFile >> zombiesKilled;
		inputFile >> pickupsCollected;

		inputFile.close();
		cout << "Estadístiques carregades correctament!" << endl;
	}
	else
	{
		// Si no existeix, inicialitzem les dades
		score = 0;
		hiScore = 0;
		zombiesKilled = 0;
		pickupsCollected = 0;

		cout << "Cap fitxer d'estadístiques trobat. S'inicialitzen valors per defecte." << endl;
	}
}