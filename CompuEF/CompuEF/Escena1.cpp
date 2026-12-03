#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "Texturas/RgbImage.h"

using namespace std;

#define PI 3.14159265
#define T_PLANETA 0
#define T_LEJANO 1
#define T_SOL 2

GLuint texturas[3];
GLUquadric* quad;
GLUquadric* quadTex;

// Camara fija
float camaraY = 12;
float radio = 90;
float angulo = 0;
float centroY = 10;

float solX = -150;
float solY = 45;
float solZ = 220;

float tiempo = 0;
float giroPlaneta = 0;
float alfa = 0;

void loadTexturesFromFile(const char* filename, int index) {
	RgbImage theTextMap(filename);
	glGenTextures(1, &texturas[index]);
	glBindTexture(GL_TEXTURE_2D, texturas[index]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, theTextMap.GetNumCols(), theTextMap.GetNumRows(),
		GL_RGB, GL_UNSIGNED_BYTE, theTextMap.ImageData());
}

void cargarImagenes() {
	loadTexturesFromFile("Texturas/planeta.bmp", T_PLANETA);
	loadTexturesFromFile("Texturas/planetaLejano.bmp", T_LEJANO);
	loadTexturesFromFile("Texturas/sol.bmp", T_SOL);
}
// Esfera textura
void esferaTex(double r, int pasos, int lados) {
	glPushMatrix();
	glRotated(180, 0, 1, 1);
	gluSphere(quadTex, r, lados, pasos);
	glPopMatrix();
}

void estrellas() {
	glDisable(GL_LIGHTING);
	int total = 600;
	for (int i = 0; i < total; i++) {
		double t = i * 2.399963;
		double y = 1 - 2.0 * (i + 0.5) / total;
		double rr = sqrt(1 - y * y);
		double tam = 0.45 + 0.9 * fabs(sin(i * 12.9898));
		int brillo = 170 + (int)(85 * fabs(sin(i * 78.233)));
		int azul = brillo - (int)(40 * fabs(sin(i * 4.1414)));
		int rojo = brillo - (int)(25 * fabs(cos(i * 2.7183)));
		glColor3ub(rojo, brillo, azul);
		glPushMatrix();
		glTranslated(cos(t) * rr * 320, y * 320, sin(t) * rr * 320);
		glutSolidSphere(tam, 6, 6);
		glPopMatrix();
	}
	glEnable(GL_LIGHTING);
}
void inicio2D() {
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, 1, 0, 1);
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();
	glDisable(GL_LIGHTING);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_FOG);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void fin2D() {
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}

void fundido(float alfa) {
	if (alfa <= 0.001f) return;
	inicio2D();
	glColor4f(0, 0, 0, alfa);
	glBegin(GL_QUADS);
	glVertex2f(0, 0);
	glVertex2f(1, 0);
	glVertex2f(1, 1);
	glVertex2f(0, 1);
	glEnd();
	fin2D();
}

void planeta() {
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturas[T_PLANETA]);
	glColor3ub(255, 255, 255);
	glPushMatrix();
	glTranslated(0, 10, 0);
	glRotated(-20 + giroPlaneta, 0, 1, 0);
	esferaTex(28, 60, 90);
	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}
void planetaLejano() {
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturas[T_LEJANO]);
	glColor3ub(255, 255, 255);
	glPushMatrix();
	glTranslated(-95, 38, -190);
	glRotated(20, 0, 0, 1);
	esferaTex(9, 40, 60);
	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}

void sol() {
	glDisable(GL_LIGHTING);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturas[T_SOL]);
	glColor3ub(255, 255, 255);
	glPushMatrix();
	glTranslated(solX, solY, solZ);
	esferaTex(14, 40, 60);
	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_LIGHTING);
}

void iniciarVentana(int w, int h) {
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60, (float)w / (float)h, 1, 1000);
}
void inicializarLuces() {
	GLfloat ambiente[] = { 0.04f, 0.04f, 0.05f, 1 };
	GLfloat difusa[] = { 1.0f, 0.95f, 0.85f, 1 };
	GLfloat especular[] = { 0.1f, 0.1f, 0.1f, 1 };
	GLfloat reflejo[] = { 0, 0, 0, 1 };

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glDisable(GL_LIGHT1);
	glDisable(GL_LIGHT2);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	glDisable(GL_NORMALIZE);
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente);
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
	glLightfv(GL_LIGHT0, GL_SPECULAR, especular);
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
	glMaterialfv(GL_FRONT, GL_SPECULAR, reflejo);
	glMateriali(GL_FRONT, GL_SHININESS, 128);
}

// Estrellas fugaces
void fugaces() {
	double inicioX[] = { -170, -150, -190, -160, -175 };
	double inicioY[] = { 120, 90, 60, 140, 100 };
	glDisable(GL_LIGHTING);
	for (int i = 0; i < 5; i++) {
		double p = fmod(tiempo * 0.12 + i * 0.21, 1.0);
		if (p > 0.5) continue;
		double avance = p / 0.5 * 340;
		double x = inicioX[i] + avance;
		double y = inicioY[i] - avance * 0.5;
		double z = -70;

		// Cola
		glBegin(GL_LINES);
		glColor3ub(255, 255, 255);
		glVertex3d(x, y, z);
		glColor3ub(80, 90, 120);
		glVertex3d(x - 22, y + 11, z);
		glVertex3d(x, y - 0.3, z);
		glVertex3d(x - 18, y + 8.7, z);
		glEnd();

		// Cabeza
		glColor3ub(255, 255, 230);
		glPushMatrix();
		glTranslated(x, y, z);
		glutSolidSphere(0.9, 8, 8);
		glPopMatrix();
	}
	glEnable(GL_LIGHTING);
}

// Satelite orbita
void satelite(double radio, double incl, double vel, double fase) {
	glEnable(GL_NORMALIZE);
	glPushMatrix();
	glTranslated(0, 10, 0);
	glRotated(incl, 0, 0, 1);
	glRotated(fase + tiempo * vel, 0, 1, 0);
	glTranslated(radio, 0, 0);
	glRotated(tiempo * 40, 1, 0, 0);

	// Cuerpo
	glColor3ub(200, 180, 90);
	glPushMatrix();
	glScaled(2, 1.4, 1.4);
	glutSolidCube(1);
	glPopMatrix();

	// Paneles solares
	glColor3ub(40, 60, 140);
	glPushMatrix();
	glTranslated(0, 0, 3);
	glScaled(1.6, 0.1, 3.6);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslated(0, 0, -3);
	glScaled(1.6, 0.1, 3.6);
	glutSolidCube(1);
	glPopMatrix();

	// Antena
	glColor3ub(210, 210, 215);
	glPushMatrix();
	glTranslated(1, 0, 0);
	glRotated(90, 0, 1, 0);
	gluCylinder(quad, 0.08, 0.08, 0.8, 8, 1);
	glTranslated(0, 0, 0.8);
	glutSolidCone(0.7, 0.4, 16, 2);
	glPopMatrix();

	// Luz parpadeante
	glDisable(GL_LIGHTING);
	if (sin(tiempo * 6 + fase) > 0.3) glColor3ub(255, 60, 40);
	else glColor3ub(70, 20, 15);
	glPushMatrix();
	glTranslated(0, 0.85, 0);
	glutSolidSphere(0.25, 8, 8);
	glPopMatrix();
	glEnable(GL_LIGHTING);
	glPopMatrix();
	glDisable(GL_NORMALIZE);
}

void dibujar() {
	inicializarLuces();
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(0, camaraY, radio, 0, centroY, 0, 0, 1, 0);

	glPushMatrix();
	glRotated(angulo, 0, 1, 0);
	GLfloat posLuz[] = { solX, solY, solZ, 1 };
	glLightfv(GL_LIGHT0, GL_POSITION, posLuz);
	estrellas();
	fugaces();
	sol();
	planetaLejano();
	planeta();
	satelite(40, 20, 25, 0);
	satelite(48, -30, 14, 180);
	glPopMatrix();

	fundido(alfa);
	glutSwapBuffers();
}

// Fundido final
void salida(int t) {
	tiempo += 0.012f;
	giroPlaneta += 0.08f;
	alfa += 0.015f;
	if (alfa < 1) glutTimerFunc(8, salida, 0);
}

// Planeta gira
void inicio(int t) {
	tiempo += 0.012f;
	giroPlaneta += 0.08f;
	if (tiempo < 12) glutTimerFunc(8, inicio, 0);
	else glutTimerFunc(8, salida, 0);
}

void teclado(int tecla, int x, int y) {
	switch (tecla) {
	case GLUT_KEY_UP: camaraY += 0.5f; break;
	case GLUT_KEY_DOWN: camaraY -= 0.5f; break;
	case GLUT_KEY_LEFT: angulo -= 2; break;
	case GLUT_KEY_RIGHT: angulo += 2; break;
	case GLUT_KEY_PAGE_UP: radio -= 2; break;
	case GLUT_KEY_PAGE_DOWN: radio += 2; break;
	case GLUT_KEY_HOME: centroY += 0.5f; break;
	case GLUT_KEY_END: centroY -= 0.5f; break;
	}
	if (radio < 2) radio = 2;
}

void timer(int t) {
	glutPostRedisplay();
	glutTimerFunc(8, timer, 0);
}

int main(int argc, char* argv[]) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);
	glutInitWindowSize(1000, 700);
	glutInitWindowPosition(50, 50);
	glutCreateWindow("Escena 1 - Planeta");
	quad = gluNewQuadric();
	quadTex = gluNewQuadric();
	gluQuadricTexture(quadTex, GL_TRUE);
	cargarImagenes();
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(0, inicio, 0);
	glutMainLoop();
	return 0;
}
