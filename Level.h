#pragma once

#include "Background.h"
#include "Player.h"
#include "Obstacle.h"
#include "ScoreManager.h"

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>

class Level
{
public:
    
    Level(int levelNumber);

    ~Level();

    void update(float deltaTime);

    void handleInput(sf::Event& event);

    void draw(sf::RenderWindow& window);

    bool isGameOver() const;

    bool isWon() const;

    int getLevelNumber() const;

    int getScore() const;

    int getHighScore() const;

    bool isPaused() const;

    void togglePause();

private:
    
    std::vector<sf::Texture> m_bgTextures;
    
    std::vector<sf::Texture> m_obstacleTextures;
    
    sf::Texture              m_groundTexture;
    
    sf::Sprite               m_groundSprite;
    sf::Sprite               m_groundSprite2; 

    Background               m_background;    
    Player*                  m_player;        
    std::vector<Obstacle>    m_obstacles;     
    ScoreManager             m_scoreManager;  

    int                      m_levelNumber;   
    float                    m_obstacleSpeed; 
    float                    m_spawnInterval; 
    int                      m_scoreTarget;   

    bool                     m_gameOver;      
    bool                     m_won;           
    bool                     m_paused;        

    sf::Clock                m_spawnClock;    
    float                    m_nextSpawn;     

    float                    m_groundSpeed;   
    float                    m_groundX;       
    float                    m_groundX2;      

    bool                     m_useLevel1ManualParallax;
    std::vector<sf::Texture> m_level1Textures;
    std::vector<sf::Texture> m_level1CopyTextures;
    std::vector<sf::Sprite>  m_level1Sprites;
    std::vector<sf::Sprite>  m_level1CopySprites;
    std::vector<float>       m_level1LayerSpeeds;

    bool                     m_useLevel2ManualParallax;
    sf::Texture              m_level2MainBgTexture;
    sf::Texture              m_level2ScrollTexture;
    sf::Sprite               m_level2MainBgSprite;
    sf::Sprite               m_level2ScrollSprite;
    sf::Sprite               m_level2ScrollCopySprite;
    float                    m_level2ScrollSpeed;

    bool                     m_useLevel3ManualParallax;
    std::vector<sf::Texture> m_level3Textures;
    std::vector<sf::Sprite>  m_level3Sprites;
    std::vector<sf::Sprite>  m_level3CopySprites;
    std::vector<float>       m_level3LayerSpeeds;
    sf::Texture              m_level3OverlayTexture;
    sf::Sprite               m_level3OverlaySprite;

    void loadAssets(int levelNumber);
    
    void spawnObstacle();
    
    void checkCollisions();
    
    float getGroundY(int levelNumber) const;
};
