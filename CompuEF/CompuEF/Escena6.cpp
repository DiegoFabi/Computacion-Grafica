#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "Texturas/RgbImage.h"

using namespace std;

#define PI 3.14159265
#define T_ROCA 0
#define T_METAL 1
#define T_PLACA 2

GLuint texturas[3];
GLUquadric* quad;

#define CX 0
#define CZ -1.5

bool modoSombra = false;

// Camara fija
float camaraY = 5.5f;
float radio = 10.4f;
float angulo = 17;
float centroY = 2;

float tiempo = 0;
float alfa = 1;
float walleX6 = -1.5f, walleZ6 = 2.5f, walleRot6 = 200;
float eveX6 = 4, eveY6 = 0.6f, eveZ6 = 1.5f, eveRot6 = -90;
bool escaneo = false;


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
	loadTexturesFromFile("Texturas/roca.bmp", T_ROCA);
	loadTexturesFromFile("Texturas/metal.bmp", T_METAL);
	loadTexturesFromFile("Texturas/placa.bmp", T_PLACA);
}
void bloque(double x, double y, double z, double sx, double sy, double sz) {
	glPushMatrix();
	glTranslated(x, y, z);
	glScaled(sx, sy, sz);
	glutSolidCube(1);
	glPopMatrix();
}

// Cilindro tapas
void cilindro(double r, double h, int lados) {
	glPushMatrix();
	glTranslated(0, -h / 2, 0);
	glRotated(-90, 1, 0, 0);
	gluCylinder(quad, r, r, h, lados, 1);
	glPushMatrix();
	glRotated(180, 1, 0, 0);
	gluDisk(quad, 0, r, lados, 1);
	glPopMatrix();
	glTranslated(0, 0, h);
	gluDisk(quad, 0, r, lados, 1);
	glPopMatrix();
}
// Numero aleatorio
double azar(int n) {
	double v = sin(n * 12.9898) * 43758.5453;
	return v - floor(v);
}

void suelo(GLuint textura, double texAncho, double texAlto) {
	double radio = 220.0;
	int div = 48;
	double paso = radio * 2 / div;

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textura);
	glColor3ub(255, 255, 255);

	glBegin(GL_QUADS);
	glNormal3f(0, 1, 0);
	for (int i = 0; i < div; i++) {
		for (int j = 0; j < div; j++) {
			double x0 = -radio + i * paso;
			double x1 = x0 + paso;
			double z0 = -radio + j * paso;
			double z1 = z0 + paso;
			glTexCoord2d(x0 / texAncho, z0 / texAlto); glVertex3d(x0, 0, z0);
			glTexCoord2d(x1 / texAncho, z0 / texAlto); glVertex3d(x1, 0, z0);
			glTexCoord2d(x1 / texAncho, z1 / texAlto); glVertex3d(x1, 0, z1);
			glTexCoord2d(x0 / texAncho, z1 / texAlto); glVertex3d(x0, 0, z1);
		}
	}
	glEnd();
	glDisable(GL_TEXTURE_2D);
}

// Transicion suave
float suave(float a, float b, float t0, float t1, float t) {
	if (t <= t0) return a;
	if (t >= t1) return b;
	float p = (t - t0) / (t1 - t0);
	p = p * p * (3 - 2 * p);
	return a + (b - a) * p;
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
// Planta bota
void planta() {
	// Bota
	glColor3ub(90, 60, 40);
	glPushMatrix();
	glTranslated(0, 0.35, 0);
	cilindro(0.2, 0.6, 16);
	glPopMatrix();
	bloque(0, 0.1, 0.2, 0.36, 0.2, 0.6);
	glColor3ub(40, 30, 25);
	bloque(0, 0.02, 0.15, 0.4, 0.04, 0.75);
	glColor3ub(70, 45, 30);
	glPushMatrix();
	glTranslated(0, 0.65, 0);
	glRotated(90, 1, 0, 0);
	glutSolidTorus(0.03, 0.2, 8, 16);
	glPopMatrix();

	// Tierra
	glColor3ub(80, 55, 35);
	glPushMatrix();
	glTranslated(0, 0.6, 0);
	glRotated(-90, 1, 0, 0);
	gluDisk(quad, 0, 0.19, 16, 1);
	glPopMatrix();

	// Tallo
	glColor3ub(70, 150, 50);
	glPushMatrix();
	glTranslated(0, 0.95, 0);
	cilindro(0.035, 0.7, 8);
	glPopMatrix();

	// Hojas
	glColor3ub(90, 190, 60);
	for (int i = 0; i < 4; i++) {
		glPushMatrix();
		glTranslated(0, 0.9 + i * 0.12, 0);
		glRotated(i * 90 + 20, 0, 1, 0);
		glTranslated(0.18, 0, 0);
		glRotated(-25, 0, 0, 1);
		glScaled(0.22, 0.04, 0.12);
		glutSolidSphere(1, 12, 8);
		glPopMatrix();
	}
}

// Animacion
float wTacos = 0;
float wRuedas = 0;
float wCabY = 0;
float wCabX = 0;
float wPinza = 0;
float wBrazoI[4] = { 10, 0, 10, 0 };   // Brazo izquierdo
float wBrazoD[4] = { 10, 0, -10, 0 };
bool wPlanta = false;
bool wCubo = false;

// Cubo colores pequeno
void cuboColores(double x, double y, double z) {
	int r[] = { 220, 40, 240, 30, 250, 230 };
	int g[] = { 40, 160, 200, 90, 250, 120 };
	int b[] = { 40, 60, 40, 200, 250, 30 };
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			for (int k = 0; k < 3; k++) {
				int c = (i + j * 2 + k * 3) % 6;
				glColor3ub(r[c], g[c], b[c]);
				bloque(x + (i - 1) * 0.11, y + (j - 1) * 0.11, z + (k - 1) * 0.11, 0.1, 0.1, 0.1);
			}
		}
	}
}

void brazosW(float hombroX, float hombroZ, float codo, float muneca) {
	wBrazoI[0] = hombroX; wBrazoI[1] = hombroZ; wBrazoI[2] = codo; wBrazoI[3] = muneca;
	wBrazoD[0] = hombroX; wBrazoD[1] = -hombroZ; wBrazoD[2] = -codo; wBrazoD[3] = -muneca;
}

// Poses
void poseW(int pose) {
	wTacos = 0;
	wRuedas = 0;
	wPinza = 0;
	wPlanta = false;
	if (pose == 1) {
		wCabY = 10; wCabX = -5;
		wBrazoI[0] = 12; wBrazoI[1] = -18; wBrazoI[2] = 28; wBrazoI[3] = -15;
		wBrazoD[0] = -48; wBrazoD[1] = -28; wBrazoD[2] = -15; wBrazoD[3] = 25;
	}
	else {
		wCabY = 0; wCabX = 0;
		wBrazoI[0] = 10; wBrazoI[1] = 0; wBrazoI[2] = 8; wBrazoI[3] = 0;
		wBrazoD[0] = 10; wBrazoD[1] = 0; wBrazoD[2] = -8; wBrazoD[3] = 0;
	}
}

void rueda(double y, double z, double r, double ancho) {
	glPushMatrix();
	glTranslated(0, y, z);
	glRotated(90, 0, 0, 1);
	glRotated(wRuedas, 0, 1, 0);

	glColor3ub(65, 62, 60);
	cilindro(r, ancho, 18);
	glColor3ub(110, 75, 55);
	cilindro(r * 0.65, ancho + 0.04, 14);
	glColor3ub(40, 40, 40);
	cilindro(r * 0.28, ancho + 0.08, 12);

	// Radios
	glColor3ub(80, 80, 85);
	for (int i = 0; i < 4; i++) {
		glPushMatrix();
		glRotated(i * 45, 0, 1, 0);
		bloque(0, 0, 0, r * 1.1, ancho + 0.09, 0.06);
		glPopMatrix();
	}
	glPopMatrix();
}

void oruga(double posX) {
	glPushMatrix();
	glTranslated(posX, 0, 0);
	double ancho = 0.85;

	rueda(0.65, -1.15, 0.58, ancho * 0.88);
	rueda(0.55, 1.15, 0.48, ancho * 0.88);
	rueda(1.95, -0.20, 0.48, ancho * 0.88);

	glColor3ub(80, 70, 65);
	bloque(0, 1.05, -0.10, ancho * 0.65, 0.90, 1.60);

	// Banda
	glColor3ub(55, 52, 50);
	bloque(0, 0.12, 0, ancho, 0.16, 2.50);

	glPushMatrix();
	glTranslated(0, 1.30, 0.52);
	glRotated(46, 1, 0, 0);
	bloque(0, 0, 0, ancho, 0.16, 2.05);
	glPopMatrix();

	glPushMatrix();
	glTranslated(0, 1.35, -0.72);
	glRotated(-54, 1, 0, 0);
	bloque(0, 0, 0, ancho, 0.16, 1.85);
	glPopMatrix();

	// Tacos
	glColor3ub(92, 85, 80);
	double paso = 0.24;
	double off = fmod(wTacos, paso);
	if (off < 0) off += paso;
	for (int i = -6; i <= 6; i++) {
		double z = i * paso + off;
		if (z >= -1.25 && z <= 1.25) {
			bloque(0, 0.04, z, ancho + 0.06, 0.08, 0.14);
		}
	}
	for (int i = 0; i <= 6; i++) {
		double t = i / 6.0;
		glPushMatrix();
		glTranslated(0, 0.45 + t * 1.55, 1.45 - t * 1.45);
		glRotated(46, 1, 0, 0);
		bloque(0, 0, 0, ancho + 0.06, 0.10, 0.14);
		glPopMatrix();
	}
	for (int i = 0; i <= 6; i++) {
		double t = i / 6.0;
		glPushMatrix();
		glTranslated(0, 0.50 + t * 1.50, -1.55 + t * 1.15);
		glRotated(-54, 1, 0, 0);
		bloque(0, 0, 0, ancho + 0.06, 0.10, 0.14);
		glPopMatrix();
	}
	glPopMatrix();
}

void chasis() {
	glPushMatrix();
	glTranslated(0, 2.15, 0);

	glColor3ub(220, 168, 42);
	bloque(0, 0, 0, 3.20, 2.70, 2.70);
	glColor3ub(75, 60, 50);
	bloque(0, -1.32, 0, 3.26, 0.22, 2.76);

	// Oxido
	glColor3ub(135, 72, 32);
	bloque(-0.45, -0.15, 1.36, 0.95, 0.65, 0.03);
	bloque(-0.20, 0.10, 1.37, 0.55, 0.45, 0.03);
	bloque(1.15, -0.35, 1.36, 0.65, 1.40, 0.03);
	bloque(-1.25, -0.75, 1.36, 0.60, 0.85, 0.03);
	glColor3ub(105, 52, 25);
	bloque(0, -1.12, 1.36, 3.10, 0.22, 0.03);

	// Compuerta
	glColor3ub(175, 125, 30);
	bloque(-1.45, -0.15, 1.37, 0.16, 1.95, 0.06);
	bloque(1.45, -0.15, 1.37, 0.16, 1.95, 0.06);
	bloque(0, 0.52, 1.37, 3.10, 0.12, 0.06);

	glColor3ub(168, 168, 162);
	bloque(0, 0.95, 0, 3.24, 0.72, 2.74);
	glColor3ub(120, 120, 115);
	bloque(-1.05, 1.05, 1.38, 0.95, 0.08, 0.04);
	bloque(-1.05, 0.82, 1.38, 0.95, 0.08, 0.04);
	bloque(1.05, 1.05, 1.38, 0.95, 0.08, 0.04);
	bloque(1.05, 0.82, 1.38, 0.95, 0.08, 0.04);
	glColor3ub(40, 40, 40);
	bloque(-1.05, 1.35, 1.38, 1.05, 0.14, 0.12);
	bloque(1.05, 1.35, 1.38, 1.05, 0.14, 0.12);
	glColor3ub(215, 165, 40);
	bloque(0, 1.36, 0, 3.16, 0.08, 2.66);

	// Panel solar
	glColor3ub(185, 180, 165);
	bloque(0, 0.95, 1.40, 1.15, 0.76, 0.10);
	glColor3ub(135, 130, 120);
	bloque(-0.28, 1.05, 1.45, 0.45, 0.36, 0.04);
	glColor3ub(60, 55, 50);
	bloque(-0.28, 1.13, 1.47, 0.36, 0.05, 0.03);
	bloque(-0.28, 1.03, 1.47, 0.36, 0.05, 0.03);
	bloque(-0.28, 0.93, 1.47, 0.36, 0.05, 0.03);
	glColor3ub(80, 80, 80);
	bloque(-0.34, 0.74, 1.45, 0.18, 0.16, 0.04);
	glColor3ub(235, 30, 25);
	bloque(-0.34, 0.74, 1.47, 0.11, 0.11, 0.05);

	// Bateria
	glColor3ub(15, 15, 18);
	bloque(0.26, 0.96, 1.45, 0.48, 0.56, 0.04);
	glColor3ub(245, 220, 40);
	for (int b = 0; b < 5; b++) {
		bloque(0.32, 0.76 + b * 0.08, 1.47, 0.18, 0.04, 0.03);
	}
	bloque(0.14, 1.05, 1.47, 0.08, 0.08, 0.03);

	// Logo
	glColor3ub(25, 25, 25);
	bloque(-0.25, -0.82, 1.38, 0.06, 0.24, 0.04);
	bloque(-0.13, -0.86, 1.38, 0.06, 0.16, 0.04);
	bloque(-0.01, -0.82, 1.38, 0.06, 0.24, 0.04);
	bloque(-0.13, -0.92, 1.38, 0.28, 0.06, 0.04);
	bloque(0.16, -0.82, 1.38, 0.06, 0.24, 0.04);
	bloque(0.34, -0.82, 1.38, 0.06, 0.24, 0.04);
	bloque(0.25, -0.73, 1.38, 0.22, 0.06, 0.04);
	bloque(0.25, -0.83, 1.38, 0.22, 0.05, 0.04);
	bloque(0.50, -0.82, 1.38, 0.06, 0.24, 0.04);
	bloque(0.58, -0.91, 1.38, 0.20, 0.06, 0.04);
	bloque(0.76, -0.82, 1.38, 0.06, 0.24, 0.04);
	bloque(0.84, -0.91, 1.38, 0.20, 0.06, 0.04);
	bloque(1.01, -0.82, 1.38, 0.06, 0.06, 0.04);
	glColor3ub(195, 42, 35);
	bloque(1.24, -0.82, 1.38, 0.30, 0.30, 0.04);
	glColor3ub(245, 245, 245);
	bloque(1.15, -0.82, 1.40, 0.05, 0.20, 0.04);
	bloque(1.24, -0.74, 1.40, 0.18, 0.04, 0.04);
	bloque(1.24, -0.82, 1.40, 0.16, 0.04, 0.04);
	bloque(1.24, -0.90, 1.40, 0.18, 0.04, 0.04);

	// Rieles
	glColor3ub(50, 48, 45);
	bloque(-1.63, 0.95, 0.15, 0.08, 0.14, 2.10);
	bloque(-1.63, 0.65, 1.12, 0.08, 0.65, 0.14);
	bloque(1.63, 0.95, 0.15, 0.08, 0.14, 2.10);
	bloque(1.63, 0.65, 1.12, 0.08, 0.65, 0.14);

	glPopMatrix();
}

// Lente
void lente(double x, double z, double r, double grosor, int lados) {
	glPushMatrix();
	glTranslated(x, 0, z);
	glRotated(90, 1, 0, 0);
	cilindro(r, grosor, lados);
	glPopMatrix();
}

void ojo(int lado) {
	glPushMatrix();
	glTranslated(lado * 0.92, 0, 0);
	glRotated(lado * -12.0, 0, 0, 1);

	glColor3ub(145, 138, 132);
	lente(0, 0, 0.76, 1.35, 22);
	glPushMatrix();
	glTranslated(lado * 0.22, -0.04, -0.02);
	glRotated(lado * -8, 0, 0, 1);
	bloque(0, 0, 0, 0.68, 1.32, 1.30);
	glPopMatrix();

	glColor3ub(175, 170, 165);
	bloque(lado * 0.06, 0, 0.66, 1.48, 1.24, 0.08);
	glColor3ub(195, 190, 185);
	lente(0, 0.68, 0.72, 0.08, 22);

	// Tornillos
	glColor3ub(70, 70, 70);
	bloque(lado * 0.65, 0.46, 0.72, 0.08, 0.08, 0.04);
	bloque(lado * 0.65, -0.46, 0.72, 0.08, 0.08, 0.04);
	bloque(-lado * 0.48, 0.48, 0.72, 0.08, 0.08, 0.04);

	glColor3ub(55, 55, 60);
	lente(-lado * 0.04, 0.71, 0.56, 0.08, 24);
	glColor3ub(12, 12, 16);
	lente(-lado * 0.04, 0.74, 0.48, 0.06, 24);
	glColor3ub(135, 105, 140);
	lente(-lado * 0.04, 0.76, 0.24, 0.05, 20);
	glColor3ub(8, 8, 12);
	lente(-lado * 0.04, 0.78, 0.16, 0.05, 18);

	// Brillo
	glColor3ub(220, 220, 235);
	bloque(-lado * 0.12, 0.10, 0.80, 0.07, 0.07, 0.03);
	glPopMatrix();
}

void cabeza() {
	glPushMatrix();
	glTranslated(0, 3.50, -0.05);

	glColor3ub(130, 75, 40);
	bloque(0, 0.15, 0, 0.75, 0.35, 0.75);

	// Cuello
	glPushMatrix();
	glTranslated(0, 0.65, -0.10);
	glRotated(-18, 1, 0, 0);
	glColor3ub(160, 90, 45);
	bloque(0, 0, 0, 0.46, 0.95, 0.48);
	glColor3ub(95, 55, 30);
	glPushMatrix();
	glTranslated(0, 0.45, 0);
	glRotated(90, 0, 0, 1);
	cilindro(0.28, 0.58, 14);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslated(0, 1.35, 0.05);
	glRotated(15, 1, 0, 0);
	glColor3ub(170, 98, 50);
	bloque(0, 0, 0, 0.42, 0.85, 0.42);
	glPopMatrix();

	// Binoculares
	glPushMatrix();
	glTranslated(0, 1.95, 0.20);
	glRotated(wCabY, 0, 1, 0);
	glRotated(wCabX, 1, 0, 0);
	glColor3ub(120, 110, 100);
	bloque(0, 0.05, 0.05, 0.45, 0.45, 0.85);
	ojo(-1);
	ojo(1);
	glPopMatrix();

	glPopMatrix();
}

void pinza() {
	glColor3ub(60, 58, 55);
	bloque(0, 0, 0, 0.42, 0.42, 0.42);
	glColor3ub(165, 160, 155);
	bloque(0, 0, 0.32, 0.36, 0.78, 0.32);
	glColor3ub(50, 50, 50);
	bloque(0, 0, 0.65, 0.38, 0.08, 0.65);

	glColor3ub(185, 180, 175);
	bloque(0, 0.22 + wPinza, 0.72, 0.34, 0.32, 0.55);
	glPushMatrix();
	glTranslated(0, 0.16 + wPinza, 1.10);
	glRotated(-22, 1, 0, 0);
	bloque(0, 0, 0, 0.32, 0.28, 0.42);
	glPopMatrix();

	glColor3ub(175, 170, 165);
	bloque(0, -0.22 - wPinza, 0.72, 0.34, 0.32, 0.55);
	glPushMatrix();
	glTranslated(0, -0.16 - wPinza, 1.10);
	glRotated(22, 1, 0, 0);
	bloque(0, 0, 0, 0.32, 0.28, 0.42);
	glPopMatrix();
}

void brazo(int lado, float* b) {
	glPushMatrix();
	glTranslated(lado * 1.78, 2.25, 0.35);

	// Riel
	glPushMatrix();
	glTranslated(0, -0.15, -0.25);
	glRotated(b[0] * 0.3, 1, 0, 0);
	glColor3ub(215, 165, 45);
	bloque(0, 0, 0, 0.32, 0.45, 1.25);
	glColor3ub(35, 35, 35);
	bloque(lado * 0.02, 0, -0.35, 0.34, 0.46, 0.18);
	bloque(lado * 0.02, 0, 0, 0.34, 0.46, 0.18);
	bloque(lado * 0.02, 0, 0.35, 0.34, 0.46, 0.18);
	glPopMatrix();

	// Hombro
	glRotated(b[0], 1, 0, 0);
	glRotated(b[1], 0, 0, 1);
	glColor3ub(205, 150, 40);
	glPushMatrix();
	glTranslated(0, 0, 0.55);
	glRotated(90, 1, 0, 0);
	cilindro(0.24, 1.10, 14);
	glPopMatrix();
	glColor3ub(140, 140, 140);
	glPushMatrix();
	glTranslated(0, 0, 1.15);
	glRotated(90, 1, 0, 0);
	cilindro(0.16, 0.65, 12);
	glPopMatrix();

	// Mano
	glPushMatrix();
	glTranslated(0, 0, 1.45);
	glRotated(b[2], 0, 1, 0);
	glRotated(b[3], 0, 0, 1);
	pinza();
	if (wCubo && lado == 1) {
		glPushMatrix();
		glTranslated(0, 0, 0.95);
		cuboColores(0, 0, 0);
		glPopMatrix();
	}
	if (wPlanta && lado == 1) {
		glPushMatrix();
		glTranslated(0, -0.45, 0.85);
		glScaled(0.9, 0.9, 0.9);
		planta();
		glPopMatrix();
	}
	glPopMatrix();

	glPopMatrix();
}

void walle(double x, double y, double z, double rotY, double escala) {
	glPushMatrix();
	glTranslated(x, y, z);
	glRotated(rotY, 0, 1, 0);
	glScaled(escala, escala, escala);
	oruga(-1.95);
	oruga(1.95);
	chasis();
	cabeza();
	brazo(-1, wBrazoI);
	brazo(1, wBrazoD);
	glPopMatrix();
}

// Animacion
float eCabY = 0;
float eCabX = 0;
float eBrazoI = 0, eBrazoD = 0;   // Adelante atras
float eAbreI = 0, eAbreD = 0;     // Lados
float eOjoAlto = 1;
float eOjo[3] = { 0.0f, 0.7f, 1.0f };
bool ePlanta = false;
int colorEscaneo = 0;

void poseEve() {
	eCabY = 0; eCabX = 0;
	eBrazoI = 0; eBrazoD = 0;
	eAbreI = 0; eAbreD = 0;
	eOjoAlto = 1;
	eOjo[0] = 0.0f; eOjo[1] = 0.7f; eOjo[2] = 1.0f;
	ePlanta = false;
}

double alto(int tipo) {
	if (tipo == 0) return 3.44;
	if (tipo == 1) return 2.17;
	return 1;
}

// Radio perfil
double radioPerfil(int tipo, double y) {
	double v;
	if (tipo == 0) {
		double u = (3.44 - y) / 3.44;
		if (u < 0) u = 0;
		if (u > 1) u = 1;
		v = 1 - u * u * sqrt(u);
		if (v < 0) v = 0;
		return 1.5 * sqrt(v);
	}
	if (tipo == 1) {
		if (y < 0) y = 0;
		if (y > 2.17) y = 2.17;
		if (y < 0.35) {
			double s = (0.35 - y) / 0.35;
			v = 1 - s * s;
			if (v < 0) v = 0;
			return 1.15 + 0.35 * sqrt(v);
		}
		double w = (y - 0.35) / 1.82;
		v = 1 - w * w;
		if (v < 0) v = 0;
		return 1.5 * sqrt(v);
	}
	double w = 2 * y - 1;
	v = 1 - w * w * w * w * w * w;
	if (v < 0) v = 0;
	return sqrt(v);
}

// Cuerpo conos
void perfil(int tipo, int pasos, int lados) {
	double h = alto(tipo);
	for (int i = 0; i < pasos; i++) {
		double ya = h * (1 - cos(PI * i / pasos)) / 2;
		double yb = h * (1 - cos(PI * (i + 1) / pasos)) / 2;
		glPushMatrix();
		glTranslated(0, ya, 0);
		glRotated(-90, 1, 0, 0);
		gluCylinder(quad, radioPerfil(tipo, ya), radioPerfil(tipo, yb), yb - ya, lados, 1);
		glPopMatrix();
	}
}

void tapa(double r, double y, bool arriba, int lados) {
	glPushMatrix();
	glTranslated(0, y, 0);
	glRotated(arriba ? -90 : 90, 1, 0, 0);
	gluDisk(quad, 0, r, lados, 1);
	glPopMatrix();
}

void elipsoide(double y, double z, double giro, double sx, double sy, double sz) {
	glPushMatrix();
	glTranslated(0, y, z);
	glRotated(giro, 1, 0, 0);
	glScaled(sx, sy, sz);
	glutSolidSphere(1, 40, 30);
	glPopMatrix();
}

void torsoE() {
	glColor3ub(240, 240, 252);
	perfil(0, 60, 48);
	tapa(1.5, 3.44, true, 48);

	// Panel frontal
	glColor3ub(226, 226, 246);
	elipsoide(2.002, 0.841, 12.3, 1.063, 1.800, 0.590);
}

void cuelloE() {
	glPushMatrix();
	glColor3ub(55, 55, 65);
	glTranslated(0, 3.3, 0);
	glRotated(-90, 1, 0, 0);
	gluCylinder(quad, 0.2, 0.2, 0.4, 20, 1);
	glPopMatrix();
}

void ojoE(int lado) {
	glPushMatrix();
	glRotated(lado * 20.6, 0, 1, 0);
	glTranslated(0, 1.09, 1.37);
	glRotated(-20.1, 1, 0, 0);
	glScaled(0.36, 0.25 * eOjoAlto, 0.08);
	glutSolidSphere(1, 24, 16);
	glPopMatrix();
}

void cabezaE() {
	float sinBrillo[] = { 0, 0, 0, 1 };

	glPushMatrix();
	glTranslated(0, 3.56, 0);
	glRotated(eCabY, 0, 1, 0);
	glRotated(eCabX, 1, 0, 0);

	glColor3ub(240, 240, 252);
	perfil(1, 50, 48);
	tapa(1.15, 0, false, 48);

	// Visor
	glColor3ub(10, 10, 18);
	elipsoide(0.808, 0.407, 44.0, 1.282, 1.031, 1.158);

	// Ojos
	if (!modoSombra) glMaterialfv(GL_FRONT, GL_EMISSION, eOjo);
	glColor3f(eOjo[0], eOjo[1], eOjo[2]);
	ojoE(1);
	ojoE(-1);
	glMaterialfv(GL_FRONT, GL_EMISSION, sinBrillo);

	glPopMatrix();
}

void brazoE(int lado, float giro, float abre) {
	glPushMatrix();
	glTranslated(lado * 1.52, 1.95, -0.25);
	glRotated(-lado * 10, 0, 0, 1);

	// Giro hombro
	glTranslated(0, 1.2, 0);
	glRotated(giro, 1, 0, 0);
	glRotated(lado * abre, 0, 0, 1);
	glTranslated(0, -1.2, 0);

	glColor3ub(240, 240, 252);
	glPushMatrix();
	glTranslated(0, -0.95, 0);
	glScaled(0.19, 2.35, 0.52);
	perfil(2, 30, 24);
	glPopMatrix();

	// Dedos
	glColor3ub(228, 228, 246);
	for (int i = -1; i <= 1; i++) {
		glPushMatrix();
		glTranslated(0, -1.12, i * 0.22);
		glScaled(0.16, 0.3, 0.11);
		glutSolidSphere(1, 16, 16);
		glPopMatrix();
	}

	if (ePlanta && lado == -1) {
		glPushMatrix();
		glTranslated(-lado * 0.1, -1.45, 0);
		glRotated(-giro, 1, 0, 0);
		planta();
		glPopMatrix();
	}
	glPopMatrix();
}

void eve(double x, double y, double z, double rotY, double escala) {
	glPushMatrix();
	glTranslated(x, y, z);
	glRotated(rotY, 0, 1, 0);
	glScaled(escala, escala, escala);
	torsoE();
	cuelloE();
	cabezaE();
	brazoE(-1, eBrazoI, eAbreI);
	brazoE(1, eBrazoD, eAbreD);
	glPopMatrix();
}
// Cucaracha
void cucaracha(double x, double z, double rot) {
	glPushMatrix();
	glTranslated(x, 0.1, z);
	glRotated(rot, 0, 1, 0);

	// Cuerpo
	glColor3ub(90, 50, 25);
	glPushMatrix();
	glScaled(0.16, 0.08, 0.28);
	glutSolidSphere(1, 16, 12);
	glPopMatrix();

	// Cabeza
	glColor3ub(60, 35, 20);
	glPushMatrix();
	glTranslated(0, 0, 0.28);
	glutSolidSphere(0.07, 10, 8);
	glPopMatrix();

	// Patas
	glColor3ub(50, 30, 15);
	for (int i = -1; i <= 1; i++) {
		for (int lado = -1; lado <= 1; lado += 2) {
			glPushMatrix();
			glTranslated(0, 0, i * 0.12);
			glRotated(lado * 90 + i * 25 * lado + sin(tiempo * 20 + i) * 15, 0, 1, 0);
			glRotated(20, 1, 0, 0);
			gluCylinder(quad, 0.012, 0.008, 0.22, 6, 1);
			glPopMatrix();
		}
	}

	// Antenas
	for (int lado = -1; lado <= 1; lado += 2) {
		glPushMatrix();
		glTranslated(lado * 0.03, 0.03, 0.33);
		glRotated(lado * 20 + sin(tiempo * 6) * 10, 0, 1, 0);
		glRotated(-20, 1, 0, 0);
		gluCylinder(quad, 0.008, 0.004, 0.3, 6, 1);
		glPopMatrix();
	}
	glPopMatrix();
}

// Detalles refugio
void detalles6() {
	// Alfombra
	glColor3ub(110, 40, 35);
	glPushMatrix();
	glTranslated(1, 0.02, 0.5);
	glRotated(-90, 1, 0, 0);
	gluDisk(quad, 0, 3.2, 30, 1);
	glColor3ub(150, 110, 50);
	gluDisk(quad, 2.9, 3.2, 30, 1);
	glPopMatrix();

	// Afiches
	int r[] = { 200, 60, 230 };
	int g[] = { 60, 140, 190 };
	int b[] = { 50, 200, 60 };
	for (int i = 0; i < 3; i++) {
		glColor3ub(40, 35, 30);
		bloque(-9.96, 4.6, -3 + i * 3, 0.04, 1.9, 1.5);
		glColor3ub(r[i], g[i], b[i]);
		bloque(-9.93, 4.6, -3 + i * 3, 0.04, 1.6, 1.2);
	}

	// Cajas apiladas
	glColor3ub(150, 110, 60);
	bloque(8.6, 0.7, -5.3, 1.4, 1.4, 1.4);
	bloque(8.6, 2.1, -5.3, 1.3, 1.3, 1.3);
	glColor3ub(110, 80, 45);
	bloque(8.6, 0.7, -4.59, 1.4, 0.15, 0.04);
	bloque(8.6, 2.1, -4.64, 1.3, 0.15, 0.04);

	// Televisor viejo
	glColor3ub(60, 55, 50);
	bloque(8.6, 3.2, -5.3, 1.1, 0.9, 0.9);
	glColor3ub(30, 50, 45);
	bloque(8.6, 3.2, -4.84, 0.85, 0.65, 0.04);
	glColor3ub(90, 90, 95);
	glPushMatrix();
	glTranslated(8.6, 3.65, -5.3);
	glRotated(-60, 0, 0, 1);
	gluCylinder(quad, 0.02, 0.02, 0.6, 6, 1);
	glPopMatrix();

	// Barril
	glColor3ub(70, 100, 130);
	glPushMatrix();
	glTranslated(9.2, 0.65, -1.5);
	cilindro(0.5, 1.3, 16);
	glPopMatrix();
	glColor3ub(50, 70, 90);
	glPushMatrix();
	glTranslated(9.2, 0.9, -1.5);
	glRotated(90, 1, 0, 0);
	glutSolidTorus(0.04, 0.51, 6, 20);
	glPopMatrix();

	// Tuberia techo
	glColor3ub(120, 110, 100);
	glPushMatrix();
	glTranslated(-9.5, 7.5, -7.6);
	glRotated(90, 0, 1, 0);
	gluCylinder(quad, 0.18, 0.18, 19, 12, 1);
	glPopMatrix();
	glColor3ub(80, 75, 70);
	for (int i = 0; i < 5; i++) {
		bloque(-8 + i * 4, 7.75, -7.6, 0.15, 0.5, 0.15);
	}

	// Caja herramientas
	glColor3ub(180, 40, 30);
	bloque(-7.4, 1.85, -4.4, 0.7, 0.35, 0.4);
	glColor3ub(60, 60, 60);
	bloque(-7.4, 2.08, -4.4, 0.4, 0.06, 0.06);

	// Tapacubos pared
	glColor3ub(170, 170, 175);
	for (int i = 0; i < 3; i++) {
		glPushMatrix();
		glTranslated(9.95, 5.2, 2 + i * 1.6);
		glRotated(90, 0, 1, 0);
		glutSolidTorus(0.08, 0.5, 8, 20);
		gluDisk(quad, 0, 0.45, 16, 1);
		glPopMatrix();
	}
}

// Muebles
void muebles() {
	// Silla
	glColor3ub(120, 80, 50);
	bloque(-8.6, 1.0, -4, 0.9, 0.1, 0.9);
	bloque(-9.0, 1.55, -4, 0.1, 1.0, 0.9);
	glColor3ub(90, 60, 40);
	for (int i = -1; i <= 1; i += 2) {
		for (int j = -1; j <= 1; j += 2) {
			glPushMatrix();
			glTranslated(-8.6 + i * 0.38, 0.5, -4 + j * 0.38);
			cilindro(0.04, 1.0, 8);
			glPopMatrix();
		}
	}

	// Cajas carton
	glColor3ub(170, 130, 80);
	bloque(-9.2, 0.5, 6.2, 1.0, 1.0, 1.0);
	bloque(-9.1, 1.4, 6.1, 0.8, 0.8, 0.8);
	bloque(-8.0, 0.4, 6.6, 0.8, 0.8, 0.9);
	bloque(5.5, 0.45, -5.6, 1.0, 0.9, 0.9);
	glColor3ub(200, 180, 130);
	bloque(-9.2, 1.0, 6.2, 1.02, 0.03, 0.2);
	bloque(-8.0, 0.8, 6.6, 0.82, 0.03, 0.2);
	bloque(5.5, 0.9, -5.6, 1.02, 0.03, 0.2);

	// Televisor
	glColor3ub(80, 60, 45);
	bloque(-9.0, 0.4, 1, 0.9, 0.8, 1.6);
	glColor3ub(55, 52, 50);
	bloque(-9.0, 1.3, 1, 0.9, 1.0, 1.2);
	glColor3ub(25, 45, 40);
	bloque(-8.54, 1.3, 1, 0.04, 0.75, 0.9);
	glColor3ub(150, 150, 150);
	glPushMatrix();
	glTranslated(-9.0, 1.8, 1);
	glRotated(-30, 1, 0, 0);
	glRotated(-90, 1, 0, 0);
	gluCylinder(quad, 0.02, 0.02, 0.7, 6, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslated(-9.0, 1.8, 1);
	glRotated(30, 1, 0, 0);
	glRotated(-90, 1, 0, 0);
	gluCylinder(quad, 0.02, 0.02, 0.7, 6, 1);
	glPopMatrix();
}

// Cajas, cubo
void cajas() {
	double cx[] = { 6.8, 7.6, -3.5, -9.2, 8.8, 1.5 };
	double cz[] = { 6.5, 7.2, -6.2, -6.5, 4.5, -6.4 };
	double ct[] = { 1.0, 0.8, 0.9, 1.1, 0.7, 0.8 };
	for (int i = 0; i < 6; i++) {
		glColor3ub(165 + i * 4, 125 + i * 3, 75);
		bloque(cx[i], ct[i] / 2, cz[i], ct[i], ct[i], ct[i]);
		glColor3ub(205, 185, 135);
		bloque(cx[i], ct[i] + 0.01, cz[i], ct[i] + 0.02, 0.02, 0.18);
	}

	// Cubo colores
	int r[] = { 220, 40, 240, 30, 250, 230 };
	int g[] = { 40, 160, 200, 90, 250, 120 };
	int b[] = { 40, 60, 40, 200, 250, 30 };
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			for (int k = 0; k < 3; k++) {
				int c = (i + j * 2 + k * 3) % 6;
				glColor3ub(r[c], g[c], b[c]);
				bloque(6.8 + (i - 1) * 0.16, 1.1 + j * 0.16, 6.5 + (k - 1) * 0.16, 0.15, 0.15, 0.15);
			}
		}
	}
}

void inicializarLuces() {
	GLfloat ambiente[] = { 0.16f, 0.14f, 0.12f, 1 };
	GLfloat lamp[] = { 1.0f, 0.82f, 0.55f, 1 };
	GLfloat foco[] = { 0.5f, 0.4f, 0.25f, 1 };
	GLfloat cero[] = { 0, 0, 0, 1 };

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);
	glDisable(GL_FOG);
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente);

	glLightfv(GL_LIGHT0, GL_AMBIENT, cero);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lamp);
	glLightfv(GL_LIGHT0, GL_SPECULAR, cero);
	glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.6f);
	glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.04f);
	glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.004f);

	glLightfv(GL_LIGHT1, GL_AMBIENT, cero);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, foco);
	glLightfv(GL_LIGHT1, GL_SPECULAR, cero);
	glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1);
	glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0);
	glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0);
}

// Pared
void pared(double x0, double z0, double x1, double z1, double alto, double nx, double nz) {
	double largo = sqrt((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1 - z0));
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturas[T_METAL]);
	glColor3ub(255, 255, 255);
	glBegin(GL_QUADS);
	glNormal3d(nx, 0, nz);
	glTexCoord2d(0, 0); glVertex3d(x0, 0, z0);
	glTexCoord2d(largo / 5, 0); glVertex3d(x1, 0, z1);
	glTexCoord2d(largo / 5, alto / 5); glVertex3d(x1, alto, z1);
	glTexCoord2d(0, alto / 5); glVertex3d(x0, alto, z0);
	glEnd();
	glDisable(GL_TEXTURE_2D);
}

void cuarto() {
	// Piso
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturas[T_PLACA]);
	glColor3ub(255, 255, 255);
	glBegin(GL_QUADS);
	glNormal3f(0, 1, 0);
	glTexCoord2f(0, 0); glVertex3f(-10, 0.01f, -8);
	glTexCoord2f(0, 4); glVertex3f(-10, 0.01f, 8);
	glTexCoord2f(5, 4); glVertex3f(10, 0.01f, 8);
	glTexCoord2f(5, 0); glVertex3f(10, 0.01f, -8);
	glEnd();
	glDisable(GL_TEXTURE_2D);

	pared(-10, -8, 10, -8, 8, 0, 1);
	pared(-10, 8, -10, -8, 8, 1, 0);
	pared(10, -8, 10, 8, 8, -1, 0);

	// Techo
	glColor3ub(70, 66, 60);
	glBegin(GL_QUADS);
	glNormal3f(0, -1, 0);
	glVertex3f(-10, 8, -8);
	glVertex3f(10, 8, -8);
	glVertex3f(10, 8, 8);
	glVertex3f(-10, 8, 8);
	glEnd();

	// Marco
	glColor3ub(150, 110, 40);
	bloque(-9.8, 4, 8, 0.5, 8, 0.5);
	bloque(9.8, 4, 8, 0.5, 8, 0.5);
	bloque(0, 7.8, 8, 20, 0.5, 0.5);
	glColor3ub(110, 100, 90);
	bloque(0, 7.0, 7.9, 19, 1.2, 0.3);
}

void repisas() {
	glColor3ub(120, 85, 55);
	for (int i = 0; i < 3; i++) {
		bloque(1, 1.5 + i * 1.7, -7.1, 16, 0.15, 1.6);
	}
	glColor3ub(90, 65, 45);
	for (int i = -3; i <= 4; i++) {
		if (i == -3 || i == 4 || i == 0) bloque(i * 2.3 - 0.0, 2.9, -7.1, 0.15, 5.8, 1.6);
	}

	// Coleccion
	for (int i = 0; i < 18; i++) {
		double x = -6 + (i % 6) * 2.6 + azar(i) * 0.6;
		double y = 1.58 + (i / 6) * 1.7;
		double z = -7.0 + azar(i + 30) * 0.4;
		int tipo = i % 6;
		glColor3ub(80 + (int)(azar(i + 1) * 175), 80 + (int)(azar(i + 2) * 175), 80 + (int)(azar(i + 3) * 175));
		glPushMatrix();
		glTranslated(x, y, z);
		if (tipo == 0) { glTranslated(0, 0.35, 0); glutSolidTeapot(0.4); }
		if (tipo == 1) { glTranslated(0, 0.35, 0); glutSolidSphere(0.35, 16, 12); }
		if (tipo == 2) { glTranslated(0, 0.4, 0); cilindro(0.25, 0.8, 14); }
		if (tipo == 3) { glTranslated(0, 0.15, 0); glRotated(90, 1, 0, 0); glutSolidTorus(0.1, 0.35, 8, 16); }
		if (tipo == 4) { glRotated(-90, 1, 0, 0); glutSolidCone(0.35, 0.9, 14, 4); }
		if (tipo == 5) {
			// Cubo colores
			for (int a = 0; a < 3; a++) {
				for (int b = 0; b < 3; b++) {
					glColor3ub(a == 1 ? 240 : 40, b == 1 ? 200 : 60, (a + b) % 2 ? 220 : 40);
					bloque((a - 1) * 0.2, 0.3 + (b - 1) * 0.2, 0.2, 0.19, 0.19, 0.6);
				}
			}
		}
		glPopMatrix();
	}
}

void mesa() {
	glColor3ub(95, 80, 70);
	bloque(-6.5, 1.6, -4, 2.6, 0.15, 1.8);
	glColor3ub(70, 60, 55);
	for (int i = -1; i <= 1; i += 2) {
		for (int j = -1; j <= 1; j += 2) {
			glPushMatrix();
			glTranslated(-6.5 + i * 1.1, 0.8, -4 + j * 0.7);
			cilindro(0.07, 1.6, 8);
			glPopMatrix();
		}
	}
	if (!wCubo) cuboColores(-5.8, 1.84, -3.5);
	if (!wPlanta && !ePlanta) {
		glPushMatrix();
		glTranslated(-6.5, 1.675, -4);
		planta();
		glPopMatrix();
	}
}

void lampara() {
	glColor3ub(30, 30, 30);
	glPushMatrix();
	glTranslated(0, 7.4, 0);
	cilindro(0.03, 1.2, 6);
	glPopMatrix();
	glColor3ub(50, 90, 60);
	glPushMatrix();
	glTranslated(0, 7.1, 0);
	glRotated(-90, 1, 0, 0);
	glutSolidCone(0.8, 0.6, 20, 2);
	glPopMatrix();
	glDisable(GL_LIGHTING);
	glColor3ub(255, 235, 180);
	glPushMatrix();
	glTranslated(0, 7.0, 0);
	glutSolidSphere(0.22, 12, 10);
	glPopMatrix();
	glEnable(GL_LIGHTING);
}

// Foquitos
void foquitos() {
	glDisable(GL_LIGHTING);
	for (int fila = 0; fila < 3; fila++) {
		double z = -6 + fila * 5;
		for (int i = 0; i <= 24; i++) {
			double f = i / 24.0;
			double x = -9.5 + f * 19;
			double y = 7.5 - sin(f * PI) * 0.9;
			float b = 0.6f + 0.4f * sin(tiempo * 3 + i * 1.7f + fila);
			if (i % 3 == 0) glColor3f(1.0f * b, 0.85f * b, 0.4f * b);
			else if (i % 3 == 1) glColor3f(1.0f * b, 0.55f * b, 0.25f * b);
			else glColor3f(0.95f * b, 0.95f * b, 0.75f * b);
			glPushMatrix();
			glTranslated(x, y, z);
			glutSolidSphere(0.08, 8, 6);
			glPopMatrix();
		}
	}
	glEnable(GL_LIGHTING);
}

// Sombra circular
void sombraDisco(double x, double z, double r) {
	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColor4f(0, 0, 0, 0.35f);
	glPushMatrix();
	glTranslated(x, 0.03, z);
	glRotated(-90, 1, 0, 0);
	gluDisk(quad, 0, r, 24, 1);
	glPopMatrix();
	glDisable(GL_BLEND);
	glEnable(GL_LIGHTING);
}

// Rayo escaneo
void rayoEscaneo(float x1, float y1, float z1, float x2, float y2, float z2) {
	float dx = x1 - x2, dy = y1 - y2, dz = z1 - z2;
	float dist = sqrt(dx * dx + dy * dy + dz * dz);
	double horiz = sqrt(dx * dx + dz * dz);
	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	glDepthMask(GL_FALSE);
	glPushMatrix();
	glTranslated(x2, y2, z2);
	glRotated(atan2(dx, dz) * 180 / PI, 0, 1, 0);
	glRotated(atan2(-dy, horiz) * 180 / PI, 1, 0, 0);
	if (colorEscaneo == 0) glColor4f(0.2f, 0.5f, 1.0f, 0.22f);
	else glColor4f(0.2f, 1.0f, 0.4f, 0.22f);
	glutSolidCone(0.55, dist, 20, 2);
	glPopMatrix();

	// Linea escaneo
	float h = 0.35f + sin(tiempo * 5) * 0.35f;
	if (colorEscaneo == 0) glColor4f(0.3f, 0.6f, 1.0f, 0.7f);
	else glColor4f(0.3f, 1.0f, 0.5f, 0.7f);
	glPushMatrix();
	glTranslated(x2, y2 - 0.35f + h, z2);
	glRotated(90, 1, 0, 0);
	glutSolidTorus(0.015, 0.4, 6, 24);
	glPopMatrix();
	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glEnable(GL_LIGHTING);
}

void iniciarVentana(int w, int h) {
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(55, (float)w / (float)h, 0.1, 120);
}

void dibujar() {
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	inicializarLuces();

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(0, camaraY, radio, 0, centroY, 0, 0, 1, 0);
	glRotated(angulo, 0, 1, 0);
	glTranslated(-CX, 0, -CZ);
	double a = angulo * PI / 180;
	double ojoX = CX - sin(a) * radio;
	double ojoZ = CZ + cos(a) * radio;

	GLfloat pos0[] = { 0, 6.8f, 0, 1 };
	GLfloat pos1[] = { -6, 6, -6, 1 };
	glLightfv(GL_LIGHT0, GL_POSITION, pos0);
	glLightfv(GL_LIGHT1, GL_POSITION, pos1);

	// Luz ojos
	glEnable(GL_LIGHT2);
	GLfloat pos2[] = { eveX6 - 1.2f, 3.6f, eveZ6, 1 };
	GLfloat ojo2[] = { eOjo[0] * 0.6f, eOjo[1] * 0.6f, eOjo[2] * 0.6f, 1 };
	GLfloat cero[] = { 0, 0, 0, 1 };
	glLightfv(GL_LIGHT2, GL_POSITION, pos2);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, ojo2);
	glLightfv(GL_LIGHT2, GL_AMBIENT, cero);
	glLightfv(GL_LIGHT2, GL_SPECULAR, cero);
	glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1);
	glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.3f);
	glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.1f);

	// Exterior
	glPushMatrix();
	glTranslated(0, -0.02, 0);
	suelo(texturas[T_ROCA], 30, 30);
	glPopMatrix();

	cuarto();
	repisas();
	mesa();
	lampara();
	foquitos();
	detalles6();
	muebles();
	cajas();

	sombraDisco(walleX6, walleZ6, 2.0);
	sombraDisco(eveX6, eveZ6, 1.0);
	walle(walleX6, 0, walleZ6, walleRot6, 0.78);

	// Ruta mascota
	double rutaX[] = { 8, 2, -5, -8.5, -8.5, -6.5, -3, 2, 7, 8.5, 8 };
	double rutaZ[] = { 6, 6.5, 6, 3, -2, -4.5, -5.8, -5.8, -4, 1, 6 };
	int tramo = (int)(tiempo / 2.5f) % 10;
	double p = fmod(tiempo, 2.5f) / 2.5f;
	double dx = rutaX[tramo + 1] - rutaX[tramo];
	double dz = rutaZ[tramo + 1] - rutaZ[tramo];
	cucaracha(rutaX[tramo] + dx * p, rutaZ[tramo] + dz * p, atan2(dx, dz) * 180 / PI);
	eve(eveX6, eveY6, eveZ6, eveRot6, 0.75);

	if (escaneo) rayoEscaneo(eveX6 - 0.9f, eveY6 + 3.3f, eveZ6 - 0.3f, 1.3f, 2.0f, -0.8f);

	fundido(alfa);
	glutSwapBuffers();
}

void flotar() {
	tiempo += 0.01f;
	eveY6 = 0.6f + sin(tiempo * 2) * 0.08f;
}

void orugas(float ax, float az) {
	float d = sqrt((walleX6 - ax) * (walleX6 - ax) + (walleZ6 - az) * (walleZ6 - az));
	wTacos += d * 2.8f;
	wRuedas += d * 210;
}

void salida(int t) {
	flotar();
	alfa += 0.013f;
	if (alfa < 1) glutTimerFunc(8, salida, 0);
}

// Final tranquilo
void fase9(int v) {
	flotar();
	wCabY = sin((tiempo - 27) * 1.8f) * 14;
	if (tiempo < 33) glutTimerFunc(8, fase9, 0);
	else glutTimerFunc(8, salida, 0);
}

// Eve toma planta
void fase8(int v) {
	flotar();
	escaneo = tiempo < 24.2f;
	eOjo[0] = suave(0.0f, 0.25f, 22, 22.6f, tiempo);
	eOjo[1] = suave(0.7f, 1.0f, 22, 22.6f, tiempo);
	eOjo[2] = suave(1.0f, 0.35f, 22, 22.6f, tiempo);
	eveX6 = suave(3.6f, 3.0f, 24, 25.5f, tiempo);
	eBrazoI = suave(0, -60, 24.2f, 25.6f, tiempo);
	if (tiempo > 26) {
		wPlanta = false;
		ePlanta = true;
		eBrazoI = suave(-60, -30, 26, 27, tiempo);
		brazosW(suave(-25, 10, 26, 27, tiempo), 0, 10, 0);
		eOjo[0] = suave(0.25f, 0.0f, 26.5f, 27.2f, tiempo);
		eOjo[1] = suave(1.0f, 0.7f, 26.5f, 27.2f, tiempo);
		eOjo[2] = suave(0.35f, 1.0f, 26.5f, 27.2f, tiempo);
		eOjoAlto = suave(1, 0.55f, 26.5f, 27.2f, tiempo);
		eCabX = suave(18, 5, 26, 27, tiempo);
	}
	if (tiempo < 27.5f) glutTimerFunc(8, fase8, 0);
	else glutTimerFunc(8, fase9, 0);
}

// Escaner planta
void fase7(int v) {
	flotar();
	float ax = walleX6, az = walleZ6;
	walleRot6 = suave(180, 61, 16.8f, 17.8f, tiempo);
	walleX6 = suave(-5.1f, -0.8f, 17.8f, 19.8f, tiempo);
	walleZ6 = suave(-1.8f, 0.6f, 17.8f, 19.8f, tiempo);
	if (tiempo > 19.8f) walleRot6 = suave(61, 90, 19.8f, 20.4f, tiempo);
	wBrazoD[0] = suave(0, -25, 20.4f, 21.2f, tiempo);
	wCabX = suave(0, -10, 20.4f, 21.2f, tiempo);
	eCabX = suave(0, 18, 20.6f, 21.2f, tiempo);
	colorEscaneo = 1;
	escaneo = tiempo > 21.2f;
	orugas(ax, az);
	if (tiempo < 22) glutTimerFunc(8, fase7, 0);
	else glutTimerFunc(8, fase8, 0);
}

// Cambia cubo, planta
void fase6(int v) {
	flotar();
	float ax = walleX6, az = walleZ6;
	walleRot6 = suave(90, 240.8f, 12.2f, 13.2f, tiempo);
	walleX6 = suave(-0.8f, -5.1f, 13.2f, 15.2f, tiempo);
	walleZ6 = suave(0.6f, -1.8f, 13.2f, 15.2f, tiempo);
	if (tiempo > 15.2f) walleRot6 = suave(240.8f, 180, 15.2f, 15.6f, tiempo);
	wBrazoD[0] = suave(-25, 0, 12, 12.6f, tiempo);
	wCabX = suave(-10, 0, 12, 12.6f, tiempo);
	if (tiempo > 15.8f) wCubo = false;
	if (tiempo > 16.4f) wPlanta = true;
	orugas(ax, az);
	if (tiempo < 16.8f) glutTimerFunc(8, fase6, 0);
	else glutTimerFunc(8, fase7, 0);
}

// Escaner cubo
void fase5(int v) {
	flotar();
	colorEscaneo = 0;
	escaneo = tiempo < 11.6f;
	eCabX = suave(0, 18, 8.6f, 9.2f, tiempo);
	if (tiempo > 11.6f) {
		eCabX = suave(18, 0, 11.6f, 12, tiempo);
		eCabY = sin((tiempo - 11.6f) * 8) * 10;
	}
	if (tiempo < 12.2f) glutTimerFunc(8, fase5, 0);
	else {
		eCabY = 0;
		glutTimerFunc(8, fase6, 0);
	}
}

// Eve revisa
void pasear() {
	// Estanteria
	eveX6 = suave(4, 3, 0, 2.6f, tiempo);
	eveZ6 = suave(1.5f, -4.8f, 0, 2.6f, tiempo);
	eveRot6 = suave(-90, -180, 0, 0.8f, tiempo);
	if (tiempo > 2.6f && tiempo < 3.8f) {
		eCabY = sin((tiempo - 2.6f) * 4) * 30;
		eCabX = 10;
	}

	// TV
	if (tiempo > 3.8f) {
		eveX6 = suave(3, 6.8f, 3.8f, 5.6f, tiempo);
		eveZ6 = suave(-4.8f, -3.8f, 3.8f, 5.6f, tiempo);
		eveRot6 = suave(-180, -230.2f, 3.8f, 4.6f, tiempo);
		eCabY = suave(eCabY, 0, 3.8f, 4.2f, tiempo);
		eCabX = suave(10, 0, 3.8f, 4.2f, tiempo);
	}
	if (tiempo > 5.6f && tiempo < 6.8f) eCabX = sin((tiempo - 5.6f) * 3) * 12;

	// Regresa
	if (tiempo > 6.8f) {
		eveX6 = suave(6.8f, 3.6f, 6.8f, 8, tiempo);
		eveZ6 = suave(-3.8f, 0.6f, 6.8f, 8, tiempo);
		eveRot6 = suave(-230.2f, -450, 6.8f, 8.4f, tiempo);
		eCabX = suave(eCabX, 0, 6.8f, 7.2f, tiempo);
	}
}

// Muestra cubo
void fase4(int v) {
	flotar();
	pasear();
	float ax = walleX6, az = walleZ6;
	walleRot6 = suave(180, 61, 4.2f, 5.2f, tiempo);
	walleX6 = suave(-5.1f, -0.8f, 5.2f, 7.2f, tiempo);
	walleZ6 = suave(-1.8f, 0.6f, 5.2f, 7.2f, tiempo);
	if (tiempo > 7.2f) walleRot6 = suave(61, 90, 7.2f, 7.8f, tiempo);
	wBrazoD[0] = suave(0, -25, 7.8f, 8.6f, tiempo);
	wCabX = suave(0, -10, 7.8f, 8.6f, tiempo);
	orugas(ax, az);
	if (tiempo < 8.6f) glutTimerFunc(8, fase4, 0);
	else glutTimerFunc(8, fase5, 0);
}

// Wall-E toma cubo
void fase1(int v) {
	flotar();
	pasear();
	float ax = walleX6, az = walleZ6;
	if (tiempo < 3) {
		walleX6 = suave(-1.5f, -5.1f, 0, 3, tiempo);
		walleZ6 = suave(2.5f, -1.8f, 0, 3, tiempo);
		walleRot6 = suave(200, 180, 0, 1, tiempo);
	}
	else {
		wBrazoD[0] = suave(10, 0, 3, 3.6f, tiempo);
		wPinza = 0.15f;
		if (tiempo > 3.8f) {
			wPinza = 0;
			wCubo = true;
		}
	}
	orugas(ax, az);
	if (tiempo < 4.2f) glutTimerFunc(8, fase1, 0);
	else glutTimerFunc(8, fase4, 0);
}

void entrada(int t) {
	alfa -= 0.013f;
	if (alfa > 0) glutTimerFunc(8, entrada, 0);
	else alfa = 0;
}

void inicio(int t) {
	glutTimerFunc(0, entrada, 0);
	glutTimerFunc(0, fase1, 0);
}

void teclado(int tecla, int x, int y) {
	switch (tecla) {
	case GLUT_KEY_UP: camaraY += 0.5f; break;
	case GLUT_KEY_DOWN: camaraY -= 0.5f; break;
	case GLUT_KEY_LEFT: angulo -= 2; break;
	case GLUT_KEY_RIGHT: angulo += 2; break;
	case GLUT_KEY_PAGE_UP: radio -= 1; break;
	case GLUT_KEY_PAGE_DOWN: radio += 1; break;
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
	glutCreateWindow("Escena 6 - La planta");
	quad = gluNewQuadric();
	poseEve();
	poseW(2);
	brazosW(10, 0, 10, 0);
	cargarImagenes();
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(0, inicio, 0);
	glutMainLoop();
	return 0;
}