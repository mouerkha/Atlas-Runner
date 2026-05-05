
#include "ScoreManager.h"
#include <fstream>   
#include <iostream>  

ScoreManager::ScoreManager(const std::string& saveFile)
    : m_score(0),
      m_highScore(0),
      m_multiplier(0.01f),
      m_saveFile(saveFile),
      m_tickTimer(0.f)
{
    
    load();
}

void ScoreManager::update(float obstacleSpeed, float deltaTime)
{
    
    const float tick = 0.07f;
    m_tickTimer += deltaTime;

    while (m_tickTimer >= tick)
    {
        m_tickTimer -= tick;
        m_score += static_cast<int>(obstacleSpeed * m_multiplier);
        m_multiplier += 0.00001f;

        if (m_score > m_highScore)
        {
            m_highScore = m_score;
        }
    }
}

void ScoreManager::reset()
{
    m_score      = 0;
    m_multiplier = 0.01f;
    m_tickTimer  = 0.f;
}

void ScoreManager::save()
{
    std::ofstream file(m_saveFile);

    if (!file.is_open())
    {
        std::cerr << "[Erreur] Impossible d'ouvrir le fichier de sauvegarde : " << m_saveFile << std::endl;
        return;
    }

    file << m_highScore;
    file.close();
}

void ScoreManager::load()
{
    std::ifstream file(m_saveFile);

    if (!file.is_open())
    {
        
        m_highScore = 0;
        return;
    }

    file >> m_highScore;
    file.close();
}

int ScoreManager::getScore() const
{
    return m_score;
}

int ScoreManager::getHighScore() const
{
    return m_highScore;
}
