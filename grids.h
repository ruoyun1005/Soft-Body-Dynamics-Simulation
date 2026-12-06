#pragma once
#include<iostream>

#include <OpenGL/glu.h> //for mac
#include <GLFW/glfw3.h>

using namespace std;

void DrawGrid(float floor_y, int size = 10)
{
    // 地板格線：XZ 平面，y 固定在 floor_y
    glBegin(GL_LINES);
    glColor3f(0.3, 0.3, 0.3);
    for (int i = -size; i <= size; i++) {
        // 平行 z 軸的線（x 固定）
        glVertex3f(i, floor_y, -size);
        glVertex3f(i, floor_y,  size);
        // 平行 x 軸的線（z 固定）
        glVertex3f(-size, floor_y, i);
        glVertex3f( size, floor_y, i);
    }
    glEnd();
}