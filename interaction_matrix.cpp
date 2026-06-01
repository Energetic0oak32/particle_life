#include "interaction_matrix.hpp"

InteractionMatrix::InteractionMatrix(int size)
{
    for(int i = 0; i < size; i++)
    {
        m_matrix.push_back(vector<float>());
        
        for(int j = 0; j < size; j++)
        {
            m_matrix.at(i).push_back(0.0f);
        }
    }
}

float InteractionMatrix::GetForce(int typeA, int typeB)
{
    return m_matrix.at(typeA - 1).at(typeB - 1); //atracao de A pra B
}

void InteractionMatrix::SetForce(int typeA, int typeB, float value)
{
    m_matrix.at(typeA - 1).at(typeB - 1) = value;
}

void InteractionMatrix::SetRandomForce()
{
    for(int i = 0; i < m_matrix.size(); i++)
    {
        for(int j = 0; j < m_matrix.size(); j++)
        {
            m_matrix.at(i).at(j) = GetRandomValue(-100, 100) / 100.0f;  
        }
    }
}

void InteractionMatrix::ViewMatrix()
{
    int posX = 0;
    int posY = 0;
    int cellSize = 10;

    for(int i = 0; i < m_matrix.size(); i++)
    {
        posY += cellSize;
        posX = 0;

        for(int j = 0; j < m_matrix.size(); j++)
        {
            int R = (int)(((1 - m_matrix.at(i).at(j)) / 2) * 255);
            int G = (int)((m_matrix.at(i).at(j) + 1) * 127.5f);
            DrawRectangle(posX, posY, cellSize, cellSize, Color{R, G, 0, 255});
            posX += cellSize;
        }
    }
}