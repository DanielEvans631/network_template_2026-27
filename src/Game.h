
#pragma once

#include <SFML/Graphics.hpp>
#include "Board.h"
#include "Server.h"
#include "Client.h"
enum GameState 
{
MENU,GAME

};
class Game
{
 public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();
	void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
	void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
	void keyPressed(const sf::Event::KeyPressed* event);
	void keyReleased(const sf::Event::KeyReleased* event);
	void mouseMoved(const sf::Event::MouseMoved* event);

 private:
	sf::RenderWindow& window;

	std::shared_ptr<Board> board;
	sf::Font font{ "../Data/Fonts/OpenSans-Bold.ttf" };
	sf::Text host_game{ font, "Host Game" };
	sf::Text join_game{ font, "Join Game" };

	GameState gamestate = MENU;
	std::unique_ptr<Server> server;
    std::unique_ptr<Client> client;
};

