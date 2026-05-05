#pragma once

#include <SFML/Graphics.hpp>
#include <cstddef>
#include <vector>

class Background
{
public:
    
    struct Layer
    {
        sf::Sprite original;     
        sf::Sprite copy;         
        float      speed;        
        bool       vertical;     
    };

    Background();

    void addLayer(sf::Texture& texture, float speed, bool scrollVertical = false);

    void update(float deltaTime);

    void draw(sf::RenderWindow& window);

    void drawRange(sf::RenderWindow& window, std::size_t startIdx, std::size_t endExclusive);

private:
    std::vector<Layer> m_layers; 
};
