
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void save(sf::RenderTexture& rt, const std::string& path)
{
    rt.display();
    if (rt.getTexture().copyToImage().saveToFile(path))
        std::cout << "[OK] " << path << std::endl;
    else
        std::cerr << "[ERREUR] " << path << std::endl;
}

void drawFrame(sf::RenderTexture& rt, float ox, float oy, int pose, int row,
               sf::Color shirtC, sf::Color pantsC, sf::Color skinC, sf::Color hairC)
{
    float bx = ox + 20.f;
    float by = oy + 20.f;

    sf::Color shoe(40, 30, 20);
    sf::Color outline(0, 0, 0);

    float legSwing  = (pose % 2 == 0) ? 18.f : -18.f;
    float armSwing  = -legSwing;
    float bodyBob   = (pose % 2 == 0) ? 0.f : 4.f; 

    sf::CircleShape shadow(28.f, 16);
    shadow.setFillColor(sf::Color(0, 0, 0, 40));
    shadow.setScale(1.f, 0.3f);
    shadow.setPosition(bx + 50.f, by + 290.f + bodyBob);
    rt.draw(shadow);

    sf::RectangleShape legBack(sf::Vector2f(22.f, 95.f));
    legBack.setFillColor(pantsC);
    legBack.setOrigin(11.f, 0.f);
    legBack.setPosition(bx + 120.f, by + 185.f + bodyBob);
    legBack.setRotation(-legSwing * 1.2f);
    rt.draw(legBack);

    sf::RectangleShape shoeBack(sf::Vector2f(38.f, 18.f));
    shoeBack.setFillColor(shoe);
    shoeBack.setPosition(bx + 95.f + legSwing, by + 268.f + bodyBob);
    rt.draw(shoeBack);

    sf::RectangleShape torso(sf::Vector2f(74.f, 88.f));
    torso.setFillColor(shirtC);
    torso.setPosition(bx + 83.f, by + 100.f + bodyBob);
    rt.draw(torso);

    sf::RectangleShape stripe(sf::Vector2f(10.f, 88.f));
    stripe.setFillColor(sf::Color(shirtC.r + 30 > 255 ? 255 : shirtC.r + 30,
                                   shirtC.g > 30 ? shirtC.g - 30 : 0,
                                   shirtC.b > 30 ? shirtC.b - 30 : 0));
    stripe.setPosition(bx + 112.f, by + 100.f + bodyBob);
    rt.draw(stripe);

    sf::RectangleShape armBack(sf::Vector2f(15.f, 60.f));
    armBack.setFillColor(shirtC);
    armBack.setOrigin(7.f, 0.f);
    armBack.setPosition(bx + 83.f, by + 107.f + bodyBob);
    armBack.setRotation(armSwing * 0.8f);
    rt.draw(armBack);

    sf::CircleShape handBack(10.f);
    handBack.setFillColor(skinC);
    handBack.setPosition(bx + 70.f - armSwing * 0.4f, by + 158.f + bodyBob);
    rt.draw(handBack);

    sf::RectangleShape neck(sf::Vector2f(20.f, 22.f));
    neck.setFillColor(skinC);
    neck.setPosition(bx + 110.f, by + 78.f + bodyBob);
    rt.draw(neck);

    sf::CircleShape head(42.f);
    head.setFillColor(skinC);
    head.setPosition(bx + 78.f, by + 22.f + bodyBob);
    rt.draw(head);

    sf::RectangleShape hair1(sf::Vector2f(84.f, 22.f));
    hair1.setFillColor(hairC);
    hair1.setPosition(bx + 78.f, by + 20.f + bodyBob);
    rt.draw(hair1);

    sf::ConvexShape visor;
    visor.setPointCount(4);
    visor.setPoint(0, sf::Vector2f(bx + 78.f,  by + 40.f + bodyBob));
    visor.setPoint(1, sf::Vector2f(bx + 162.f, by + 40.f + bodyBob));
    visor.setPoint(2, sf::Vector2f(bx + 158.f, by + 52.f + bodyBob));
    visor.setPoint(3, sf::Vector2f(bx + 80.f,  by + 52.f + bodyBob));
    visor.setFillColor(sf::Color(hairC.r/2, hairC.g/2, hairC.b/2, 200));
    rt.draw(visor);

    sf::CircleShape eye(5.f);
    eye.setFillColor(sf::Color(30, 30, 30));
    eye.setPosition(bx + 140.f, by + 46.f + bodyBob);
    rt.draw(eye);

    sf::RectangleShape armFront(sf::Vector2f(15.f, 62.f));
    armFront.setFillColor(shirtC);
    armFront.setOrigin(7.f, 0.f);
    armFront.setPosition(bx + 157.f, by + 107.f + bodyBob);
    armFront.setRotation(-armSwing * 0.8f);
    rt.draw(armFront);

    sf::CircleShape handFront(10.f);
    handFront.setFillColor(skinC);
    handFront.setPosition(bx + 150.f + armSwing * 0.4f, by + 158.f + bodyBob);
    rt.draw(handFront);

    sf::RectangleShape legFront(sf::Vector2f(22.f, 95.f));
    legFront.setFillColor(pantsC);
    legFront.setOrigin(11.f, 0.f);
    legFront.setPosition(bx + 120.f, by + 185.f + bodyBob);
    legFront.setRotation(legSwing * 1.2f);
    rt.draw(legFront);

    sf::RectangleShape shoeFront(sf::Vector2f(42.f, 20.f));
    shoeFront.setFillColor(shoe);
    shoeFront.setPosition(bx + 108.f - legSwing * 0.5f, by + 270.f + bodyBob);
    rt.draw(shoeFront);

    sf::RectangleShape lace(sf::Vector2f(42.f, 4.f));
    lace.setFillColor(sf::Color(220, 220, 220));
    lace.setPosition(bx + 108.f - legSwing * 0.5f, by + 272.f + bodyBob);
    rt.draw(lace);
}

void genSpritesheetForLevel(const std::string& path,
                             sf::Color shirtC, sf::Color pantsC,
                             sf::Color skinC,  sf::Color hairC)
{
    
    const int FW = 240;
    const int FH = 380;
    const int COLS = 5;
    const int ROWS = 2;

    sf::RenderTexture rt;
    rt.create(FW * COLS, FH * ROWS);
    rt.clear(sf::Color::Transparent);

    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            float ox = col * FW;
            float oy = row * FH;
            drawFrame(rt, ox, oy, col, row, shirtC, pantsC, skinC, hairC);
        }
    }

    save(rt, path);
}

int main()
{
    std::cout << "=== Generation des personnages Atlas Runner ===" << std::endl;

    genSpritesheetForLevel(
        "assets/images/level1/player_spritesheet.png",
        sf::Color(30, 80, 180),    
        sf::Color(40, 40, 40),     
        sf::Color(220, 170, 110),  
        sf::Color(50, 30, 10)      
    );

    genSpritesheetForLevel(
        "assets/images/level2/player_spritesheet.png",
        sf::Color(200, 160, 80),   
        sf::Color(130, 80, 30),    
        sf::Color(210, 160, 100),  
        sf::Color(80, 50, 20)      
    );

    genSpritesheetForLevel(
        "assets/images/level3/player_spritesheet.png",
        sf::Color(180, 20, 20),    
        sf::Color(20, 20, 20),     
        sf::Color(240, 200, 160),  
        sf::Color(30, 30, 30)      
    );

    std::cout << "=== Personnages generes ! ===" << std::endl;
    return 0;
}
