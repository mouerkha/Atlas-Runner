



#include "UI.h"
#include <algorithm>
#include <iostream>  







UI::UI(const std::string& fontPath,
       sf::Texture& menuBgTexture,
       sf::Texture& gameoverBgTexture,
       sf::Texture& winBgTexture,
       sf::Texture& logoTexture)
    : m_menuBgX(0.f),
      m_logoSpeed(220.f),
      m_logoBaseY(0.f)
{
    
    if (!m_font.loadFromFile(fontPath))
    {
        std::cerr << "[Erreur] Police introuvable : " << fontPath << std::endl;
    }

    
    
    m_menuBgSprite1.setTexture(menuBgTexture);
    m_menuBgSprite2.setTexture(menuBgTexture);

    float bgW = static_cast<float>(menuBgTexture.getSize().x);
    m_menuBgSprite1.setPosition(0.f, 0.f);
    m_menuBgSprite2.setPosition(bgW, 0.f);

    
    m_logoSprite.setTexture(logoTexture);
    
    float logoW = static_cast<float>(logoTexture.getSize().x);
    float logoH = static_cast<float>(logoTexture.getSize().y);
    float scaleX = 1500.f / logoW;
    float scaleY = 900.f / logoH;
    m_logoSprite.setScale(scaleX, scaleY);
    m_logoSprite2.setTexture(logoTexture);
    m_logoSprite2.setScale(scaleX, scaleY);
    m_logoSprite.setPosition(0.f, m_logoBaseY);
    m_logoSprite2.setPosition(1500.f, m_logoBaseY);

    
    m_gameoverBgSprite.setTexture(gameoverBgTexture);
    
    float scaleX_go = 1500.f / static_cast<float>(gameoverBgTexture.getSize().x);
    float scaleY_go = 900.f  / static_cast<float>(gameoverBgTexture.getSize().y);
    m_gameoverBgSprite.setScale(scaleX_go, scaleY_go);

    
    m_winBgSprite.setTexture(winBgTexture);
    float scaleX_win = 1500.f / static_cast<float>(winBgTexture.getSize().x);
    float scaleY_win = 900.f  / static_cast<float>(winBgTexture.getSize().y);
    m_winBgSprite.setScale(scaleX_win, scaleY_win);

    
    
    

    
    m_btnStart.setSize(sf::Vector2f(320.f, 78.f));
    m_btnStart.setFillColor(sf::Color(40, 156, 117));
    m_btnStart.setOutlineThickness(1.5f);
    m_btnStart.setOutlineColor(sf::Color(168, 236, 215));
    m_btnStart.setPosition((1500.f - 320.f) / 2.f, 575.f);

    m_btnStartText.setFont(m_font);
    m_btnStartText.setString("Start");
    m_btnStartText.setCharacterSize(36);
    m_btnStartText.setFillColor(sf::Color::White);
    
    sf::FloatRect tRect = m_btnStartText.getLocalBounds();
    m_btnStartText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_btnStartText.setPosition(m_btnStart.getPosition().x + 160.f,
                                m_btnStart.getPosition().y + 39.f);

    
    m_btnQuit.setSize(sf::Vector2f(320.f, 78.f));
    m_btnQuit.setFillColor(sf::Color(191, 79, 88));
    m_btnQuit.setOutlineThickness(1.5f);
    m_btnQuit.setOutlineColor(sf::Color(246, 201, 206));
    m_btnQuit.setPosition((1500.f - 320.f) / 2.f, 675.f);

    m_btnQuitText.setFont(m_font);
    m_btnQuitText.setString("Quit");
    m_btnQuitText.setCharacterSize(36);
    m_btnQuitText.setFillColor(sf::Color::White);
    tRect = m_btnQuitText.getLocalBounds();
    m_btnQuitText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_btnQuitText.setPosition(m_btnQuit.getPosition().x + 160.f,
                               m_btnQuit.getPosition().y + 39.f);

    
    
    

    std::string levelNames[3] = { "Level 01", "Level 02", "Endless Run" };
    sf::Color   levelColors[3] = {
        sf::Color(30, 130, 60),    
        sf::Color(180, 120, 20),   
        sf::Color(100, 30, 130)    
    };

    for (int i = 0; i < 3; ++i)
    {
        m_btnLevel[i].setSize(sf::Vector2f(460.f, 78.f));
        m_btnLevel[i].setFillColor(levelColors[i]);
        m_btnLevel[i].setOutlineThickness(1.5f);
        m_btnLevel[i].setOutlineColor(sf::Color(220, 230, 245));
        m_btnLevel[i].setPosition((1500.f - 460.f) / 2.f, 335.f + i * 115.f);

        m_btnLevelText[i].setFont(m_font);
        m_btnLevelText[i].setString(levelNames[i]);
        m_btnLevelText[i].setCharacterSize(30);
        m_btnLevelText[i].setFillColor(sf::Color::White);
        tRect = m_btnLevelText[i].getLocalBounds();
        m_btnLevelText[i].setOrigin(tRect.left + tRect.width / 2.f,
                                     tRect.top  + tRect.height / 2.f);
        m_btnLevelText[i].setPosition(m_btnLevel[i].getPosition().x + 230.f,
                                       m_btnLevel[i].getPosition().y + 39.f);
    }

    
    m_btnBack.setSize(sf::Vector2f(160.f, 55.f));
    m_btnBack.setFillColor(sf::Color(72, 84, 118));
    m_btnBack.setOutlineThickness(1.5f);
    m_btnBack.setOutlineColor(sf::Color(195, 210, 245));
    m_btnBack.setPosition(40.f, 40.f);

    m_btnBackText.setFont(m_font);
    m_btnBackText.setString("Back");
    m_btnBackText.setCharacterSize(24);
    m_btnBackText.setFillColor(sf::Color::White);
    tRect = m_btnBackText.getLocalBounds();
    m_btnBackText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_btnBackText.setPosition(120.f, 67.f);

    
    
    

    m_scoreText.setFont(m_font);
    m_scoreText.setCharacterSize(36);
    m_scoreText.setFillColor(sf::Color(245, 250, 255));
    m_scoreText.setOutlineColor(sf::Color(8, 16, 28));
    m_scoreText.setOutlineThickness(3.f);
    m_scoreText.setPosition(34.f, 24.f);

    m_highScoreText.setFont(m_font);
    m_highScoreText.setCharacterSize(30);
    m_highScoreText.setFillColor(sf::Color(255, 224, 90));
    m_highScoreText.setOutlineColor(sf::Color(8, 16, 28));
    m_highScoreText.setOutlineThickness(3.f);
    m_highScoreText.setPosition(34.f, 74.f);

    
    m_noteText.setFont(m_font);
    m_noteText.setString("Note:");
    m_noteText.setCharacterSize(30);
    m_noteText.setFillColor(sf::Color(255, 220, 50));  
    tRect = m_noteText.getLocalBounds();
    m_noteText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_noteText.setPosition(750.f, 760.f);

    m_noteDescText.setFont(m_font);
    m_noteDescText.setString("Maintain a good distance from obstacles or you will end up dead!");
    m_noteDescText.setCharacterSize(24);
    m_noteDescText.setFillColor(sf::Color::White);
    tRect = m_noteDescText.getLocalBounds();
    m_noteDescText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_noteDescText.setPosition(750.f, 808.f);

    
    
    

    
    m_pauseOverlay.setSize(sf::Vector2f(1500.f, 900.f));
    m_pauseOverlay.setFillColor(sf::Color(0, 0, 0, 175));
    m_pauseOverlay.setPosition(0.f, 0.f);

    m_pauseText.setFont(m_font);
    m_pauseText.setString("PAUSED\n\nPress ESC to resume");
    m_pauseText.setCharacterSize(56);
    m_pauseText.setFillColor(sf::Color(240, 247, 255));
    m_pauseText.setOutlineColor(sf::Color(8, 16, 28));
    m_pauseText.setOutlineThickness(3.f);
    tRect = m_pauseText.getLocalBounds();
    m_pauseText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_pauseText.setPosition(750.f, 450.f);

    
    
    

    m_gameOverTitle.setFont(m_font);
    m_gameOverTitle.setString("GAME OVER");
    m_gameOverTitle.setCharacterSize(86);
    m_gameOverTitle.setFillColor(sf::Color(245, 82, 82));
    m_gameOverTitle.setOutlineColor(sf::Color(10, 20, 34));
    m_gameOverTitle.setOutlineThickness(4.f);
    tRect = m_gameOverTitle.getLocalBounds();
    m_gameOverTitle.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_gameOverTitle.setPosition(750.f, 260.f);

    m_gameOverScore.setFont(m_font);
    m_gameOverScore.setCharacterSize(42);
    m_gameOverScore.setFillColor(sf::Color(245, 250, 255));
    m_gameOverScore.setOutlineColor(sf::Color(10, 20, 34));
    m_gameOverScore.setOutlineThickness(3.f);
    tRect = m_gameOverScore.getLocalBounds();
    m_gameOverScore.setPosition(750.f, 420.f);

    
    m_btnRestart.setSize(sf::Vector2f(260.f, 72.f));
    m_btnRestart.setFillColor(sf::Color(40, 156, 117));
    m_btnRestart.setOutlineThickness(1.5f);
    m_btnRestart.setOutlineColor(sf::Color(168, 236, 215));
    m_btnRestart.setPosition(750.f - 280.f, 560.f);

    m_btnRestartText.setFont(m_font);
    m_btnRestartText.setString("Restart");
    m_btnRestartText.setCharacterSize(30);
    m_btnRestartText.setFillColor(sf::Color::White);
    tRect = m_btnRestartText.getLocalBounds();
    m_btnRestartText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_btnRestartText.setPosition(m_btnRestart.getPosition().x + 130.f,
                                  m_btnRestart.getPosition().y + 36.f);

    
    m_btnMenuGO.setSize(sf::Vector2f(260.f, 72.f));
    m_btnMenuGO.setFillColor(sf::Color(88, 110, 198));
    m_btnMenuGO.setOutlineThickness(1.5f);
    m_btnMenuGO.setOutlineColor(sf::Color(187, 205, 255));
    m_btnMenuGO.setPosition(750.f + 20.f, 560.f);

    m_btnMenuGOText.setFont(m_font);
    m_btnMenuGOText.setString("Menu");
    m_btnMenuGOText.setCharacterSize(30);
    m_btnMenuGOText.setFillColor(sf::Color::White);
    tRect = m_btnMenuGOText.getLocalBounds();
    m_btnMenuGOText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_btnMenuGOText.setPosition(m_btnMenuGO.getPosition().x + 130.f,
                                 m_btnMenuGO.getPosition().y + 36.f);

    
    
    

    m_winTitle.setFont(m_font);
    m_winTitle.setString("YOU WIN ");
    m_winTitle.setCharacterSize(86);
    m_winTitle.setFillColor(sf::Color(84, 235, 126));
    m_winTitle.setOutlineColor(sf::Color(10, 20, 34));
    m_winTitle.setOutlineThickness(4.f);
    tRect = m_winTitle.getLocalBounds();
    m_winTitle.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_winTitle.setPosition(750.f, 250.f);

    m_winScore.setFont(m_font);
    m_winScore.setCharacterSize(42);
    m_winScore.setFillColor(sf::Color(245, 250, 255));
    m_winScore.setOutlineColor(sf::Color(10, 20, 34));
    m_winScore.setOutlineThickness(3.f);

    
    m_btnNextLevel.setSize(sf::Vector2f(300.f, 72.f));
    m_btnNextLevel.setFillColor(sf::Color(40, 156, 117));
    m_btnNextLevel.setOutlineThickness(1.5f);
    m_btnNextLevel.setOutlineColor(sf::Color(168, 236, 215));
    m_btnNextLevel.setPosition(750.f - 320.f, 560.f);

    m_btnNextLevelText.setFont(m_font);
    m_btnNextLevelText.setString("Next Level");
    m_btnNextLevelText.setCharacterSize(30);
    m_btnNextLevelText.setFillColor(sf::Color::White);
    tRect = m_btnNextLevelText.getLocalBounds();
    m_btnNextLevelText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_btnNextLevelText.setPosition(m_btnNextLevel.getPosition().x + 150.f,
                                    m_btnNextLevel.getPosition().y + 36.f);

    
    m_btnMenuWin.setSize(sf::Vector2f(260.f, 72.f));
    m_btnMenuWin.setFillColor(sf::Color(88, 110, 198));
    m_btnMenuWin.setOutlineThickness(1.5f);
    m_btnMenuWin.setOutlineColor(sf::Color(187, 205, 255));
    m_btnMenuWin.setPosition(750.f + 20.f, 560.f);

    m_btnMenuWinText.setFont(m_font);
    m_btnMenuWinText.setString("Menu");
    m_btnMenuWinText.setCharacterSize(30);
    m_btnMenuWinText.setFillColor(sf::Color::White);
    tRect = m_btnMenuWinText.getLocalBounds();
    m_btnMenuWinText.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    m_btnMenuWinText.setPosition(m_btnMenuWin.getPosition().x + 130.f,
                                  m_btnMenuWin.getPosition().y + 36.f);
}







void UI::updateMenuBackground(float deltaTime)
{
    
    float menuBgSpeed = 80.f;

    
    m_menuBgSprite1.move(-menuBgSpeed * deltaTime, 0.f);
    m_menuBgSprite2.move(-menuBgSpeed * deltaTime, 0.f);

    float bgW = static_cast<float>(m_menuBgSprite1.getTexture()->getSize().x);

    
    if (m_menuBgSprite1.getPosition().x + bgW <= 0.f)
    {
        m_menuBgSprite1.setPosition(m_menuBgSprite2.getPosition().x + bgW, 0.f);
    }

    
    if (m_menuBgSprite2.getPosition().x + bgW <= 0.f)
    {
        m_menuBgSprite2.setPosition(m_menuBgSprite1.getPosition().x + bgW, 0.f);
    }

    
    m_logoSprite.move(-m_logoSpeed * deltaTime, 0.f);
    m_logoSprite2.move(-m_logoSpeed * deltaTime, 0.f);
    float logoDrawW = m_logoSprite.getGlobalBounds().width;
    if (m_logoSprite.getPosition().x + logoDrawW < 0.f)
    {
        m_logoSprite.setPosition(m_logoSprite2.getPosition().x + logoDrawW, m_logoBaseY);
    }
    if (m_logoSprite2.getPosition().x + logoDrawW < 0.f)
    {
        m_logoSprite2.setPosition(m_logoSprite.getPosition().x + logoDrawW, m_logoBaseY);
    }
}






void UI::drawMainMenu(sf::RenderWindow& window, sf::Vector2i mousePos)
{
    
    window.draw(m_menuBgSprite1);
    window.draw(m_menuBgSprite2);

    
    sf::RectangleShape overlay(sf::Vector2f(1500.f, 900.f));
    overlay.setFillColor(sf::Color(0, 0, 0, 95));
    window.draw(overlay);

    
    window.draw(m_logoSprite);
    window.draw(m_logoSprite2);

    
    sf::Text title;
    title.setFont(m_font);
    title.setString("ATLAS RUNNER");
    title.setCharacterSize(78);
    title.setFillColor(sf::Color(245, 250, 255));
    title.setOutlineColor(sf::Color(10, 22, 40));
    title.setOutlineThickness(4.f);
    sf::FloatRect titleRect = title.getLocalBounds();
    title.setOrigin(titleRect.left + titleRect.width / 2.f,
                    titleRect.top + titleRect.height / 2.f);
    title.setPosition(750.f, 190.f);
    window.draw(title);

    sf::Text subtitle;
    subtitle.setFont(m_font)  ;
    subtitle.setString("Choose your run and beat your best score");
    subtitle.setCharacterSize(28);
    subtitle.setFillColor(sf::Color(225, 235, 255, 230));
    sf::FloatRect subRect = subtitle.getLocalBounds();
    subtitle.setOrigin(subRect.left + subRect.width / 2.f,
                       subRect.top + subRect.height / 2.f);
    subtitle.setPosition(750.f, 255.f);
    window.draw(subtitle);

    
    applyHover(m_btnStart, mousePos, sf::Color(40, 156, 117),  sf::Color(66, 185, 143));
    applyHover(m_btnQuit,  mousePos, sf::Color(191, 79, 88),   sf::Color(214, 106, 115));

    
    window.draw(m_btnStart);
    window.draw(m_btnStartText);
    window.draw(m_btnQuit);
    window.draw(m_btnQuitText);
}





void UI::drawLevelSelect(sf::RenderWindow& window, sf::Vector2i mousePos)
{
    
    window.draw(m_menuBgSprite1);
    window.draw(m_menuBgSprite2);

    sf::RectangleShape overlay(sf::Vector2f(1500.f, 900.f));
    overlay.setFillColor(sf::Color(0, 0, 0, 105));
    window.draw(overlay);

    
    sf::Text title;
    title.setFont(m_font);
    title.setString("Select a Level");
    title.setCharacterSize(62);
    title.setFillColor(sf::Color::White);
    title.setOutlineColor(sf::Color(12, 20, 36));
    title.setOutlineThickness(3.f);
    sf::FloatRect tRect = title.getLocalBounds();
    title.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    title.setPosition(750.f, 185.f);
    window.draw(title);

    sf::Text subtitle;
    subtitle.setFont(m_font);
    subtitle.setString("Pick a challenge that fits your mood");
    subtitle.setCharacterSize(24);
    subtitle.setFillColor(sf::Color(225, 235, 255, 230));
    tRect = subtitle.getLocalBounds();
    subtitle.setOrigin(tRect.left + tRect.width / 2.f, tRect.top + tRect.height / 2.f);
    subtitle.setPosition(750.f, 238.f);
    window.draw(subtitle);

    
    applyHover(m_btnBack, mousePos, sf::Color(72, 84, 118), sf::Color(95, 113, 160));
    window.draw(m_btnBack);
    window.draw(m_btnBackText);

    
    sf::Color hoverColors[3] = {
        sf::Color(64, 186, 126),
        sf::Color(212, 158, 56),
        sf::Color(153, 82, 196)
    };
    sf::Color normalColors[3] = {
        sf::Color(38, 145, 94),
        sf::Color(190, 134, 38),
        sf::Color(116, 52, 160)
    };

    for (int i = 0; i < 3; ++i)
    {
        applyHover(m_btnLevel[i], mousePos, normalColors[i], hoverColors[i]);
        window.draw(m_btnLevel[i]);
        window.draw(m_btnLevelText[i]);
    }

    
    window.draw(m_noteText);
    window.draw(m_noteDescText);
}





void UI::drawHUD(sf::RenderWindow& window, int score, int highScore, bool showHighScore)
{
    
    m_scoreText.setString("Score : " + std::to_string(score));
    window.draw(m_scoreText);

    
    if (showHighScore)
    {
        m_highScoreText.setString("Meilleur : " + std::to_string(highScore));
        window.draw(m_highScoreText);
    }
}





void UI::drawPause(sf::RenderWindow& window)
{
    window.draw(m_pauseOverlay);
    window.draw(m_pauseText);
}





void UI::drawGameOver(sf::RenderWindow& window, int score, sf::Vector2i mousePos)
{
    
    window.draw(m_gameoverBgSprite);
    sf::RectangleShape overlay(sf::Vector2f(1500.f, 900.f));
    overlay.setFillColor(sf::Color(0, 0, 0, 115));
    window.draw(overlay);

    
    window.draw(m_gameOverTitle);

    
    m_gameOverScore.setString("Score : " + std::to_string(score));
    sf::FloatRect sRect = m_gameOverScore.getLocalBounds();
    m_gameOverScore.setOrigin(sRect.left + sRect.width / 2.f, sRect.top + sRect.height / 2.f);
    m_gameOverScore.setPosition(750.f, 380.f);
    window.draw(m_gameOverScore);

    
    applyHover(m_btnRestart, mousePos, sf::Color(40, 156, 117), sf::Color(66, 185, 143));
    applyHover(m_btnMenuGO,  mousePos, sf::Color(88, 110, 198), sf::Color(116, 143, 230));

    window.draw(m_btnRestart);
    window.draw(m_btnRestartText);
    window.draw(m_btnMenuGO);
    window.draw(m_btnMenuGOText);
}





void UI::drawVictory(sf::RenderWindow& window, int score, sf::Vector2i mousePos)
{
    
    window.draw(m_winBgSprite);
    sf::RectangleShape overlay(sf::Vector2f(1500.f, 900.f));
    overlay.setFillColor(sf::Color(0, 0, 0, 115));
    window.draw(overlay);

    
    window.draw(m_winTitle);

    
    m_winScore.setString("Score : " + std::to_string(score));
    sf::FloatRect sRect = m_winScore.getLocalBounds();
    m_winScore.setOrigin(sRect.left + sRect.width / 2.f, sRect.top + sRect.height / 2.f);
    m_winScore.setPosition(750.f, 370.f);
    window.draw(m_winScore);

    
    applyHover(m_btnNextLevel, mousePos, sf::Color(40, 156, 117), sf::Color(66, 185, 143));
    applyHover(m_btnMenuWin,   mousePos, sf::Color(88, 110, 198), sf::Color(116, 143, 230));

    window.draw(m_btnNextLevel);
    window.draw(m_btnNextLevelText);
    window.draw(m_btnMenuWin);
    window.draw(m_btnMenuWinText);
}






bool UI::isStartClicked(sf::Vector2i mousePos) const
{
    return m_btnStart.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                  static_cast<float>(mousePos.y));
}

bool UI::isQuitClicked(sf::Vector2i mousePos) const
{
    return m_btnQuit.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                 static_cast<float>(mousePos.y));
}

int UI::getLevelClicked(sf::Vector2i mousePos) const
{
    for (int i = 0; i < 3; ++i)
    {
        if (m_btnLevel[i].getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                      static_cast<float>(mousePos.y)))
        {
            return i + 1; 
        }
    }
    return 0; 
}

bool UI::isBackClicked(sf::Vector2i mousePos) const
{
    return m_btnBack.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                 static_cast<float>(mousePos.y));
}

bool UI::isRestartClicked(sf::Vector2i mousePos) const
{
    return m_btnRestart.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                    static_cast<float>(mousePos.y));
}

bool UI::isMenuFromGameOverClicked(sf::Vector2i mousePos) const
{
    return m_btnMenuGO.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                   static_cast<float>(mousePos.y));
}

bool UI::isNextLevelClicked(sf::Vector2i mousePos) const
{
    return m_btnNextLevel.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                      static_cast<float>(mousePos.y));
}

bool UI::isMenuFromWinClicked(sf::Vector2i mousePos) const
{
    return m_btnMenuWin.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                    static_cast<float>(mousePos.y));
}





void UI::centerTextX(sf::Text& text, float y, float windowWidth)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
    text.setPosition(windowWidth / 2.f, y);
}





void UI::applyHover(sf::RectangleShape& btn, sf::Vector2i mousePos,
                    sf::Color normal, sf::Color hover)
{
    if (btn.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                       static_cast<float>(mousePos.y)))
    {
        btn.setFillColor(hover);  
    }
    else
    {
        btn.setFillColor(normal); 
    }
}
