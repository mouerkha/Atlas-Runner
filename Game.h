#pragma once

#include "UI.h"
#include "Level.h"

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

class Game
{
public:
    
    enum class GameState
    {
        MAIN_MENU,     
        LEVEL_SELECT,  
        PLAYING,       
        PAUSED,        
        GAME_OVER,     
        WIN            
    };

    Game();

    ~Game();

    void run();

private:
    
    sf::RenderWindow m_window;     

    sf::Texture      m_menuBgTexture;       
    sf::Texture      m_logoTexture;         
    sf::Texture      m_gameoverBgTexture;   
    sf::Texture      m_winBgTexture;        

    sf::SoundBuffer  m_collisionBuffer;     
    sf::Sound        m_collisionSound;      

    UI*              m_ui;              

    Level*           m_currentLevel;    

    sf::Music        m_music;           

    GameState        m_state;           

    sf::Clock        m_clock;           

    void processEvents();

    void update(float deltaTime);

    void render();

    void switchLevel(int levelNumber);

    void playMusic(const std::string& musicFile);

    void loadGlobalAssets();
};
