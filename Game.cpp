



#include "Game.h"
#include <iostream>  






Game::Game()
    : m_window(sf::VideoMode(800, 600), "Atlas Runner", sf::Style::Default),
      m_ui(nullptr),
      m_currentLevel(nullptr),
      m_state(GameState::MAIN_MENU)
{
    
    m_window.setFramerateLimit(60);
    
    m_window.setView(sf::View(sf::FloatRect(0.f, 0.f, 1500.f, 900.f)));

    
    loadGlobalAssets();

    
    if (!m_collisionBuffer.loadFromFile("assets/music/collision.ogg"))
    {
        std::cerr << "[Erreur] Son de collision introuvable : assets/music/collision.ogg" << std::endl;
    }
    m_collisionSound.setBuffer(m_collisionBuffer);

    
    
    std::string uiFontPath = "assets/images/showup/font.otf";
    sf::Font probeFont;
    if (!probeFont.loadFromFile(uiFontPath))
    {
        uiFontPath = "assets/fonts/font.otf";
    }
    m_ui = new UI(uiFontPath,
                  m_menuBgTexture,
                  m_gameoverBgTexture,
                  m_winBgTexture,
                  m_logoTexture);

    
    playMusic("assets/music/menu_music.wav");
}





Game::~Game()
{
    delete m_currentLevel;
    delete m_ui;
}





void Game::loadGlobalAssets()
{
    const std::string showupBase = "assets/images/showup/";

    
    if (!m_menuBgTexture.loadFromFile(showupBase + "1.png") &&
        !m_menuBgTexture.loadFromFile("assets/images/menu_bg.png"))
    {
        std::cerr << "[Erreur] Impossible de charger le fond menu (pro1/local)." << std::endl;
    }

    
    if (!m_logoTexture.loadFromFile("assets/images/logo.png") &&
        !m_logoTexture.loadFromFile(showupBase + "logo.png"))
    {
        std::cerr << "[Erreur] Impossible de charger le logo (pro1/local)." << std::endl;
    }

    
    if (!m_gameoverBgTexture.loadFromFile(showupBase + "bg.jpg") &&
        !m_gameoverBgTexture.loadFromFile("assets/images/gameover_bg.jpg"))
    {
        std::cerr << "[Erreur] Impossible de charger le fond game over (pro1/local)." << std::endl;
    }

    
    if (!m_winBgTexture.loadFromFile(showupBase + "bg.jpg") &&
        !m_winBgTexture.loadFromFile("win_bg.png"))
    {
        std::cerr << "[Erreur] Impossible de charger le fond victoire (pro1/local)." << std::endl;
    }
}







void Game::run()
{
    
    m_clock.restart();

    
    while (m_window.isOpen())
    {
        
        float deltaTime = m_clock.restart().asSeconds();

        
        processEvents();

        
        update(deltaTime);

        
        render();
    }
}






void Game::processEvents()
{
    sf::Event event;

    while (m_window.pollEvent(event))
    {
        
        if (event.type == sf::Event::Closed)
        {
            m_window.close();
        }

        
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left)
        {
            
            sf::Vector2i mousePixelPos = sf::Mouse::getPosition(m_window);
            sf::Vector2f mouseWorldPos = m_window.mapPixelToCoords(mousePixelPos);
            sf::Vector2i mousePos(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));

            if (m_state == GameState::MAIN_MENU)
            {
                
                if (m_ui->isStartClicked(mousePos))
                {
                    m_state = GameState::LEVEL_SELECT;
                }
                
                else if (m_ui->isQuitClicked(mousePos))
                {
                    m_window.close();
                }
            }
            else if (m_state == GameState::LEVEL_SELECT)
            {
                
                int lvl = m_ui->getLevelClicked(mousePos);
                if (lvl > 0)
                {
                    
                    switchLevel(lvl);
                }
                
                else if (m_ui->isBackClicked(mousePos))
                {
                    m_state = GameState::MAIN_MENU;
                }
            }
            else if (m_state == GameState::GAME_OVER)
            {
                int score = m_currentLevel ? m_currentLevel->getScore() : 0;

                
                if (m_ui->isRestartClicked(mousePos))
                {
                    int lvlNum = m_currentLevel ? m_currentLevel->getLevelNumber() : 1;
                    switchLevel(lvlNum);
                }
                
                else if (m_ui->isMenuFromGameOverClicked(mousePos))
                {
                    delete m_currentLevel;
                    m_currentLevel = nullptr;
                    m_state = GameState::MAIN_MENU;
                    playMusic("assets/music/menu_music.wav");
                }
            }
            else if (m_state == GameState::WIN)
            {
                int lvlNum = m_currentLevel ? m_currentLevel->getLevelNumber() : 1;

                
                if (m_ui->isNextLevelClicked(mousePos))
                {
                    int nextLvl = (lvlNum < 3) ? (lvlNum + 1) : 3;
                    switchLevel(nextLvl);
                }
                
                else if (m_ui->isMenuFromWinClicked(mousePos))
                {
                    delete m_currentLevel;
                    m_currentLevel = nullptr;
                    m_state = GameState::MAIN_MENU;
                    playMusic("assets/music/menu_music.wav");
                }
            }
        }

        
        if (m_state == GameState::PLAYING || m_state == GameState::PAUSED)
        {
            if (m_currentLevel)
            {
                m_currentLevel->handleInput(event);
            }
        }

        
        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Escape &&
            m_state == GameState::LEVEL_SELECT)
        {
            m_state = GameState::MAIN_MENU;
        }
    }
}






void Game::update(float deltaTime)
{
    switch (m_state)
    {
    case GameState::MAIN_MENU:
        
        m_ui->updateMenuBackground(deltaTime);
        break;

    case GameState::LEVEL_SELECT:
        
        m_ui->updateMenuBackground(deltaTime);
        break;

    case GameState::PLAYING:
        if (m_currentLevel)
        {
            
            if (m_currentLevel->isPaused())
            {
                m_state = GameState::PAUSED;
                break;
            }

            
            m_currentLevel->update(deltaTime);

            
            if (m_currentLevel->isGameOver())
            {
                m_state = GameState::GAME_OVER;
                
                m_collisionSound.play();
                
                playMusic("assets/music/gameover.wav");
            }

            
            if (m_currentLevel->isWon())
            {
                m_state = GameState::WIN;
                m_music.stop();
            }
        }
        break;

    case GameState::PAUSED:
        if (m_currentLevel && !m_currentLevel->isPaused())
        {
            
            m_state = GameState::PLAYING;
        }
        break;

    case GameState::GAME_OVER:
    case GameState::WIN:
        
        break;
    }
}





void Game::render()
{
    
    m_window.clear(sf::Color(30, 30, 30));

    
    sf::Vector2i mousePixelPos = sf::Mouse::getPosition(m_window);
    sf::Vector2f mouseWorldPos = m_window.mapPixelToCoords(mousePixelPos);
    sf::Vector2i mousePos(static_cast<int>(mouseWorldPos.x), static_cast<int>(mouseWorldPos.y));

    switch (m_state)
    {
    case GameState::MAIN_MENU:
        
        m_ui->drawMainMenu(m_window, mousePos);
        break;

    case GameState::LEVEL_SELECT:
        
        m_ui->drawLevelSelect(m_window, mousePos);
        break;

    case GameState::PLAYING:
        if (m_currentLevel)
        {
            
            m_currentLevel->draw(m_window);

            
            bool showHigh = (m_currentLevel->getLevelNumber() == 3);
            m_ui->drawHUD(m_window,
                          m_currentLevel->getScore(),
                          m_currentLevel->getHighScore(),
                          showHigh);
        }
        break;

    case GameState::PAUSED:
        if (m_currentLevel)
        {
            
            m_currentLevel->draw(m_window);
            
            m_ui->drawPause(m_window);
        }
        break;

    case GameState::GAME_OVER:
        
        {
            int score = m_currentLevel ? m_currentLevel->getScore() : 0;
            m_ui->drawGameOver(m_window, score, mousePos);
        }
        break;

    case GameState::WIN:
        
        {
            int score = m_currentLevel ? m_currentLevel->getScore() : 0;
            m_ui->drawVictory(m_window, score, mousePos);
        }
        break;
    }

    
    m_window.display();
}







void Game::switchLevel(int levelNumber)
{
    
    delete m_currentLevel;

    
    m_currentLevel = new Level(levelNumber);

    
    m_state = GameState::PLAYING;

    
    std::string musicFile = "assets/music/level" + std::to_string(levelNumber) + "_music.wav";
    playMusic(musicFile);
}






void Game::playMusic(const std::string& musicFile)
{
    
    m_music.stop();

    
    if (!m_music.openFromFile(musicFile))
    {
        std::cerr << "[Erreur] Musique introuvable : " << musicFile << std::endl;
        return;
    }

    
    m_music.setLoop(true);

    
    m_music.play();
}
