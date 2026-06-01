#ifndef INTERACTION_MATRIX_HPP
#define INTERACTION_MATRIX_HPP

#include <raylib.h>
#include <vector>

using namespace std;

class InteractionMatrix
{
    private:
        vector<vector<float>> m_matrix;

    public:
        InteractionMatrix(int size);

        float GetForce(int typeA, int typeB);
        void SetForce(int typeA, int typeB, float value);

        void SetRandomForce();
        void ViewMatrix();
};

#endif