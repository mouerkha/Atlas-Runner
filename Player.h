#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Player
{
public:
    
    Player(const std::string& spritesheetPath, float groundY);

    void update(float deltaTime);

    void jump();

    void setJumpPhysics(float jumpVelocity, float gravity);

    sf::Sprite& getSprite();

    sf::FloatRect getBounds() const;

private:
    sf::Texture  m_texture;          
    sf::Sprite   m_sprite;           

    sf::IntRect  m_frames[2][5];

    int   m_currentFrame;   
    int   m_currentRow;     

    float m_frameTime;      
    float m_frameTimer;     

    float m_velocityY;      
    float m_gravity;        
    float m_jumpVelocity;   
    bool  m_isJumping;      

    float m_groundY;        
    float m_scale;          
};
