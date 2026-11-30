#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "Texturas/RgbImage.h"

using namespace std;

#define PI 3.14159265
#define C_TAM 1.35
#define T_LEJANO 0
#define T_BASURA 1
#define T_PISO 2

GLuint texturas[3];
GLUquadric* quad;
float llamaCapsula = 0;
GLUquadric* quadTex;

#define CX 0
#define CZ 2

bool modoSombra = false;
GLfloat dirSol[4] = { -0.40f, 0.60f, 0.70f, 0.0f };
GLfloat colorPolvo[4] = { 0.42f, 0.31f, 0.21f, 1.0f };

// Camara fija
float camaraY = 9;
float radio = 38;
float angulo = -43;
float centroY = 6;

float tiempo = 0;
float alfa = 1;
float capY = 30;
float puerta = 0;
float eveX4 = 0, eveY4 = 2.7f, eveZ4 = 3.6f, eveRot4 = 0;
bool anillo = false;
float anilloX = 0, anilloY = 0, anilloZ = 0, anilloR = 1.6f;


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
	loadTexturesFromFile("Texturas/planetaLejano.bmp", T_LEJANO);
	loadTexturesFromFile("Texturas/basura.bmp", T_BASURA);
	loadTexturesFromFile("Texturas/piso.bmp", T_PISO);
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

// Cielo
void cielo(double camX, double camY, double camZ) {
	glPushMatrix();
	glTranslated(camX, camY, camZ);

	glPushMatrix();
	glScaled(0.45, 0.45, 0.45);
	estrellas();
	glRotated(67, 1, 0, 1);
	estrellas();
	glPopMatrix();

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturas[T_LEJANO]);
	glColor3ub(255, 255, 255);
	glPushMatrix();
	glTranslated(-125, 28, -58);
	glRotated(20, 0, 0, 1);
	esferaTex(5, 40, 60);
	glPopMatrix();
	glDisable(GL_TEXTURE_2D);

	glPopMatrix();
}
// Numero aleatorio
double azar(int n) {
	double v = sin(n * 12.9898) * 43758.5453;
	return v - floor(v);
}

// Pared polvo
void paredPolvo() {
	double radio = 57.0;
	int lados = 72;
	double alturas[] = { 0, 6, 13, 24 };
	float opacidad[] = { 0.88f, 0.75f, 0.40f, 0.0f };

	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	for (int b = 0; b < 3; b++) {
		glBegin(GL_QUAD_STRIP);
		for (int i = 0; i <= lados; i++) {
			double a = i * 2 * PI / lados;
			double x = cos(a) * radio;
			double z = sin(a) * radio;
			glColor4f(colorPolvo[0], colorPolvo[1], colorPolvo[2], opacidad[b + 1]);
			glVertex3d(x, alturas[b + 1], z);
			glColor4f(colorPolvo[0], colorPolvo[1], colorPolvo[2], opacidad[b]);
			glVertex3d(x, alturas[b], z);
		}
		glEnd();
	}

	glDisable(GL_CULL_FACE);
	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glEnable(GL_LIGHTING);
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

void niebla(float inicio, float fin) {
	glEnable(GL_FOG);
	glFogi(GL_FOG_MODE, GL_LINEAR);
	glFogfv(GL_FOG_COLOR, colorPolvo);
	glFogf(GL_FOG_START, inicio);
	glFogf(GL_FOG_END, fin);
}

// Transicion suave
float suave(float a, float b, float t0, float t1, float t) {
	if (t <= t0) return a;
	if (t >= t1) return b;
	float p = (t - t0) / (t1 - t0);
	p = p * p * (3 - 2 * p);
	return a + (b - a) * p;
}
// Sombra
void inicioSombra() {
	GLfloat negro[] = { 0, 0, 0, 0.7f };
	GLfloat m[16] = {
		1, 0, 0, 0,
		-dirSol[0] / dirSol[1], 0, -dirSol[2] / dirSol[1], 0,
		0, 0, 1, 0,
		0, 0, 0, 1 };

	modoSombra = true;
	glDisable(GL_COLOR_MATERIAL);
	glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, negro);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glPushMatrix();
	glTranslated(0, 0.02, 0);
	glMultMatrixf(m);
}

void finSombra() {
	glPopMatrix();
	glDisable(GL_BLEND);
	glEnable(GL_COLOR_MATERIAL);
	modoSombra = false;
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
// Planta
void planta() {
	glColor3ub(150, 145, 135);
	glPushMatrix();
	glTranslated(0, 0.17, 0);
	cilindro(0.22, 0.34, 16);
	glPopMatrix();
	glColor3ub(110, 70, 40);
	bloque(0, 0.33, 0, 0.36, 0.03, 0.36);

	// Tallo
	glColor3ub(70, 150, 50);
	glPushMatrix();
	glTranslated(0, 0.50, 0);
	cilindro(0.025, 0.36, 8);
	glPopMatrix();

	// Hojas
	glColor3ub(90, 190, 60);
	glPushMatrix();
	glTranslated(0.11, 0.66, 0);
	glRotated(-30, 0, 0, 1);
	glScaled(0.14, 0.03, 0.08);
	glutSolidSphere(1, 12, 8);
	glPopMatrix();
	glPushMatrix();
	glTranslated(-0.11, 0.70, 0);
	glRotated(30, 0, 0, 1);
	glScaled(0.14, 0.03, 0.08);
	glutSolidSphere(1, 12, 8);
	glPopMatrix();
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
	if (wPlanta && lado == 1) {
		glPushMatrix();
		glTranslated(0, -0.55, 0.85);
		glScaled(1.3, 1.3, 1.3);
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
// Detalles capsula
void detallesCapsula() {
	// Ventanas
	for (int i = 1; i < 6; i++) {
		glPushMatrix();
		glRotated(i * 60, 0, 1, 0);
		glTranslated(0, 7.2, 4.02);
		glColor3ub(40, 70, 110);
		gluDisk(quad, 0, 0.45, 20, 1);
		glColor3ub(120, 120, 128);
		glutSolidTorus(0.07, 0.5, 8, 20);
		glPopMatrix();
	}

	// Anillos casco
	glColor3ub(150, 150, 158);
	double anillos[] = { 3.6, 5.8, 9.6 };
	for (int i = 0; i < 3; i++) {
		glPushMatrix();
		glTranslated(0, anillos[i], 0);
		glRotated(90, 1, 0, 0);
		glutSolidTorus(0.06, 4.02, 6, 40);
		glPopMatrix();
	}

	// Remaches
	glColor3ub(90, 90, 96);
	for (int i = 0; i < 16; i++) {
		glPushMatrix();
		glRotated(i * 22.5, 0, 1, 0);
		glTranslated(0, 8.6, 4.06);
		glutSolidSphere(0.08, 6, 6);
		glPopMatrix();
	}

	// Modulos laterales
	for (int lado = -1; lado <= 1; lado += 2) {
		glColor3ub(170, 170, 178);
		bloque(lado * 4.15, 5.6, 0, 0.7, 2.4, 1.6);
		glColor3ub(60, 60, 66);
		bloque(lado * 4.52, 5.9, 0, 0.05, 1.2, 1.0);
		glColor3ub(90, 90, 96);
		glPushMatrix();
		glTranslated(lado * 4.15, 4.2, 0);
		glRotated(90, 1, 0, 0);
		glutSolidCone(0.35, 0.6, 12, 2);
		glPopMatrix();
	}

	// Escalera puerta
	glColor3ub(110, 110, 118);
	for (int lado = -1; lado <= 1; lado += 2) {
		glPushMatrix();
		glTranslated(lado * 1.9, 4.8, 4.95);
		cilindro(0.06, 4.6, 8);
		glPopMatrix();
	}

	// Antena parabolica
	glColor3ub(200, 200, 206);
	glPushMatrix();
	glTranslated(1.8, 12.0, 0.5);
	cilindro(0.06, 0.8, 8);
	glTranslated(0, 0.5, 0);
	glRotated(-60, 1, 0, 0);
	glutSolidCone(0.7, 0.3, 16, 2);
	glColor3ub(90, 90, 96);
	glutSolidSphere(0.1, 8, 8);
	glPopMatrix();

	// Refuerzos patas
	for (int i = 0; i < 4; i++) {
		glPushMatrix();
		glRotated(45 + i * 90, 0, 1, 0);
		glColor3ub(100, 100, 108);
		glPushMatrix();
		glTranslated(0, 1.4, 3.4);
		glRotated(75, 1, 0, 0);
		gluCylinder(quad, 0.12, 0.12, 2.0, 8, 1);
		glPopMatrix();
		glColor3ub(80, 80, 88);
		glPushMatrix();
		glTranslated(0, 1.9, 5.5);
		glutSolidSphere(0.3, 10, 10);
		glPopMatrix();
		glColor3ub(240, 210, 90);
		glPushMatrix();
		glTranslated(0, 0.85, 2.8);
		glutSolidSphere(0.15, 8, 8);
		glPopMatrix();
		glPopMatrix();
	}
}

// Pata
void pata(double ang) {
	glPushMatrix();
	glRotated(ang, 0, 1, 0);
	glColor3ub(120, 120, 128);
	glPushMatrix();
	glTranslated(0, 3.2, 3.6);
	glRotated(40, 1, 0, 0);
	gluCylinder(quad, 0.28, 0.2, 4.6, 12, 1);
	glPopMatrix();
	glColor3ub(80, 80, 88);
	glPushMatrix();
	glTranslated(0, 0.12, 7.1);
	cilindro(0.75, 0.24, 16);
	glPopMatrix();
	glPopMatrix();
}

// Capsula
void capsula(float abre) {
	// Casco
	glColor3ub(205, 205, 212);
	glPushMatrix();
	glTranslated(0, 2, 0);
	glRotated(-90, 1, 0, 0);
	gluCylinder(quad, 4, 4, 8, 40, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslated(0, 10, 0);
	glScaled(1, 0.6, 1);
	glutSolidSphere(4, 40, 20);
	glPopMatrix();

	// Base
	glColor3ub(150, 150, 158);
	glPushMatrix();
	glTranslated(0, 1, 0);
	glRotated(-90, 1, 0, 0);
	gluCylinder(quad, 2.6, 4, 1, 40, 1);
	gluDisk(quad, 0, 2.6, 40, 1);
	glPopMatrix();

	// Franjas
	glColor3ub(200, 80, 40);
	glPushMatrix();
	glTranslated(0, 8.6, 0);
	cilindro(4.04, 0.35, 40);
	glPopMatrix();
	glColor3ub(60, 60, 66);
	glPushMatrix();
	glTranslated(0, 2.2, 0);
	glRotated(90, 1, 0, 0);
	glutSolidTorus(0.25, 4, 12, 40);
	glPopMatrix();

	// Antena
	glColor3ub(90, 90, 96);
	glPushMatrix();
	glTranslated(0, 12.8, 0);
	cilindro(0.08, 1.4, 8);
	glPopMatrix();

	pata(45);
	pata(135);
	pata(225);
	pata(315);

	// Toberas
	glColor3ub(70, 70, 76);
	for (int i = 0; i < 3; i++) {
		glPushMatrix();
		glRotated(i * 120, 0, 1, 0);
		glTranslated(0, 1.0, 1.4);
		glRotated(90, 1, 0, 0);
		gluCylinder(quad, 0.4, 0.7, 0.6, 16, 1);
		glPopMatrix();
	}

	// Compuerta
	glColor3ub(185, 185, 194);
	bloque(0, 4.8, 4.1, 3.4, 5.0, 1.6);
	glColor3ub(15, 15, 20);
	bloque(0, 4.8, 4.91, 2.8, 4.4, 0.02);
	glColor3ub(200, 80, 40);
	glPushMatrix();
	glTranslated(0, 2.6, 4.98);
	glRotated(abre, 1, 0, 0);
	bloque(0, 2.2, 0, 2.8, 4.4, 0.12);
	glColor3ub(230, 230, 236);
	bloque(0, 2.2, 0.07, 2.2, 3.8, 0.02);
	glPopMatrix();

	detallesCapsula();

	// Luces llamas
	if (modoSombra) return;
	glDisable(GL_LIGHTING);
	float t = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
	if (sin(t * 6) > 0) glColor3ub(255, 40, 30);
	else glColor3ub(90, 20, 20);
	glPushMatrix();
	glTranslated(0, 13.6, 0);
	glutSolidSphere(0.22, 10, 10);
	glPopMatrix();
	glColor3ub(80, 255, 120);
	glPushMatrix();
	glTranslated(0, 7.6, 4.95);
	glutSolidSphere(0.15, 8, 8);
	glPopMatrix();

	if (llamaCapsula > 0.01f) {
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glDepthMask(GL_FALSE);
		float largo = llamaCapsula * (1 + 0.12f * sin(t * 40));
		for (int i = 0; i < 3; i++) {
			glPushMatrix();
			glRotated(i * 120, 0, 1, 0);
			glTranslated(0, 1.0, 1.4);
			glRotated(90, 1, 0, 0);
			glColor4f(0.9f, 0.95f, 1.0f, 0.85f);
			glutSolidCone(0.35, largo * 0.6, 12, 4);
			glColor4f(0.2f, 0.6f, 1.0f, 0.5f);
			glutSolidCone(0.6, largo, 12, 4);
			glPopMatrix();
		}
		glDepthMask(GL_TRUE);
		glDisable(GL_BLEND);
	}
	glEnable(GL_LIGHTING);
}
void cuboBasura(double x, double y, double z, double sx, double sy, double sz) {
	glPushMatrix();
	glTranslated(x, y, z);
	glScaled(sx, sy, sz);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texturas[T_BASURA]);
	glColor3f(1, 1, 1);

	double h = 0.5;
	glBegin(GL_QUADS);
	glNormal3f(0, 0, 1);
	glTexCoord2f(0, 0); glVertex3d(-h, -h, h);
	glTexCoord2f(1, 0); glVertex3d(h, -h, h);
	glTexCoord2f(1, 1); glVertex3d(h, h, h);
	glTexCoord2f(0, 1); glVertex3d(-h, h, h);

	glNormal3f(0, 0, -1);
	glTexCoord2f(1, 0); glVertex3d(-h, -h, -h);
	glTexCoord2f(1, 1); glVertex3d(-h, h, -h);
	glTexCoord2f(0, 1); glVertex3d(h, h, -h);
	glTexCoord2f(0, 0); glVertex3d(h, -h, -h);

	glNormal3f(0, 1, 0);
	glTexCoord2f(0, 1); glVertex3d(-h, h, -h);
	glTexCoord2f(0, 0); glVertex3d(-h, h, h);
	glTexCoord2f(1, 0); glVertex3d(h, h, h);
	glTexCoord2f(1, 1); glVertex3d(h, h, -h);

	glNormal3f(0, -1, 0);
	glTexCoord2f(0, 0); glVertex3d(-h, -h, -h);
	glTexCoord2f(1, 0); glVertex3d(h, -h, -h);
	glTexCoord2f(1, 1); glVertex3d(h, -h, h);
	glTexCoord2f(0, 1); glVertex3d(-h, -h, h);

	glNormal3f(1, 0, 0);
	glTexCoord2f(0, 0); glVertex3d(h, -h, -h);
	glTexCoord2f(1, 0); glVertex3d(h, h, -h);
	glTexCoord2f(1, 1); glVertex3d(h, h, h);
	glTexCoord2f(0, 1); glVertex3d(h, -h, h);

	glNormal3f(-1, 0, 0);
	glTexCoord2f(1, 0); glVertex3d(-h, -h, -h);
	glTexCoord2f(1, 1); glVertex3d(-h, -h, h);
	glTexCoord2f(0, 1); glVertex3d(-h, h, h);
	glTexCoord2f(0, 0); glVertex3d(-h, h, -h);
	glEnd();

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}

// Piramide cubos
void piramide(int lado, double s) {
	for (int nivel = 0; nivel < lado; nivel++) {
		int n = lado - nivel;
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				cuboBasura((i - (n - 1) / 2.0) * s * 0.97, (nivel + 0.5) * s, (j - (n - 1) / 2.0) * s * 0.97, s, s, s);
			}
		}
	}
}

void monticulo() {
	double s = C_TAM;

	// Primer nivel
	for (int i = -2; i <= 2; i++) {
		for (int j = -2; j <= 1; j++) {
			cuboBasura(i * s * 0.98, s * 0.5, j * s * 0.98, s, s, s);
		}
	}
	cuboBasura(-2 * s * 0.98, s * 0.5, 2 * s * 0.98, s, s, s);
	cuboBasura(-1 * s * 0.98, s * 0.5, 2 * s * 0.98, s, s, s);
	cuboBasura(1 * s * 0.98, s * 0.5, 2 * s * 0.98, s, s, s);
	cuboBasura(2 * s * 0.98, s * 0.5, 2 * s * 0.98, s, s, s);

	for (int i = -1; i <= 2; i++) {
		for (int j = -1; j <= 2; j++) {
			cuboBasura((i - 0.5) * s * 0.96, s * 1.5, (j - 0.5) * s * 0.96, s, s, s);
		}
	}
	for (int i = -1; i <= 1; i++) {
		for (int j = -1; j <= 1; j++) {
			cuboBasura(i * s * 0.95, s * 2.5, j * s * 0.95, s, s, s);
		}
	}
	for (int i = 0; i <= 1; i++) {
		for (int j = 0; j <= 1; j++) {
			cuboBasura((i - 0.5) * s * 0.94, s * 3.5, (j - 0.5) * s * 0.94, s, s, s);
		}
	}
	cuboBasura(0, s * 4.5, 0, s, s, s);

	// Torres chatarra
	double torresX[] = { -15, -18, 16, 20, -7, 9, -24, 24, -12, 13, -28, 28 };
	double torresZ[] = { -12, -6, -14, -5, -18, -16, -20, -18, -26, -27, -4, -10 };
	int alturas[] = { 18, 22, 19, 16, 24, 20, 17, 21, 23, 18, 15, 19 };
	for (int t = 0; t < 12; t++) {
		for (int h = 0; h < alturas[t]; h++) {
			cuboBasura(torresX[t], (h + 0.5) * s, torresZ[t], s * 1.15, s, s * 1.15);
			cuboBasura(torresX[t] + s * 0.9, (h + 0.5) * s, torresZ[t], s * 1.05, s, s * 1.05);
		}
	}

	cuboBasura(-6.0, s * 0.5, 4.0, s * 0.95, s * 0.95, s * 0.95);
	cuboBasura(-7.2, s * 0.5, 5.5, s * 0.90, s * 0.90, s * 0.90);
	cuboBasura(7.8, s * 0.5, 6.2, s * 0.90, s * 0.90, s * 0.90);
	cuboBasura(5.0, s * 0.5, 9.0, s * 0.92, s * 0.92, s * 0.92);
}

void basuraCercana() {
	double s = C_TAM;

	double montX[] = { -26, -31, -22, -4, 15, 29, 35, -18, -35, 37, 14, -7 };
	double montZ[] = { 7, -9, -27, -33, -31, -21, -3, 25, 21, 24, 40, 15 };
	int montLado[] = { 5, 6, 5, 6, 5, 6, 5, 4, 5, 4, 3, 3 };
	for (int k = 0; k < 12; k++) {
		glPushMatrix();
		glTranslated(montX[k], 0, montZ[k]);
		glRotated(azar(k) * 90, 0, 1, 0);
		piramide(montLado[k], s);
		glPopMatrix();
	}

	double sueltoX[] = { -10.5, -12.0, -9.0, 11.5, -3.5, -13.5, 13.0, -6.0, 8.0 };
	double sueltoZ[] = { 10.0, 1.5, -3.5, 1.0, -10.0, -9.0, -8.5, -24.0, -24.0 };
	int pisos[] = { 2, 3, 1, 3, 2, 2, 3, 2, 2 };
	for (int k = 0; k < 9; k++) {
		double t = s * (0.88 + 0.1 * azar(k * 3));
		for (int h = 0; h < pisos[k]; h++) {
			cuboBasura(sueltoX[k] + h * 0.15, (h + 0.5) * t, sueltoZ[k], t, t, t);
		}
	}

	// Llantas
	double llantaX[] = { -8.5, -16.0, -14.0, 14.0 };
	double llantaZ[] = { 8.5, 5.0, 13.5, -3.0 };
	int pila[] = { 2, 1, 3, 1 };
	glColor3ub(32, 32, 34);
	for (int k = 0; k < 4; k++) {
		for (int h = 0; h < pila[k]; h++) {
			glPushMatrix();
			glTranslated(llantaX[k], 0.22 + h * 0.44, llantaZ[k]);
			glRotated(90, 1, 0, 0);
			glutSolidTorus(0.22, 0.60, 10, 18);
			glPopMatrix();
		}
	}

	// Barriles
	double barrilX[] = { -10.0, 11.0, -6.5, 10.5 };
	double barrilZ[] = { -7.0, -10.5, 13.0, 5.5 };
	glColor3ub(120, 62, 30);
	for (int k = 0; k < 4; k++) {
		glPushMatrix();
		if (k == 3) {
			glTranslated(barrilX[k], 0.5, barrilZ[k]);
			glRotated(90, 0, 0, 1);
		}
		else {
			glTranslated(barrilX[k], 0.65, barrilZ[k]);
		}
		cilindro(0.5, 1.3, 16);
		glPopMatrix();
	}
}

// Basura lejana
void basuraLejana() {
	double s = C_TAM * 1.6;

	// Torres lejanas
	for (int t = 0; t < 60; t++) {
		double ang = (t + azar(t) * 0.6) * 2 * PI / 60;
		double rad = 66.0 + azar(t + 100) * 55.0;
		glPushMatrix();
		glTranslated(cos(ang) * rad, 0, sin(ang) * rad);
		glRotated(azar(t + 150) * 90, 0, 1, 0);
		int columnas = 3 + (int)(azar(t + 200) * 3);
		for (int c = 0; c < columnas; c++) {
			double cx = (azar(t * 7 + c) - 0.5) * s * 2.5;
			double cz = (azar(t * 11 + c) - 0.5) * s * 2.5;
			int alt = 8 + (int)(azar(t * 13 + c) * 14);
			for (int h = 0; h < alt; h++) {
				double ancho = s * (1.0 + 0.15 * azar(t * 17 + c * 5 + h));
				cuboBasura(cx, (h + 0.5) * s, cz, ancho, s, ancho);
			}
		}
		glPopMatrix();
	}

	// Montanas
	for (int m = 0; m < 40; m++) {
		double ang = (m + 0.5 + azar(m + 300) * 0.5) * 2 * PI / 40;
		double rad = 62.0 + azar(m + 400) * 45.0;
		glPushMatrix();
		glTranslated(cos(ang) * rad, 0, sin(ang) * rad);
		glRotated(azar(m + 450) * 90, 0, 1, 0);
		piramide(4 + (int)(azar(m + 500) * 4), s);
		glPopMatrix();
	}
}

void marcaLaser() {
	if (tiempo > 5.5f) return;
	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	glDepthMask(GL_FALSE);
	glLineWidth(2.5f);
	for (int i = 0; i < 3; i++) {
		float p = fmod(tiempo * 0.8f + i * 0.33f, 1.0f);
		float r = 0.6f + p * 4.8f;
		glColor4f(1.0f, 0.15f, 0.1f, (1 - p) * 0.85f);
		glBegin(GL_LINE_LOOP);
		for (int k = 0; k < 32; k++) {
			double a = k * 2 * PI / 32;
			glVertex3f((float)(cos(a) * r), 0.05f, (float)(sin(a) * r));
		}
		glEnd();
	}
	glLineWidth(1);
	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glEnable(GL_LIGHTING);
}

// Humo
void humo(float t0) {
	float p = (tiempo - t0) / 4.5f;
	if (p < 0 || p > 1) return;
	float tam = sin(p * PI);
	for (int i = 0; i < 30; i++) {
		double ang = i * 2 * PI / 30 + azar(i) * 0.4;
		double r = 3 + p * (8 + azar(i + 40) * 6);
		double y = 0.6 + p * (1.5 + azar(i + 80) * 3);
		double esc = tam * (1.2 + azar(i + 120) * 1.4);
		int gris = 120 + (int)(azar(i + 160) * 50);
		glPushMatrix();
		glColor3ub(gris, gris - 12, gris - 25);
		glTranslated(cos(ang) * r, y, sin(ang) * r);
		glScaled(esc, esc * 0.8, esc);
		glutSolidSphere(1, 12, 10);
		glPopMatrix();
	}
}

// Cubos rocas
void desparramados() {
	for (int i = 0; i < 60; i++) {
		double ang = azar(i + 1000) * 2 * PI;
		double r = 9 + azar(i + 1100) * 30;
		double x = cos(ang) * r;
		double z = sin(ang) * r;
		double dc = (x - 26) * (x - 26) + (z - 30) * (z - 30);
		double dw = (x + 12) * (x + 12) + (z + 11) * (z + 11);
		if (dc < 100 || dw < 16) continue;
		double t = C_TAM * (0.6 + azar(i + 1200) * 0.5);
		glPushMatrix();
		glTranslated(x, 0, z);
		glRotated(azar(i + 1300) * 90, 0, 1, 0);
		cuboBasura(0, t / 2, 0, t, t, t);
		if (azar(i + 1400) > 0.7) cuboBasura(0.1, t * 1.5, 0, t * 0.9, t, t * 0.9);
		glPopMatrix();
	}

	// Rocas enterradas
	for (int i = 0; i < 25; i++) {
		double ang = azar(i + 1500) * 2 * PI;
		double r = 10 + azar(i + 1600) * 32;
		double x = cos(ang) * r;
		double z = sin(ang) * r;
		double dc = (x - 26) * (x - 26) + (z - 30) * (z - 30);
		if (dc < 100) continue;
		double sx = 0.6 + azar(i + 1700) * 1.4;
		int c = 90 + (int)(azar(i + 1800) * 40);
		glColor3ub(c + 15, c, c - 15);
		glPushMatrix();
		glTranslated(x, -sx * 0.35, z);
		glRotated(azar(i + 1900) * 180, 0, 1, 0);
		glScaled(sx * 1.3, sx * 0.8, sx);
		glutSolidSphere(1, 8, 6);
		glPopMatrix();
	}
}

void objetosE4() {
	// Basura lugar
	glPushMatrix();
	glTranslated(0, 0, -34);
	monticulo();
	basuraCercana();
	glPopMatrix();

	desparramados();

	// Escondite Wall-E
	glPushMatrix();
	glTranslated(-10.3, 0, -9.5);
	glRotated(35, 0, 1, 0);
	piramide(3, C_TAM);
	glPopMatrix();

	if (capY < 150) {
		glPushMatrix();
		glTranslated(0, capY, 0);
		capsula(puerta);
		glPopMatrix();
	}
	if (tiempo > 8.4f) eve(eveX4, eveY4, eveZ4, eveRot4, 0.75);
	if (tiempo > 16.5f) walle(-13, 0, -12, 47 + sin(tiempo * 0.7f) * 8, 0.78);
}

void iniciarVentana(int w, int h) {
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(50, (float)w / (float)h, 0.5, 400);
}
// Luces
void inicializarLuces() {
	GLfloat ambiente[] = { 0.10f, 0.10f, 0.12f, 1 };
	GLfloat solAmb[] = { 0.08f, 0.08f, 0.09f, 1 };
	GLfloat solDif[] = { 1.00f, 0.95f, 0.85f, 1 };
	GLfloat solEsp[] = { 0.10f, 0.10f, 0.10f, 1 };
	GLfloat cero[] = { 0, 0, 0, 1 };

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glDisable(GL_LIGHT1);
	glDisable(GL_LIGHT2);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);

	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente);
	glLightfv(GL_LIGHT0, GL_AMBIENT, solAmb);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, solDif);
	glLightfv(GL_LIGHT0, GL_SPECULAR, solEsp);
	glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1);
	glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0);
	glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0);
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
	glMaterialfv(GL_FRONT, GL_SPECULAR, cero);
	glMateriali(GL_FRONT, GL_SHININESS, 128);
}

// Escaner Eve
void escaneo() {
	if (!anillo) return;
	glDisable(GL_LIGHTING);
	glColor3ub(90, 210, 255);
	for (int i = 0; i < 3; i++) {
		glPushMatrix();
		glTranslated(anilloX, anilloY + (i - 1) * 0.35, anilloZ);
		glRotated(90, 1, 0, 0);
		glutSolidTorus(0.03, anilloR - fabs(i - 1) * 0.15, 8, 40);
		glPopMatrix();
	}

	// Rayos ojos
	glBegin(GL_LINES);
	for (int i = 0; i < 16; i++) {
		double a = i * 2 * PI / 16;
		glVertex3d(eveX4 + sin(eveRot4 * PI / 180), eveY4 + 3.5, eveZ4 + cos(eveRot4 * PI / 180));
		glVertex3d(anilloX + cos(a) * anilloR, anilloY, anilloZ + sin(a) * anilloR);
	}
	glEnd();
	glEnable(GL_LIGHTING);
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
	glLightfv(GL_LIGHT0, GL_POSITION, dirSol);

	cielo(ojoX, camaraY, ojoZ);
	glClear(GL_DEPTH_BUFFER_BIT);

	niebla(50, 230);
	suelo(texturas[T_PISO], 84, 28);

	inicioSombra();
	objetosE4();
	finSombra();

	objetosE4();
	escaneo();
	basuraLejana();
	glDisable(GL_FOG);
	paredPolvo();
	marcaLaser();
	humo(5);
	humo(15);

	fundido(alfa);
	glutSwapBuffers();
}

// Vuelo Eve
void vuelo() {
	tiempo += 0.032f;
	capY = (tiempo - 15) * (tiempo - 15) * 1.6f;
	float a = (tiempo - 16) * 0.7f;
	float r = suave(0, 9, 16, 18, tiempo);
	eveX4 = sin(a) * r;
	eveZ4 = 10.5f * (1 - r / 9) + cos(a) * r;
	eveY4 = 2.5f + sin(a * 2) * 0.6f;
	eveRot4 = a * 180 / PI + 90;
	eCabY = 0;
	eCabX = suave(-25, 15, 16, 17, tiempo);
	eBrazoI = suave(0, 35, 16, 17.5f, tiempo);
	eBrazoD = eBrazoI;
	wCabY = sin(tiempo * 1.1f) * 25;
	wCabX = -6 + sin(tiempo * 0.8f) * 4;

	// Escanea al frente
	float rad = eveRot4 * PI / 180;
	anillo = tiempo > 17;
	anilloX = eveX4 + sin(rad) * 4;
	anilloZ = eveZ4 + cos(rad) * 4;
	anilloR = 1.2f;
	anilloY = 0.2f + (sin(tiempo * 2) + 1) * 0.5f;
}

void salida(int t) {
	vuelo();
	alfa += 0.04f;
	if (alfa < 1) glutTimerFunc(8, salida, 0);
}

void fase7(int v) {
	vuelo();
	if (tiempo < 26) glutTimerFunc(8, fase7, 0);
	else glutTimerFunc(8, salida, 0);
}

// Capsula despega
void fase6(int v) {
	tiempo += 0.032f;
	capY = (tiempo - 15) * (tiempo - 15) * 1.6f;
	llamaCapsula = 4;
	eveY4 = suave(0.6f, 2.5f, 14, 16, tiempo);
	if (tiempo < 16) glutTimerFunc(8, fase6, 0);
	else glutTimerFunc(8, fase7, 0);
}

// Eve sube
void fase5(int v) {
	tiempo += 0.032f;
	eveY4 = suave(0.6f, 2.5f, 14, 16, tiempo);
	eCabY = suave(eCabY, 0, 14, 14.5f, tiempo);
	eCabX = suave(0, -25, 14, 15, tiempo);
	if (tiempo < 15) glutTimerFunc(8, fase5, 0);
	else glutTimerFunc(8, fase6, 0);
}

// Eve explora
void fase4(int v) {
	tiempo += 0.032f;
	eveY4 = 0.6f + sin((tiempo - 11) * 2) * 0.08f;
	eCabY = sin((tiempo - 11) * 1.6f) * 55;
	eOjoAlto = 1;
	if (tiempo > 12.6f && tiempo < 12.8f) eOjoAlto = 0.2f;
	puerta = suave(126, 0, 12.5f, 14, tiempo);
	if (tiempo < 14) glutTimerFunc(8, fase4, 0);
	else glutTimerFunc(8, fase5, 0);
}

// Eve sale
void fase3(int v) {
	tiempo += 0.032f;
	eveZ4 = suave(3.6f, 10.5f, 8.5f, 11, tiempo);
	eveY4 = suave(2.7f, 0.6f, 9.2f, 11, tiempo);
	if (tiempo < 11) glutTimerFunc(8, fase3, 0);
	else glutTimerFunc(8, fase4, 0);
}

// Abre compuerta
void fase2(int v) {
	tiempo += 0.032f;
	capY = 0;
	llamaCapsula = 0;
	puerta = suave(0, 126, 6.5f, 8.5f, tiempo);
	if (tiempo < 8.5f) glutTimerFunc(8, fase2, 0);
	else glutTimerFunc(8, fase3, 0);
}

// Capsula aterriza
void fase1(int v) {
	tiempo += 0.032f;
	float p = 1 - tiempo / 6;
	capY = 30 * p * p;
	llamaCapsula = 1.5f + 2.5f * p;
	if (tiempo < 6) glutTimerFunc(8, fase1, 0);
	else glutTimerFunc(8, fase2, 0);
}

void entrada(int t) {
	alfa -= 0.04f;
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
	glutCreateWindow("Escena 4 - Llega Eve");
	quad = gluNewQuadric();
	quadTex = gluNewQuadric();
	gluQuadricTexture(quadTex, GL_TRUE);
	poseEve();
	poseW(2);
	cargarImagenes();
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(0, inicio, 0);
	glutMainLoop();
	return 0;
}