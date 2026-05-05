#include "Player.h"
#include <iostream>  




Player::Player(const std::string& spritesheetPath, float groundY)
    : m_currentFrame(0),      
      m_currentRow(0),        
      m_frameTime(0.07f),     
      m_frameTimer(0.f),      
      m_velocityY(0.f),       
      m_gravity(1000.f),      
      m_jumpVelocity(-650.f), 
      m_isJumping(false),     
      m_groundY(groundY),     
      m_scale(0.35f)          
{
    
    if (!m_texture.loadFromFile(spritesheetPath))
    {
        
        std::cerr << "[Erreur] Impossible de charger : " << spritesheetPath << std::endl;
    }

    
    m_sprite.setTexture(m_texture);

    
    
    if (m_texture.getSize().x >= 1434 && m_texture.getSize().y >= 719)
    {
        m_frames[0][0] = sf::IntRect(47,   50, 227, 333);
        m_frames[0][1] = sf::IntRect(297,  78, 233, 333);
        m_frames[0][2] = sf::IntRect(566,  98, 240, 333);
        m_frames[0][3] = sf::IntRect(862,  81, 227, 333);
        m_frames[0][4] = sf::IntRect(1147, 96, 287, 284);

        m_frames[1][0] = sf::IntRect(47,   421, 204, 298);
        m_frames[1][1] = sf::IntRect(297,  423, 233, 298);
        m_frames[1][2] = sf::IntRect(566,  437, 240, 298);
        m_frames[1][3] = sf::IntRect(862,  428, 213, 298);
        m_frames[1][4] = sf::IntRect(1147, 422, 206, 298);
    }
    else
    {
        
        const int cols = 5;
        const int rows = 2;
        const int frameW = static_cast<int>(m_texture.getSize().x / cols);
        const int frameH = static_cast<int>(m_texture.getSize().y / rows);
        for (int row = 0; row < rows; ++row)
        {
            for (int col = 0; col < cols; ++col)
            {
                m_frames[row][col] = sf::IntRect(col * frameW, row * frameH, frameW, frameH);
            }
        }
    }

    
    m_sprite.setTextureRect(m_frames[0][0]);

    
    m_sprite.setScale(m_scale, m_scale);

    
    
    
    m_sprite.setPosition(300.f, m_groundY);
}








void Player::update(float deltaTime)
{
    
    m_frameTimer += deltaTime;

    if (m_frameTimer >= m_frameTime)
    {
        
        m_frameTimer = 0.f;

        
        m_currentFrame = (m_currentFrame + 1) % 5;

        
        if (m_currentFrame == 0)
        {
            m_currentRow = (m_currentRow + 1) % 2;
        }

        
        m_sprite.setTextureRect(m_frames[m_currentRow][m_currentFrame]);
    }

    
    if (m_isJumping)
    {
        
        m_velocityY += m_gravity * deltaTime;

        
        m_sprite.move(0.f, m_velocityY * deltaTime);

        
        if (m_sprite.getPosition().y >= m_groundY)
        {
            
            m_sprite.setPosition(m_sprite.getPosition().x, m_groundY);

            
            m_velocityY = 0.f;
            m_isJumping = false;
        }
    }
}






void Player::jump()
{
    if (!m_isJumping)
    {
        
        m_velocityY = m_jumpVelocity;
        m_isJumping = true;
    }
}






void Player::setJumpPhysics(float jumpVelocity, float gravity)
{
    m_jumpVelocity = jumpVelocity;
    m_gravity = gravity;
}





sf::Sprite& Player::getSprite()
{
    return m_sprite;
}






sf::FloatRect Player::getBounds() const
{
    return m_sprite.getGlobalBounds();
}
