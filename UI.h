#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class UI
{
public:
    
    UI(const std::string& fontPath,
       sf::Texture& menuBgTexture,
       sf::Texture& gameoverBgTexture,
       sf::Texture& winBgTexture,
       sf::Texture& logoTexture);

    

    
    
    void drawMainMenu(sf::RenderWindow& window, sf::Vector2i mousePos);

    
    
    void drawLevelSelect(sf::RenderWindow& window, sf::Vector2i mousePos);

    
    void drawHUD(sf::RenderWindow& window, int score, int highScore, bool showHighScore);

    
    void drawPause(sf::RenderWindow& window);

    
    
    void drawGameOver(sf::RenderWindow& window, int score, sf::Vector2i mousePos);

    
    
    void drawVictory(sf::RenderWindow& window, int score, sf::Vector2i mousePos);

    

    
    void updateMenuBackground(float deltaTime);

    

    
    bool isStartClicked(sf::Vector2i mousePos) const;

    
    bool isQuitClicked(sf::Vector2i mousePos) const;

    
    int getLevelClicked(sf::Vector2i mousePos) const;

    
    bool isBackClicked(sf::Vector2i mousePos) const;

    
    bool isRestartClicked(sf::Vector2i mousePos) const;

    
    bool isMenuFromGameOverClicked(sf::Vector2i mousePos) const;

    
    bool isNextLevelClicked(sf::Vector2i mousePos) const;

    
    bool isMenuFromWinClicked(sf::Vector2i mousePos) const;

private:
    
    sf::Font   m_font;

    
    sf::Sprite m_menuBgSprite1;       
    sf::Sprite m_menuBgSprite2;       
    sf::Sprite m_gameoverBgSprite;    
    sf::Sprite m_winBgSprite;         
    sf::Sprite m_logoSprite;          
    sf::Sprite m_logoSprite2;         

    
    float      m_menuBgX;
    
    float      m_logoSpeed;
    float      m_logoBaseY;

    
    sf::RectangleShape m_btnStart;
    sf::Text           m_btnStartText;
    sf::RectangleShape m_btnQuit;
    sf::Text           m_btnQuitText;

    
    sf::RectangleShape m_btnLevel[3];
    sf::Text           m_btnLevelText[3];
    sf::RectangleShape m_btnBack;
    sf::Text           m_btnBackText;

    
    sf::Text           m_scoreText;
    sf::Text           m_highScoreText;

    
    sf::Text           m_noteText;      
    sf::Text           m_noteDescText; 

    
    sf::RectangleShape m_pauseOverlay;
    sf::Text           m_pauseText;

    
    sf::Text            m_gameOverTitle;
    sf::Text            m_gameOverScore;
    sf::RectangleShape  m_btnRestart;
    sf::Text            m_btnRestartText;
    sf::RectangleShape  m_btnMenuGO;
    sf::Text            m_btnMenuGOText;

    
    sf::Text            m_winTitle;
    sf::Text            m_winScore;
    sf::RectangleShape  m_btnNextLevel;
    sf::Text            m_btnNextLevelText;
    sf::RectangleShape  m_btnMenuWin;
    sf::Text            m_btnMenuWinText;

    
    
    void centerTextX(sf::Text& text, float y, float windowWidth);
    
    void applyHover(sf::RectangleShape& btn, sf::Vector2i mousePos, sf::Color normal, sf::Color hover);
};
