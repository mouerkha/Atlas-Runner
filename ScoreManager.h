#pragma once

#include <string>

class ScoreManager
{
public:
    
    ScoreManager(const std::string& saveFile);

    void update(float obstacleSpeed, float deltaTime);

    void reset();

    void save();

    void load();

    int getScore() const;

    int getHighScore() const;

private:
    int         m_score;          
    int         m_highScore;      
    float       m_multiplier;     
    std::string m_saveFile;       

    float       m_tickTimer;      
};
