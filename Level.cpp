




#include "Level.h"
#include <iostream>   
#include <cstdlib>    
#include <ctime>      
#include <algorithm>  





Level::Level(int levelNumber)
    : m_scoreManager("highscore_atlasrunner.txt"),  
      m_levelNumber(levelNumber),
      m_gameOver(false),
      m_won(false),
      m_paused(false),
      m_groundX(0.f),
      m_groundX2(0.f),
      m_useLevel1ManualParallax(false),
      m_useLevel2ManualParallax(false),
      m_level2ScrollSpeed(420.f),
      m_useLevel3ManualParallax(false)
{
    
    static bool s_randomSeeded = false;
    if (!s_randomSeeded)
    {
        srand(static_cast<unsigned>(time(nullptr)));
        s_randomSeeded = true;
    }

    
    loadAssets(levelNumber);

    
    m_scoreManager.reset();

    
    m_spawnClock.restart();

    
    m_nextSpawn = m_spawnInterval;
}





Level::~Level()
{
    delete m_player;
}






void Level::loadAssets(int levelNumber)
{
    std::string lvlFolder = "assets/images/level" + std::to_string(levelNumber) + "/";
    const std::string pro1Base = "assets/images/";
    const float viewW = 1500.f;
    const float viewH = 900.f;

    m_useLevel1ManualParallax = false;
    m_useLevel2ManualParallax = false;
    m_useLevel3ManualParallax = false;

    
    if (levelNumber == 1)
    {
        m_obstacleSpeed  = 355.f;   
        m_spawnInterval  = 3.0f;    
        m_scoreTarget    = 3000;    
        
        m_groundSpeed    = 360.f;
    }
    else if (levelNumber == 2)
    {
        m_obstacleSpeed  = 417.f;   
        m_spawnInterval  = 2.6f;    
        m_scoreTarget    = 6000;    
        
        m_groundSpeed    = 420.f;
    }
    else 
    {
        m_obstacleSpeed  = 485.f;   
        m_spawnInterval  = 2.6f;    
        m_scoreTarget    = 0;       
        
        m_groundSpeed    = 60.f;
    }

    
    std::vector<std::string> bgFiles;
    if (levelNumber == 1)
    {
        
        
        m_useLevel1ManualParallax = true;
        m_level1LayerSpeeds = {30.f, 60.f, 150.f, 150.f, 360.f};
        const std::vector<std::string> origPaths = {
            pro1Base + "level1/L1.png",
            pro1Base + "level1/L2.png",
            pro1Base + "level1/L3.png",
            pro1Base + "level1/L4.png",
            pro1Base + "level1/L5.png"
        };
        const std::vector<std::string> copyPaths = {
            pro1Base + "level1/L1.png",
            pro1Base + "level1/L2C.png",
            pro1Base + "level1/L3.png",
            pro1Base + "level1/L4.png",
            pro1Base + "level1/L5.png"
        };

        m_level1Textures.resize(origPaths.size());
        m_level1CopyTextures.resize(copyPaths.size());
        m_level1Sprites.resize(origPaths.size());
        m_level1CopySprites.resize(copyPaths.size());

        for (std::size_t i = 0; i < origPaths.size(); ++i)
        {
            if (!m_level1Textures[i].loadFromFile(origPaths[i]))
            {
                std::string fallback = lvlFolder + "bg_layer" + std::to_string(static_cast<int>(i) + 1) + ".png";
                m_level1Textures[i].loadFromFile(fallback);
            }
            if (!m_level1CopyTextures[i].loadFromFile(copyPaths[i]))
            {
                m_level1CopyTextures[i].loadFromFile(origPaths[i]);
            }

            m_level1Sprites[i].setTexture(m_level1Textures[i]);
            m_level1CopySprites[i].setTexture(m_level1CopyTextures[i]);

            const sf::Vector2u s1 = m_level1Textures[i].getSize();
            const sf::Vector2u s2 = m_level1CopyTextures[i].getSize();
            if (s1.x > 0 && s1.y > 0)
            {
                m_level1Sprites[i].setScale(viewW / static_cast<float>(s1.x), viewH / static_cast<float>(s1.y));
            }
            if (s2.x > 0 && s2.y > 0)
            {
                m_level1CopySprites[i].setScale(viewW / static_cast<float>(s2.x), viewH / static_cast<float>(s2.y));
            }

            m_level1Sprites[i].setPosition(0.f, 0.f);
            m_level1CopySprites[i].setPosition(viewW, 0.f);
        }
    }
    else if (levelNumber == 2)
    {
        
        
        m_useLevel2ManualParallax = true;
        m_level2ScrollSpeed = 420.f;

        std::string mainBgPath = pro1Base + "level2/L1.jpg";
        if (!m_level2MainBgTexture.loadFromFile(mainBgPath))
        {
            m_level2MainBgTexture.loadFromFile(lvlFolder + "bg_layer1.png");
        }
        m_level2MainBgSprite.setTexture(m_level2MainBgTexture);
        if (m_level2MainBgTexture.getSize().x > 0 && m_level2MainBgTexture.getSize().y > 0)
        {
            m_level2MainBgSprite.setScale(
                viewW / static_cast<float>(m_level2MainBgTexture.getSize().x),
                viewH / static_cast<float>(m_level2MainBgTexture.getSize().y)
            );
        }
        m_level2MainBgSprite.setPosition(0.f, 0.f);

        std::string scrollPath = pro1Base + "level2/L1.jpg";
        if (!m_level2ScrollTexture.loadFromFile(scrollPath))
        {
            m_level2ScrollTexture.loadFromFile(lvlFolder + "bg_layer2.png");
        }
        m_level2ScrollSprite.setTexture(m_level2ScrollTexture);
        m_level2ScrollCopySprite.setTexture(m_level2ScrollTexture);
        if (m_level2ScrollTexture.getSize().x > 0 && m_level2ScrollTexture.getSize().y > 0)
        {
            const float sx = viewW / static_cast<float>(m_level2ScrollTexture.getSize().x);
            const float sy = viewH / static_cast<float>(m_level2ScrollTexture.getSize().y);
            m_level2ScrollSprite.setScale(sx, sy);
            m_level2ScrollCopySprite.setScale(sx, sy);
        }
        m_level2ScrollSprite.setPosition(0.f, 0.f);
        m_level2ScrollCopySprite.setPosition(viewW, 0.f);
    }
    else
    {
        
        m_useLevel3ManualParallax = true;
        m_level3LayerSpeeds = {90.f, 480.f, 150.f, 120.f, 60.f};
        const std::vector<std::string> layerPaths = {
            pro1Base + "level3/1.png",
            pro1Base + "level3/2.png",
            pro1Base + "level3/3.png",
            pro1Base + "level3/4.png",
            pro1Base + "level3/5.png"
        };

        m_level3Textures.resize(layerPaths.size());
        m_level3Sprites.resize(layerPaths.size());
        m_level3CopySprites.resize(layerPaths.size());

        for (std::size_t i = 0; i < layerPaths.size(); ++i)
        {
            if (!m_level3Textures[i].loadFromFile(layerPaths[i]))
            {
                std::string fallback = lvlFolder + "bg_layer" + std::to_string(static_cast<int>(i) + 1) + ".png";
                m_level3Textures[i].loadFromFile(fallback);
            }
            m_level3Sprites[i].setTexture(m_level3Textures[i]);
            m_level3CopySprites[i].setTexture(m_level3Textures[i]);

            const sf::Vector2u s = m_level3Textures[i].getSize();
            if (s.x > 0 && s.y > 0)
            {
                const float sx = viewW / static_cast<float>(s.x);
                const float sy = viewH / static_cast<float>(s.y);
                m_level3Sprites[i].setScale(sx, sy);
                m_level3CopySprites[i].setScale(sx, sy);
            }

            if (i == 0)
            {
                
                m_level3Sprites[i].setPosition(0.f, 0.f);
                m_level3CopySprites[i].setPosition(0.f, -viewH);
            }
            else
            {
                m_level3Sprites[i].setPosition(0.f, 0.f);
                m_level3CopySprites[i].setPosition(viewW, 0.f);
            }
        }

        std::string overlayPath = pro1Base + "level3/new.png";
        if (!m_level3OverlayTexture.loadFromFile(overlayPath))
        {
            m_level3OverlayTexture.loadFromFile(lvlFolder + "bg_layer2.png");
        }
        m_level3OverlaySprite.setTexture(m_level3OverlayTexture);
        if (m_level3OverlayTexture.getSize().x > 0 && m_level3OverlayTexture.getSize().y > 0)
        {
            m_level3OverlaySprite.setScale(
                viewW / static_cast<float>(m_level3OverlayTexture.getSize().x),
                viewH / static_cast<float>(m_level3OverlayTexture.getSize().y)
            );
        }
        m_level3OverlaySprite.setPosition(0.f, 0.f);
    }

    for (int i = 1; i <= static_cast<int>(bgFiles.size()); ++i)
    {
        
        m_bgTextures.emplace_back();
        std::string path = bgFiles[i - 1];

        if (!m_bgTextures.back().loadFromFile(path))
        {
            std::cerr << "[Erreur] Fond introuvable : " << path << std::endl;
            
            std::string fallbackPath = lvlFolder + "bg_layer" + std::to_string(i) + ".png";
            m_bgTextures.back().loadFromFile(fallbackPath);
        }

        
        float layerSpeed = 0.f;
        if (levelNumber == 1)
        {
            
            const float speeds[] = {30.f, 60.f, 60.f, 150.f, 150.f, 360.f};
            layerSpeed = speeds[i - 1];
        }
        else if (levelNumber == 2)
        {
            
            const float speeds[] = {0.f, 420.f};
            layerSpeed = speeds[i - 1];
        }
        else
        {
            
            const float speeds[] = {90.f, 480.f, 150.f, 120.f, 60.f};
            layerSpeed = speeds[i - 1];
        }

        
        bool isVertical = (levelNumber == 3 && i == 1);

        
        m_background.addLayer(m_bgTextures.back(), layerSpeed, isVertical);
    }

    
    std::string groundPath = lvlFolder + "ground.png";
    if (!m_groundTexture.loadFromFile(groundPath))
    {
        std::cerr << "[Erreur] Sol introuvable : " << groundPath << std::endl;
    }

    
    
    m_groundSprite.setTexture(m_groundTexture);
    m_groundSprite2.setTexture(m_groundTexture);

    float groundY = getGroundY(levelNumber);
    float texWidth = static_cast<float>(m_groundTexture.getSize().x);

    
    m_groundSprite.setPosition(0.f, groundY);
    m_groundX = 0.f;

    
    m_groundSprite2.setPosition(texWidth, groundY);
    m_groundX2 = texWidth;

    
    int numObstacles = 4;

    for (int i = 1; i <= numObstacles; ++i)
    {
        m_obstacleTextures.emplace_back();
        std::string obsPath = pro1Base + "level" + std::to_string(levelNumber) +
                              "/obstacle_level" + std::to_string(levelNumber) + std::to_string(i) + ".png";

        if (!m_obstacleTextures.back().loadFromFile(obsPath))
        {
            std::cerr << "[Erreur] Obstacle introuvable : " << obsPath << std::endl;
            
            std::string fallbackObsPath = lvlFolder + "obstacle_" + std::to_string(i) + ".png";
            m_obstacleTextures.back().loadFromFile(fallbackObsPath);
        }
    }

    
    
    
    std::string playerPath = "assets/images/level1/sprite.png";
    sf::Texture probeTexture;
    if (!probeTexture.loadFromFile(playerPath))
    {
        
        playerPath = lvlFolder + "player_spritesheet.png";
    }
    
    m_player = new Player(playerPath, groundY);

    
    if (levelNumber == 1 || levelNumber == 2)
    {
        m_player->setJumpPhysics(-650.f, 1000.f);
    }
    else
    {
        m_player->setJumpPhysics(-660.f, 1100.f);
    }
}






float Level::getGroundY(int levelNumber) const
{
    if (levelNumber == 1) return 662.f;   
    if (levelNumber == 2) return 635.f;   
    return 740.f;                          
}






void Level::spawnObstacle()
{
    if (m_obstacleTextures.empty())
    {
        return;
    }

    
    int idx = rand() % static_cast<int>(m_obstacleTextures.size());

    
    float startX = 1500.f;

    
    float startY = 688.f;
    if (m_levelNumber == 2) startY = 640.f;
    if (m_levelNumber == 3) startY = 730.f;

    
    m_obstacles.emplace_back(m_obstacleTextures[idx],
                              sf::Vector2f(startX, startY),
                              m_obstacleSpeed);
}






void Level::checkCollisions()
{
    
    sf::FloatRect playerBounds = m_player->getBounds();

    
    playerBounds.left   += 10.f;
    playerBounds.top    += 10.f;
    playerBounds.width  -= 20.f;
    playerBounds.height -= 20.f;

    for (const auto& obs : m_obstacles)
    {
        
        
        sf::FloatRect obsBounds = obs.getBounds();
        obsBounds.left   += 2.f;
        obsBounds.top    += 2.f;
        obsBounds.width  -= 4.f;
        obsBounds.height -= 4.f;

        
        if (playerBounds.intersects(obsBounds))
        {
            
            m_gameOver = true;

            
            if (m_levelNumber == 3)
            {
                m_scoreManager.save();
            }
            return; 
        }
    }
}












void Level::update(float deltaTime)
{
    
    if (m_paused || m_gameOver || m_won) return;

    
    m_background.update(deltaTime);

    
    if (m_levelNumber == 1 && m_useLevel1ManualParallax)
    {
        for (std::size_t i = 0; i < m_level1Sprites.size(); ++i)
        {
            const float spd = m_level1LayerSpeeds[i];
            m_level1Sprites[i].move(-spd * deltaTime, 0.f);
            m_level1CopySprites[i].move(-spd * deltaTime, 0.f);
            const float w = m_level1Sprites[i].getGlobalBounds().width;

            if (m_level1Sprites[i].getPosition().x + w <= 0.f)
                m_level1Sprites[i].setPosition(m_level1CopySprites[i].getPosition().x + w, 0.f);
            if (m_level1CopySprites[i].getPosition().x + w <= 0.f)
                m_level1CopySprites[i].setPosition(m_level1Sprites[i].getPosition().x + w, 0.f);
        }
    }
    else if (m_levelNumber == 2 && m_useLevel2ManualParallax)
    {
        m_level2ScrollSprite.move(-m_level2ScrollSpeed * deltaTime, 0.f);
        m_level2ScrollCopySprite.move(-m_level2ScrollSpeed * deltaTime, 0.f);
        const float w = m_level2ScrollSprite.getGlobalBounds().width;

        if (m_level2ScrollSprite.getPosition().x + w <= 0.f)
            m_level2ScrollSprite.setPosition(m_level2ScrollCopySprite.getPosition().x + w, 0.f);
        if (m_level2ScrollCopySprite.getPosition().x + w <= 0.f)
            m_level2ScrollCopySprite.setPosition(m_level2ScrollSprite.getPosition().x + w, 0.f);
    }
    else if (m_levelNumber == 3 && m_useLevel3ManualParallax && m_level3Sprites.size() >= 5)
    {
        for (std::size_t i = 0; i < m_level3Sprites.size(); ++i)
        {
            const float spd = m_level3LayerSpeeds[i];
            if (i == 0)
            {
                
                m_level3Sprites[i].move(0.f, spd * deltaTime);
                m_level3CopySprites[i].move(0.f, spd * deltaTime);
                const float h = m_level3Sprites[i].getGlobalBounds().height;
                if (m_level3Sprites[i].getPosition().y >= h)
                    m_level3Sprites[i].setPosition(0.f, m_level3CopySprites[i].getPosition().y - h);
                if (m_level3CopySprites[i].getPosition().y >= h)
                    m_level3CopySprites[i].setPosition(0.f, m_level3Sprites[i].getPosition().y - h);
            }
            else
            {
                m_level3Sprites[i].move(-spd * deltaTime, 0.f);
                m_level3CopySprites[i].move(-spd * deltaTime, 0.f);
                const float w = m_level3Sprites[i].getGlobalBounds().width;
                if (m_level3Sprites[i].getPosition().x + w <= 0.f)
                    m_level3Sprites[i].setPosition(m_level3CopySprites[i].getPosition().x + w, 0.f);
                if (m_level3CopySprites[i].getPosition().x + w <= 0.f)
                    m_level3CopySprites[i].setPosition(m_level3Sprites[i].getPosition().x + w, 0.f);
            }
        }
    }
    else
    {
        float texWidth = static_cast<float>(m_groundTexture.getSize().x);
        m_groundX  -= m_groundSpeed * deltaTime;
        m_groundX2 -= m_groundSpeed * deltaTime;

        if (m_groundX + texWidth <= 0.f)
            m_groundX = m_groundX2 + texWidth;

        if (m_groundX2 + texWidth <= 0.f)
            m_groundX2 = m_groundX + texWidth;

        m_groundSprite.setPosition(m_groundX, getGroundY(m_levelNumber));
        m_groundSprite2.setPosition(m_groundX2, getGroundY(m_levelNumber));
    }

    
    m_player->update(deltaTime);

    
    float elapsed = m_spawnClock.getElapsedTime().asSeconds();
    if (elapsed >= m_nextSpawn)
    {
        spawnObstacle();
        m_spawnClock.restart();

        
        m_nextSpawn = m_spawnInterval;
    }

    
    for (auto& obs : m_obstacles)
    {
        obs.move(deltaTime);
    }

    
    m_obstacles.erase(
        std::remove_if(m_obstacles.begin(), m_obstacles.end(),
                       [](const Obstacle& o) { return o.isOffScreen(); }),
        m_obstacles.end()
    );

    
    checkCollisions();

    
    m_scoreManager.update(m_obstacleSpeed, deltaTime);

    
    if (m_scoreTarget > 0 && m_scoreManager.getScore() >= m_scoreTarget)
    {
        m_won = true;
    }
}





void Level::handleInput(sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed)
    {
        
        if (event.key.code == sf::Keyboard::Space ||
            event.key.code == sf::Keyboard::W     ||
            event.key.code == sf::Keyboard::Up)
        {
            m_player->jump();
        }

        
        if (event.key.code == sf::Keyboard::Escape)
        {
            m_paused = !m_paused;
        }
    }
}






void Level::draw(sf::RenderWindow& window)
{
    
    if (m_levelNumber == 1 && m_useLevel1ManualParallax && m_level1Sprites.size() >= 5)
    {
        
        window.draw(m_level1Sprites[0]);
        window.draw(m_level1CopySprites[0]);
        
        window.draw(m_level1Sprites[1]);
        window.draw(m_level1CopySprites[1]);
        
        window.draw(m_level1Sprites[2]);
        window.draw(m_level1CopySprites[2]);
        
        window.draw(m_level1Sprites[3]);
        window.draw(m_level1CopySprites[3]);

        
        for (auto& obs : m_obstacles)
        {
            window.draw(obs.getSprite());
        }
        window.draw(m_player->getSprite());

        
        window.draw(m_level1Sprites[4]);
        window.draw(m_level1CopySprites[4]);
    }
    else if (m_levelNumber == 2 && m_useLevel2ManualParallax)
    {
        
        window.draw(m_level2MainBgSprite);
        window.draw(m_level2ScrollSprite);
        window.draw(m_level2ScrollCopySprite);

        for (auto& obs : m_obstacles)
        {
            window.draw(obs.getSprite());
        }
        window.draw(m_player->getSprite());
    }
    else if (m_levelNumber == 3 && m_useLevel3ManualParallax && m_level3Sprites.size() >= 5)
    {
        
        window.draw(m_level3Sprites[4]);      
        window.draw(m_level3CopySprites[4]);
        window.draw(m_level3Sprites[3]);      
        window.draw(m_level3CopySprites[3]);
        window.draw(m_level3Sprites[2]);      
        window.draw(m_level3CopySprites[2]);
        window.draw(m_level3OverlaySprite);   
        window.draw(m_level3Sprites[1]);      
        window.draw(m_level3CopySprites[1]);

        for (auto& obs : m_obstacles)
        {
            window.draw(obs.getSprite());
        }
        window.draw(m_player->getSprite());

        window.draw(m_level3Sprites[0]);      
        window.draw(m_level3CopySprites[0]);
    }
    else
    {
        m_background.draw(window);
        window.draw(m_groundSprite);
        window.draw(m_groundSprite2);
        for (auto& obs : m_obstacles)
        {
            window.draw(obs.getSprite());
        }
        window.draw(m_player->getSprite());
    }
}






bool Level::isGameOver() const { return m_gameOver; }


bool Level::isWon() const { return m_won; }


int Level::getLevelNumber() const { return m_levelNumber; }


int Level::getScore() const { return m_scoreManager.getScore(); }


int Level::getHighScore() const { return m_scoreManager.getHighScore(); }


bool Level::isPaused() const { return m_paused; }


void Level::togglePause() { m_paused = !m_paused; }
