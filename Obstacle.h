#pragma once

#include <SFML/Graphics.hpp>

class Obstacle
{
public:
    
    Obstacle(sf::Texture& texture, sf::Vector2f startPos, float speed);

    void move(float deltaTime);

    sf::Sprite& getSprite();

    sf::FloatRect getBounds() const;

    bool isOffScreen() const;

private:
    sf::Sprite m_sprite;   
    float      m_speed;    
};
