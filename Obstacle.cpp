






static const float OBSTACLE_SCALE_X = 0.58f;
static const float OBSTACLE_SCALE_Y = 0.50f;

#include "Obstacle.h"






Obstacle::Obstacle(sf::Texture& texture, sf::Vector2f startPos, float speed)
    : m_speed(speed)
{
    
    m_sprite.setTexture(texture);

    
    m_sprite.setScale(OBSTACLE_SCALE_X, OBSTACLE_SCALE_Y);

    
    m_sprite.setPosition(startPos);
}






void Obstacle::move(float deltaTime)
{
    
    m_sprite.move(-m_speed * deltaTime, 0.f);
}





sf::Sprite& Obstacle::getSprite()
{
    return m_sprite;
}





sf::FloatRect Obstacle::getBounds() const
{
    return m_sprite.getGlobalBounds();
}






bool Obstacle::isOffScreen() const
{
    sf::FloatRect bounds = m_sprite.getGlobalBounds();
    
    return (bounds.left + bounds.width) < 0.f;
}
