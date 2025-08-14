#include <GL/freeglut.h>
#include <cmath>

GLfloat triangle[3][3] = {
    {0.0f, 0.5f, 1.0f},
    {-0.5f, -0.5f, 1.0f},
    {0.5f, -0.5f, 1.0f}
};

GLfloat transform[3][3] = {
    {1, 0, 0},
    {0, 1, 0},
    {0, 0, 1}
};

void multiplyMatrix(GLfloat a[3][3], GLfloat b[3][3], GLfloat result[3][3]) {
    GLfloat temp[3][3] = {0};
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            for(int k=0;k<3;k++){
                temp[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            result[i][j] = temp[i][j];
}

void transformPoint(GLfloat in[3], GLfloat out[3]) {
    for (int i = 0; i < 3; i++) {
        out[i] = in[0] * transform[0][i] +
                 in[1] * transform[1][i] +
                 in[2] * transform[2][i];
    }
}

void drawString(const char* str, float x, float y) {
    glColor3f(0,0,0); 
    glRasterPos2f(x, y);
    while(*str)
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *str++);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
        drawString("Controls: w/s/a/d = Translate | r = Rotate | e = Scale", -1.9f, 1.7f);
    drawString("f = FlipX | g = FlipY | h = Shear | ESC = Exit", -1.9f, 1.55f);

    GLfloat p0[3] = {triangle[0][0], triangle[0][1], 1};
    GLfloat p1[3] = {triangle[1][0], triangle[1][1], 1};
    GLfloat p2[3] = {triangle[2][0], triangle[2][1], 1};

    GLfloat r0[3], r1[3], r2[3];
    transformPoint(p0, r0);
    transformPoint(p1, r1);
    transformPoint(p2, r2);

    glBegin(GL_TRIANGLES);
        glColor3f(1,0,0);
        glVertex2f(r0[0], r0[1]);
        glColor3f(0,1,0);
        glVertex2f(r1[0], r1[1]);
        glColor3f(0,0,1);
        glVertex2f(r2[0], r2[1]);
    glEnd();

    glFlush();
}

void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 'w': { // translate up
            GLfloat T[3][3] = {{1,0,0},{0,1,0},{0,0.1,1}};
            multiplyMatrix(transform, T, transform);
            break;
        }
        case 's': { // translate down
            GLfloat T[3][3] = {{1,0,0},{0,1,0},{0,-0.1,1}};
            multiplyMatrix(transform, T, transform);
            break;
        }
        case 'a': { // translate left
            GLfloat T[3][3] = {{1,0,0},
                               {0,1,0},
                               {-0.1,0,1}};
            multiplyMatrix(transform, T, transform);
            break;
        }
        case 'd': { // translate right
            GLfloat T[3][3] = {{1,0,0},
                               {0,1,0},
                               {0.1,0,1}};
            multiplyMatrix(transform, T, transform);
            break;
        }

        case '+': {
            GLfloat S[3][3] = {{1.1,0,0},{0,1.1,0},{0,0,1}};
            multiplyMatrix(transform, S, transform);
            break;
        }
        case '-': { // scale down
            GLfloat S[3][3] = {{0.9,0,0},{0,0.9,0},{0,0,1}};
            multiplyMatrix(transform, S, transform);
            break;
        }
        case 'r': { // rotate
            float angle = M_PI / 18; // 10 degrees
            GLfloat R[3][3] = {{cos(angle), -sin(angle), 0},
                               {sin(angle),  cos(angle), 0},
                               {0,0,1}};
            multiplyMatrix(transform, R, transform);
            break;
        }
        case 'f': { // reflect X
            GLfloat FX[3][3] = {{1,0,0},{0,-1,0},{0,0,1}};
            multiplyMatrix(transform, FX, transform);
            break;
        }
        case 'g': { // reflect Y
            GLfloat FY[3][3] = {{-1,0,0},{0,1,0},{0,0,1}};
            multiplyMatrix(transform, FY, transform);
            break;
        }
        case 'h': { // shear
            GLfloat H[3][3] = {{1,0.2,0},{0,1,0},{0,0,1}};
            multiplyMatrix(transform, H, transform);
            break;
        }
        case 'z': { // reset
            GLfloat I[3][3] = {{1,0,0},{0,1,0},{0,0,1}};
            for(int i=0;i<3;i++)
                for(int j=0;j<3;j++)
                    transform[i][j] = I[i][j];
            break;
        }
        case 27: // ESC
            exit(0);
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("2D Transformations - FreeGLUT (C++)");
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-2, 2, -2, 2, -1, 1);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}