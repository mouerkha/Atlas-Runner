
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>   
#include <string>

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

void drawGradient(sf::RenderTexture& rt, sf::Color top, sf::Color bot)
{
    unsigned int W = rt.getSize().x;
    unsigned int H = rt.getSize().y;

    sf::VertexArray quad(sf::Quads, 4);
    quad[0] = sf::Vertex(sf::Vector2f(0.f, 0.f),              top);
    quad[1] = sf::Vertex(sf::Vector2f((float)W, 0.f),         top);
    quad[2] = sf::Vertex(sf::Vector2f((float)W, (float)H),    bot);
    quad[3] = sf::Vertex(sf::Vector2f(0.f, (float)H),         bot);
    rt.draw(quad);
}

void drawMountain(sf::RenderTexture& rt, float baseY, float peakX, float peakY, sf::Color col)
{
    sf::ConvexShape mountain;
    mountain.setPointCount(3);
    mountain.setPoint(0, sf::Vector2f(peakX - 400.f, baseY));
    mountain.setPoint(1, sf::Vector2f(peakX,          peakY));
    mountain.setPoint(2, sf::Vector2f(peakX + 400.f, baseY));
    mountain.setFillColor(col);
    rt.draw(mountain);
}

void drawCloud(sf::RenderTexture& rt, float x, float y, float size, sf::Color col)
{
    for (int i = 0; i < 5; i++)
    {
        sf::CircleShape c(size * (0.6f + 0.1f * i));
        c.setFillColor(col);
        c.setPosition(x + i * size * 0.8f, y - i % 2 * size * 0.3f);
        rt.draw(c);
    }
}

void drawStar(sf::RenderTexture& rt, float x, float y, float r, sf::Color col)
{
    sf::CircleShape star(r);
    star.setFillColor(col);
    star.setPosition(x - r, y - r);
    rt.draw(star);
}

void genMenuBg()
{
    sf::RenderTexture rt;
    rt.create(3000, 900);

    drawGradient(rt, sf::Color(255, 140, 60), sf::Color(80, 30, 100));

    sf::CircleShape sun(90.f);
    sun.setFillColor(sf::Color(255, 220, 80));
    sun.setPosition(1400.f, 200.f);
    rt.draw(sun);

    for (int i = 0; i < 8; i++)
    {
        drawMountain(rt, 750.f, 300.f + i * 380.f, 350.f + (i % 3) * 80.f,
                     sf::Color(60 + i * 5, 30 + i * 3, 80 + i * 4, 200));
    }

    sf::RectangleShape ground(sf::Vector2f(3000.f, 160.f));
    ground.setFillColor(sf::Color(50, 80, 30));
    ground.setPosition(0.f, 740.f);
    rt.draw(ground);

    save(rt, "assets/images/menu_bg.png");
}

void genLevel1Bg1()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    drawGradient(rt, sf::Color(100, 180, 255), sf::Color(200, 230, 255));

    drawCloud(rt, 100.f,  120.f, 40.f, sf::Color(255, 255, 255, 220));
    drawCloud(rt, 500.f,  80.f,  50.f, sf::Color(255, 255, 255, 200));
    drawCloud(rt, 900.f,  150.f, 35.f, sf::Color(255, 255, 255, 210));
    drawCloud(rt, 1200.f, 100.f, 45.f, sf::Color(255, 255, 255, 190));

    save(rt, "assets/images/level1/bg_layer1.png");
}

void genLevel1Bg2()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    rt.clear(sf::Color::Transparent);

    for (int i = 0; i < 5; i++)
        drawMountain(rt, 700.f, 200.f + i * 300.f, 300.f + (i % 2) * 100.f,
                     sf::Color(60, 120, 50, 180));

    save(rt, "assets/images/level1/bg_layer2.png");
}

void genLevel1Bg3()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    rt.clear(sf::Color::Transparent);

    for (int i = 0; i < 12; i++)
    {
        float x = i * 130.f + 20.f;
        float h = 180.f + (i % 3) * 40.f;

        sf::RectangleShape trunk(sf::Vector2f(20.f, 80.f));
        trunk.setFillColor(sf::Color(80, 50, 20, 200));
        trunk.setPosition(x + 30.f, 700.f - h + 80.f);
        rt.draw(trunk);

        sf::ConvexShape tree;
        tree.setPointCount(3);
        tree.setPoint(0, sf::Vector2f(x,         700.f - h + 100.f));
        tree.setPoint(1, sf::Vector2f(x + 40.f,  700.f - h));
        tree.setPoint(2, sf::Vector2f(x + 80.f,  700.f - h + 100.f));
        tree.setFillColor(sf::Color(30, 100, 40, 200));
        rt.draw(tree);
    }

    save(rt, "assets/images/level1/bg_layer3.png");
}

void genLevel1Bg4()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    rt.clear(sf::Color::Transparent);

    for (int i = 0; i < 8; i++)
    {
        float x = i * 200.f;
        sf::CircleShape bush(50.f + (i % 3) * 15.f);
        bush.setFillColor(sf::Color(20, 80, 20, 230));
        bush.setPosition(x, 650.f);
        rt.draw(bush);
    }

    save(rt, "assets/images/level1/bg_layer4.png");
}

void genLevel1Ground()
{
    sf::RenderTexture rt;
    rt.create(1500, 222);  

    sf::RectangleShape grass(sf::Vector2f(1500.f, 30.f));
    grass.setFillColor(sf::Color(60, 150, 40));
    rt.draw(grass);

    sf::RectangleShape dirt(sf::Vector2f(1500.f, 192.f));
    dirt.setFillColor(sf::Color(100, 70, 30));
    dirt.setPosition(0.f, 30.f);
    rt.draw(dirt);

    for (int i = 0; i < 80; i++)
    {
        sf::RectangleShape blade(sf::Vector2f(3.f, 12.f + (i % 4) * 3.f));
        blade.setFillColor(sf::Color(40, 180, 40));
        blade.setPosition(i * 19.f + 5.f, 0.f);
        rt.draw(blade);
    }

    save(rt, "assets/images/level1/ground.png");
}

void genLevel2Bg1()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    drawGradient(rt, sf::Color(255, 160, 50), sf::Color(220, 100, 20));

    sf::CircleShape sun(80.f);
    sun.setFillColor(sf::Color(255, 240, 100));
    sun.setPosition(1300.f, 50.f);
    rt.draw(sun);

    save(rt, "assets/images/level2/bg_layer1.png");
}

void genLevel2Bg2()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    rt.clear(sf::Color::Transparent);

    for (int i = 0; i < 4; i++)
    {
        sf::ConvexShape dune;
        dune.setPointCount(3);
        dune.setPoint(0, sf::Vector2f(i * 400.f,          900.f));
        dune.setPoint(1, sf::Vector2f(i * 400.f + 200.f,  500.f + i * 30.f));
        dune.setPoint(2, sf::Vector2f(i * 400.f + 400.f,  900.f));
        dune.setFillColor(sf::Color(210, 180, 80, 220));
        rt.draw(dune);
    }

    save(rt, "assets/images/level2/bg_layer2.png");
}

void genLevel2Ground()
{
    sf::RenderTexture rt;
    rt.create(1500, 265);  

    drawGradient(rt, sf::Color(200, 170, 70), sf::Color(160, 130, 50));

    for (int i = 0; i < 20; i++)
    {
        sf::CircleShape rock(6.f + i % 4 * 3.f, 6);
        rock.setFillColor(sf::Color(140, 120, 80));
        rock.setPosition(i * 75.f + 10.f, 10.f + (i % 3) * 8.f);
        rt.draw(rock);
    }

    save(rt, "assets/images/level2/ground.png");
}

void genLevel3Bg1()   
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    drawGradient(rt, sf::Color(5, 5, 30), sf::Color(20, 10, 60));

    for (int i = 0; i < 200; i++)
    {
        float x = (i * 137.f + 43.f * i);
        float y = (i * 93.f  + 17.f * i);
        x = fmod(x, 1500.f);
        y = fmod(y, 900.f);
        float r = (i % 3 == 0) ? 2.5f : 1.5f;
        drawStar(rt, x, y, r, sf::Color(255, 255, 220, 200 + (i % 55)));
    }

    sf::CircleShape moon(55.f);
    moon.setFillColor(sf::Color(240, 235, 200));
    moon.setPosition(1350.f, 60.f);
    rt.draw(moon);

    save(rt, "assets/images/level3/bg_layer1.png");
}

void genLevel3BgRock(int layer, sf::Color col, float baseY, const std::string& path)
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    rt.clear(sf::Color::Transparent);

    for (int i = 0; i < 6; i++)
    {
        sf::ConvexShape cliff;
        cliff.setPointCount(5);
        float x = i * 260.f;
        float h = 150.f + layer * 40.f + (i % 3) * 60.f;

        cliff.setPoint(0, sf::Vector2f(x,           900.f));
        cliff.setPoint(1, sf::Vector2f(x,           baseY + (i % 2) * 30.f));
        cliff.setPoint(2, sf::Vector2f(x + 100.f,   baseY - h));
        cliff.setPoint(3, sf::Vector2f(x + 200.f,   baseY + (i % 3) * 20.f));
        cliff.setPoint(4, sf::Vector2f(x + 260.f,   900.f));
        cliff.setFillColor(col);
        rt.draw(cliff);
    }

    save(rt, path);
}

void genLevel3Ground()
{
    sf::RenderTexture rt;
    rt.create(1500, 160);  

    drawGradient(rt, sf::Color(80, 70, 60), sf::Color(50, 45, 40));

    for (int i = 0; i < 15; i++)
    {
        sf::ConvexShape rock;
        rock.setPointCount(3);
        float x = i * 102.f;
        rock.setPoint(0, sf::Vector2f(x,          160.f));
        rock.setPoint(1, sf::Vector2f(x + 25.f,   160.f - 30.f - (i % 3) * 10.f));
        rock.setPoint(2, sf::Vector2f(x + 50.f,   160.f));
        rock.setFillColor(sf::Color(100, 90, 80));
        rt.draw(rock);
    }

    save(rt, "assets/images/level3/ground.png");
}

void drawRunnerFrame(sf::RenderTexture& rt, float offsetX, float offsetY,
                     int pose, bool row2)
{
    float bx = offsetX;
    float by = offsetY;

    sf::Color skin(255, 200, 140);
    sf::Color shirt(30, 80, 180);
    sf::Color pants(50, 50, 50);
    sf::Color shoe(60, 40, 20);
    sf::Color hair(60, 30, 10);

    sf::CircleShape head(45.f);
    head.setFillColor(skin);
    head.setPosition(bx + 90.f, by + 30.f);
    rt.draw(head);

    sf::RectangleShape hairRect(sf::Vector2f(90.f, 20.f));
    hairRect.setFillColor(hair);
    hairRect.setPosition(bx + 90.f, by + 28.f);
    rt.draw(hairRect);

    sf::RectangleShape torso(sf::Vector2f(80.f, 100.f));
    torso.setFillColor(shirt);
    torso.setPosition(bx + 95.f, by + 120.f);
    rt.draw(torso);

    float armAngle = (pose % 2 == 0) ? 30.f : -30.f;

    sf::RectangleShape armL(sf::Vector2f(18.f, 70.f));
    armL.setFillColor(shirt);
    armL.setOrigin(9.f, 0.f);
    armL.setPosition(bx + 95.f, by + 125.f);
    armL.setRotation(row2 ? -armAngle : armAngle);
    rt.draw(armL);

    sf::RectangleShape armR(sf::Vector2f(18.f, 70.f));
    armR.setFillColor(shirt);
    armR.setOrigin(9.f, 0.f);
    armR.setPosition(bx + 175.f, by + 125.f);
    armR.setRotation(row2 ? armAngle : -armAngle);
    rt.draw(armR);

    float legAngle1 = (pose % 2 == 0) ? 20.f : -20.f;
    float legAngle2 = -legAngle1;

    sf::RectangleShape legL(sf::Vector2f(24.f, 90.f));
    legL.setFillColor(pants);
    legL.setOrigin(12.f, 0.f);
    legL.setPosition(bx + 115.f, by + 220.f);
    legL.setRotation(legAngle1 + pose * 5.f);
    rt.draw(legL);

    sf::RectangleShape legR(sf::Vector2f(24.f, 90.f));
    legR.setFillColor(pants);
    legR.setOrigin(12.f, 0.f);
    legR.setPosition(bx + 155.f, by + 220.f);
    legR.setRotation(legAngle2 - pose * 5.f);
    rt.draw(legR);

    sf::RectangleShape shoeL(sf::Vector2f(40.f, 22.f));
    shoeL.setFillColor(shoe);
    shoeL.setPosition(bx + 95.f + legAngle1, by + 305.f);
    rt.draw(shoeL);

    sf::RectangleShape shoeR(sf::Vector2f(40.f, 22.f));
    shoeR.setFillColor(shoe);
    shoeR.setPosition(bx + 138.f - legAngle1, by + 305.f);
    rt.draw(shoeR);
}

void genPlayerSpritesheet(const std::string& path)
{
    
    sf::RenderTexture rt;
    rt.create(1500, 760);
    rt.clear(sf::Color::Transparent);

    for (int row = 0; row < 2; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            float ox = col * 300.f;
            float oy = row * 380.f;
            drawRunnerFrame(rt, ox, oy, col, row == 1);
        }
    }

    save(rt, path);
}

void genObstacle(const std::string& path, sf::Color col1, sf::Color col2,
                 int shape, float w, float h)
{
    sf::RenderTexture rt;
    rt.create((unsigned)w, (unsigned)h);
    rt.clear(sf::Color::Transparent);

    if (shape == 0)
    {
        
        sf::RectangleShape body(sf::Vector2f(w * 0.4f, h * 0.7f));
        body.setFillColor(col1);
        body.setPosition(w * 0.3f, h * 0.3f);
        rt.draw(body);

        sf::RectangleShape arm(sf::Vector2f(w * 0.6f, h * 0.2f));
        arm.setFillColor(col1);
        arm.setPosition(w * 0.2f, h * 0.4f);
        rt.draw(arm);

        sf::CircleShape top(w * 0.2f);
        top.setFillColor(col2);
        top.setPosition(w * 0.3f, h * 0.05f);
        rt.draw(top);
    }
    else if (shape == 1)
    {
        
        sf::ConvexShape rock;
        rock.setPointCount(6);
        rock.setPoint(0, sf::Vector2f(w * 0.3f, 0.f));
        rock.setPoint(1, sf::Vector2f(w * 0.7f, 0.f));
        rock.setPoint(2, sf::Vector2f(w,         h * 0.4f));
        rock.setPoint(3, sf::Vector2f(w * 0.85f, h));
        rock.setPoint(4, sf::Vector2f(w * 0.15f, h));
        rock.setPoint(5, sf::Vector2f(0.f,        h * 0.4f));
        rock.setFillColor(col1);
        rt.draw(rock);

        sf::ConvexShape shine;
        shine.setPointCount(3);
        shine.setPoint(0, sf::Vector2f(w * 0.35f, h * 0.05f));
        shine.setPoint(1, sf::Vector2f(w * 0.55f, h * 0.05f));
        shine.setPoint(2, sf::Vector2f(w * 0.35f, h * 0.3f));
        shine.setFillColor(sf::Color(255, 255, 255, 60));
        rt.draw(shine);
    }
    else if (shape == 2)
    {
        
        sf::ConvexShape stal;
        stal.setPointCount(3);
        stal.setPoint(0, sf::Vector2f(0.f,       0.f));
        stal.setPoint(1, sf::Vector2f(w,         0.f));
        stal.setPoint(2, sf::Vector2f(w * 0.5f, h));
        stal.setFillColor(col1);
        rt.draw(stal);
    }
    else
    {
        
        sf::CircleShape body2(w * 0.4f);
        body2.setFillColor(col1);
        body2.setPosition(w * 0.1f, h * 0.1f);
        rt.draw(body2);

        sf::RectangleShape claw(sf::Vector2f(w * 0.3f, h * 0.15f));
        claw.setFillColor(col2);
        claw.setPosition(w * 0.65f, h * 0.2f);
        rt.draw(claw);

        sf::RectangleShape claw2(sf::Vector2f(w * 0.3f, h * 0.15f));
        claw2.setFillColor(col2);
        claw2.setPosition(w * 0.65f, h * 0.5f);
        rt.draw(claw2);
    }

    save(rt, path);
}

void genGameOverBg()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    drawGradient(rt, sf::Color(60, 0, 0), sf::Color(10, 0, 0));

    for (int i = 0; i < 8; i++)
    {
        sf::RectangleShape line(sf::Vector2f(1500.f, 2.f));
        line.setFillColor(sf::Color(180, 20, 20, 60 + i * 10));
        line.setPosition(0.f, 100.f + i * 100.f);
        rt.draw(line);
    }

    sf::CircleShape circle(300.f);
    circle.setFillColor(sf::Color(120, 0, 0, 80));
    circle.setPosition(450.f, 150.f);
    rt.draw(circle);

    rt.display();
    rt.getTexture().copyToImage().saveToFile("assets/images/gameover_bg.jpg");
    std::cout << "[OK] assets/images/gameover_bg.jpg" << std::endl;
}

void genWinBg()
{
    sf::RenderTexture rt;
    rt.create(1500, 900);
    drawGradient(rt, sf::Color(0, 60, 20), sf::Color(0, 30, 80));

    for (int i = 0; i < 80; i++)
    {
        float x = fmod(i * 193.f + 50.f * i, 1500.f);
        float y = fmod(i * 137.f + 30.f * i, 900.f);
        drawStar(rt, x, y, 3.f, sf::Color(255, 220, 80, 180 + i % 75));
    }

    sf::CircleShape glow(350.f);
    glow.setFillColor(sf::Color(50, 200, 80, 50));
    glow.setPosition(400.f, 100.f);
    rt.draw(glow);

    rt.display();
    rt.getTexture().copyToImage().saveToFile("assets/images/win_bg.jpg");
    std::cout << "[OK] assets/images/win_bg.jpg" << std::endl;
}

void genLogo()
{
    sf::RenderTexture rt;
    rt.create(700, 200);
    rt.clear(sf::Color::Transparent);

    for (int i = 0; i < 10; i++)
    {
        sf::RectangleShape band(sf::Vector2f(700.f, 20.f));
        band.setFillColor(sf::Color(20 + i * 5, 60 + i * 8, 150 + i * 3, 180));
        band.setPosition(0.f, i * 20.f);
        rt.draw(band);
    }

    sf::RectangleShape bar(sf::Vector2f(700.f, 8.f));
    bar.setFillColor(sf::Color(255, 180, 0));
    bar.setPosition(0.f, 192.f);
    rt.draw(bar);

    save(rt, "assets/images/logo.png");
}

int main()
{
    std::cout << "=== Génération des assets d'Atlas Runner ===" << std::endl;

    genMenuBg();
    genLogo();

    genLevel1Bg1();
    genLevel1Bg2();
    genLevel1Bg3();
    genLevel1Bg4();
    genLevel1Ground();

    genPlayerSpritesheet("assets/images/level1/player_spritesheet.png");

    genObstacle("assets/images/level1/obstacle_1.png",
                sf::Color(30, 120, 30), sf::Color(20, 80, 20), 0, 100, 200);
    genObstacle("assets/images/level1/obstacle_2.png",
                sf::Color(100, 70, 30), sf::Color(70, 50, 20), 1, 120, 150);
    genObstacle("assets/images/level1/obstacle_3.png",
                sf::Color(60, 100, 40), sf::Color(40, 70, 25), 0, 80, 230);
    genObstacle("assets/images/level1/obstacle_4.png",
                sf::Color(80, 60, 20), sf::Color(60, 40, 10), 1, 140, 120);

    genLevel2Bg1();
    genLevel2Bg2();
    genLevel2Ground();

    genPlayerSpritesheet("assets/images/level2/player_spritesheet.png");

    genObstacle("assets/images/level2/obstacle_1.png",
                sf::Color(180, 160, 20), sf::Color(140, 120, 10), 0, 90, 210);
    genObstacle("assets/images/level2/obstacle_2.png",
                sf::Color(200, 80, 20),  sf::Color(160, 60, 10),  3, 130, 130);
    genObstacle("assets/images/level2/obstacle_3.png",
                sf::Color(160, 140, 50), sf::Color(130, 110, 30), 1, 110, 160);
    genObstacle("assets/images/level2/obstacle_4.png",
                sf::Color(200, 60, 10),  sf::Color(180, 40, 5),   3, 150, 120);

    genLevel3Bg1();
    genLevel3BgRock(2, sf::Color(60, 55, 70, 220), 700.f, "assets/images/level3/bg_layer2.png");
    genLevel3BgRock(3, sf::Color(80, 70, 85, 200), 650.f, "assets/images/level3/bg_layer3.png");
    genLevel3BgRock(4, sf::Color(100, 90, 95, 200),600.f, "assets/images/level3/bg_layer4.png");
    genLevel3BgRock(5, sf::Color(120, 110,115,220),550.f, "assets/images/level3/bg_layer5.png");
    genLevel3Ground();

    genPlayerSpritesheet("assets/images/level3/player_spritesheet.png");

    genObstacle("assets/images/level3/obstacle_1.png",
                sf::Color(100, 90, 80), sf::Color(80, 70, 60), 2, 80, 250);
    genObstacle("assets/images/level3/obstacle_2.png",
                sf::Color(120, 110, 100), sf::Color(90, 80, 70), 1, 130, 170);
    genObstacle("assets/images/level3/obstacle_3.png",
                sf::Color(90, 80, 75), sf::Color(70, 60, 55), 2, 100, 300);

    genGameOverBg();
    genWinBg();

    std::cout << "\n=== Terminé ! Tous les assets ont été générés. ===" << std::endl;
    std::cout << "Maintenant lancez : .\\programme.exe" << std::endl;

    return 0;
}
