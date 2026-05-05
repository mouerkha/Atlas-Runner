
#include "Background.h"

Background::Background()
{
}

void Background::addLayer(sf::Texture& texture, float speed, bool scrollVertical)
{
    Layer layer;

    layer.original.setTexture(texture);

    layer.copy.setTexture(texture);

    sf::Vector2u texSize = texture.getSize();

    if (!scrollVertical)
    {
        layer.copy.setPosition(static_cast<float>(texSize.x), 0.f);
    }
    else
    {
        layer.copy.setPosition(0.f, -static_cast<float>(texSize.y));
    }

    layer.speed    = speed;
    layer.vertical = scrollVertical;

    m_layers.push_back(layer);
}

void Background::update(float deltaTime)
{
    for (auto& layer : m_layers)
    {
        if (!layer.vertical)
        {
            layer.original.move(-layer.speed * deltaTime, 0.f);
            layer.copy.move(-layer.speed * deltaTime, 0.f);

            float texWidth = static_cast<float>(layer.original.getTexture()->getSize().x);

            if (layer.original.getPosition().x + texWidth <= 0.f)
            {
                float newX = layer.copy.getPosition().x + texWidth;
                layer.original.setPosition(newX, 0.f);
            }

            if (layer.copy.getPosition().x + texWidth <= 0.f)
            {
                float newX = layer.original.getPosition().x + texWidth;
                layer.copy.setPosition(newX, 0.f);
            }
        }
        else
        {
            layer.original.move(0.f, layer.speed * deltaTime);
            layer.copy.move(0.f, layer.speed * deltaTime);

            float texHeight = static_cast<float>(layer.original.getTexture()->getSize().y);

            if (layer.original.getPosition().y >= texHeight)
            {
                float newY = layer.copy.getPosition().y - texHeight;
                layer.original.setPosition(0.f, newY);
            }

            if (layer.copy.getPosition().y >= texHeight)
            {
                float newY = layer.original.getPosition().y - texHeight;
                layer.copy.setPosition(0.f, newY);
            }
        }
    }
}

void Background::draw(sf::RenderWindow& window)
{
    drawRange(window, 0, m_layers.size());
}

void Background::drawRange(sf::RenderWindow& window, std::size_t startIdx, std::size_t endExclusive)
{
    if (startIdx >= m_layers.size()) return;
    if (endExclusive > m_layers.size()) endExclusive = m_layers.size();
    if (startIdx >= endExclusive) return;

    for (std::size_t i = startIdx; i < endExclusive; ++i)
    {
        window.draw(m_layers[i].original);
        window.draw(m_layers[i].copy);
    }
}
