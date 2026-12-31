#include "../include/math3d.h"
#include <math.h>

void m3dGetPlaneEquation(M3DVector4f planeEq, const M3DVector3f p1, const M3DVector3f p2, const M3DVector3f p3)
{
    // two vectors on the plane
    float v1[3] = { p1[0] - p3[0], p1[1] - p3[1], p1[2] - p3[2] };
    float v2[3] = { p2[0] - p3[0], p2[1] - p3[1], p2[2] - p3[2] };

    // their cross product is the normal (A, B, C)
    planeEq[0] = v1[1] * v2[2] - v1[2] * v2[1];
    planeEq[1] = v1[2] * v2[0] - v1[0] * v2[2];
    planeEq[2] = v1[0] * v2[1] - v1[1] * v2[0];

    float len = sqrtf(planeEq[0] * planeEq[0] + planeEq[1] * planeEq[1] + planeEq[2] * planeEq[2]);
    if (len > 0.0f) { planeEq[0] /= len; planeEq[1] /= len; planeEq[2] /= len; }

    // D: the plane goes through p3
    planeEq[3] = -(planeEq[0] * p3[0] + planeEq[1] * p3[1] + planeEq[2] * p3[2]);
}

void m3dMakePlanarShadowMatrix(M3DMatrix44f shadowMat, const M3DVector4f planeEq, const M3DVector4f lightPos)
{
    // M = dot * I - light * plane   (dot = plane . light)
    float dot = planeEq[0] * lightPos[0] + planeEq[1] * lightPos[1] + planeEq[2] * lightPos[2] + planeEq[3] * lightPos[3];
    for (int col = 0; col < 4; col++)
        for (int row = 0; row < 4; row++)
            shadowMat[col * 4 + row] = (row == col ? dot : 0.0f) - lightPos[row] * planeEq[col];
}
