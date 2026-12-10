
#include "Game.h"
#include "Tile.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init(); 

    host_game.setPosition({ 900,200 });
    host_game.setScale({ 2,2 });
    join_game.setPosition({ 900,400 });
    join_game.setScale({ 2,2 });
    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    switch (gamestate) 
    {
    case MENU: 
    {
        
        window.draw(host_game);
        window.draw(join_game);
        
        break;
    }
    case GAME:
    {
        board->render();
        break;
    }
    }
        
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event);
    switch (gamestate)
    {
    case MENU:
    {
        if (host_game.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            gamestate = GAME;
            std::cout << "Creating server." << std::endl;
            server = std::make_unique<Server>();
            server->init();
            std::thread run_thread([&] {server->run();});
            run_thread.detach();
        }
        else if (join_game.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            gamestate = GAME;
            std::cout << "Attempting to connect to Server." << std::endl;
            client = std::make_unique<Client>();
            client->connect();
            std::thread run_thread([&] {client->run();});
            run_thread.detach();
        }
            break;
    }
    }
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




