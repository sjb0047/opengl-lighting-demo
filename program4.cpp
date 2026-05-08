/*
------------------------------------------------------------
Programming Assignment 4
Author: Samuel Bazzano
CS 445

Summary:
Uses perspective projection. Renders Utah Teapot with
OpenGL lighting and material properties. The teapot begins
only global ambient lighting visible. The user can toggle diffuse
and specular lighting, move the light source, rotate the teapot,
and adjust the material shininess.

Controls:
d / D          - toggle diffuse lighting
s / S          - toggle specular lighting
+              - increase shininess by 5
-              - decrease shininess by 5
,              - move light in +z by 0.5
.              - move light in -z by 0.5
Up Arrow       - move light up by 0.5
Down Arrow     - move light down by 0.5
Left Arrow     - move light left by 0.5
Right Arrow    - move light right by 0.5
i              - rotate teapot +10 about y
k              - rotate teapot -10 about y
j              - rotate teapot -10 about x
l              - rotate teapot +10 about x
ESC            - exit program

Major Funct:
printInstructions(): prints controls to console
init(): sets lighting, material, depth test, clear color
display(): renders camera, light, and teapot
reshape(): sets perspective projection
keyboard(): handles toggles, z movement, shininess, teapot rotation
specialKeys(): handles arrow-key light movement
------------------------------------------------------------
*/

#include <windows.h>
#include <GL/freeglut.h>
#include <iostream>
#include <cstdlib>

using namespace std;

//Light position
float cgcLightX = 0.0f;
float cgcLightY = 0.0f;
float lightZ = 0.0f;

//Teapot rotation
float rotateX = 0.0f;
float rotateY = 0.0f;

//Material shininess
float cgcShininess = 50.0f;

//Light toggles
bool diffuseOn = false;
bool specularOn = false;

//Window size
int windowWidth = 500;
int windowHeight = 500;

void printInstructions()
{
    cout << "Controls:\n";
    cout << "d / D       - Toggle diffuse lighting\n";
    cout << "s / S       - Toggle specular lighting\n";
    cout << "+           - Increase shininess by 5\n";
    cout << "-           - Decrease shininess by 5\n";
    cout << ",           - Move light in +z by 0.5\n";
    cout << ".           - Move light in -z by 0.5\n";
    cout << "Up Arrow    - Move light up by 0.5\n";
    cout << "Down Arrow  - Move light down by 0.5\n";
    cout << "Left Arrow  - Move light left by 0.5\n";
    cout << "Right Arrow - Move light right by 0.5\n";
    cout << "i           - Rotate teapot +10 degrees about y-axis\n";
    cout << "k           - Rotate teapot -10 degrees about y-axis\n";
    cout << "j           - Rotate teapot -10 degrees about x-axis\n";
    cout << "l           - Rotate teapot +10 degrees about x-axis\n";
    cout << "ESC         - Exit program\n\n";
}

void init()
{
    //white background
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    //depth testing
    glEnable(GL_DEPTH_TEST);

    //lighting
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);

    //specular highlights
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    //global ambient light = (0.2, 0.2, 0.2)
    GLfloat globalAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    GLfloat zeroLight[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, zeroLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, zeroLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, zeroLight);

    //initial light position at origin
    GLfloat lightPos[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    //teapot
    GLfloat matAmbient[] = { 0.9f, 0.2f, 0.2f, 1.0f };
    GLfloat matDiffuse[] = { 0.9f, 0.2f, 0.2f, 1.0f };
    GLfloat matSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    //face-orientation issues
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmbient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpecular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, cgcShininess);

    glDisable(GL_CULL_FACE);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0.0, 1.0, 3.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0);

    //update light position after camera transform
    GLfloat lightPos[] = { cgcLightX, cgcLightY, lightZ, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    //set light components based on toggle
    GLfloat whiteLight[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat zeroLight[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseOn ? whiteLight : zeroLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specularOn ? whiteLight : zeroLight);

    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, cgcShininess);

    //rotate teapot
    glRotatef(rotateX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotateY, 0.0f, 1.0f, 0.0f);

    glutSolidTeapot(1.0);

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;

    windowWidth = w;
    windowHeight = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)w / (double)h, 1.0, 20.0);

    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'd':
    case 'D':
        diffuseOn = !diffuseOn;
        cout << "Diffuse: " << (diffuseOn ? "ON" : "OFF") << endl;
        break;

    case 's':
    case 'S':
        specularOn = !specularOn;
        cout << "Specular: " << (specularOn ? "ON" : "OFF") << endl;
        break;

    case '+':
    case '=':  
        cgcShininess += 5.0f;
        if (cgcShininess > 128.0f)
            cgcShininess = 128.0f;
        cout << "Shininess: " << cgcShininess << endl;
        break;

    case '-':
    case '_':
        cgcShininess -= 5.0f;
        if (cgcShininess < 0.0f)
            cgcShininess = 0.0f;
        cout << "Shininess: " << cgcShininess << endl;
        break;

    case ',':
        lightZ += 0.5f;
        cout << "Light Z: " << lightZ << endl;
        break;

    case '.':
        lightZ -= 0.5f;
        cout << "Light Z: " << lightZ << endl;
        break;

    case 'i':
    case 'I':
        rotateY += 10.0f;
        cout << "Rotate Y: " << rotateY << endl;
        break;

    case 'k':
    case 'K':
        rotateY -= 10.0f;
        cout << "Rotate Y: " << rotateY << endl;
        break;

    case 'j':
    case 'J':
        rotateX -= 10.0f;
        cout << "Rotate X: " << rotateX << endl;
        break;

    case 'l':
    case 'L':
        rotateX += 10.0f;
        cout << "Rotate X: " << rotateX << endl;
        break;

    case 27: // ESC
        exit(0);
        break;
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_UP:
        cgcLightY += 0.5f;
        cout << "Light Y: " << cgcLightY << endl;
        break;

    case GLUT_KEY_DOWN:
        cgcLightY -= 0.5f;
        cout << "Light Y: " << cgcLightY << endl;
        break;

    case GLUT_KEY_LEFT:
        cgcLightX -= 0.5f;
        cout << "Light X: " << cgcLightX << endl;
        break;

    case GLUT_KEY_RIGHT:
        cgcLightX += 0.5f;
        cout << "Light X: " << cgcLightX << endl;
        break;
    }

    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    printInstructions();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Programming Assignment 4 - Lighting");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    glutMainLoop();
    return 0;
}