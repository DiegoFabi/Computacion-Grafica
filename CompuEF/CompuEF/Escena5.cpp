#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "Texturas/RgbImage.h"

using namespace std;

#define PI 3.14159265
#define T_LEJANO 0
#define T_BASURA 1
#define T_ASFALTO 2

GLuint texturas[3];
GLUquadric* quad;
GLUquadric* quadTex;

#define CX 0
#define CZ 1

bool modoSombra = false;
GLfloat dirSol[4] = { -0.40f, 0.60f, 0.70f, 0.0f };
GLfloat colorPolvo[4] = { 0.40f, 0.34f, 0.28f, 1.0f };

// Camara fija
float camaraY = 9;
float radio = 25.3f;
float angulo = -9;
float centroY = 2.5f;

float tiempo = 0;
float alfa = 1;
float walleX5 = -5.5f, walleZ5 = 19.5f, walleRot5 = 180;
float eveBase = 12;
bool anillo = false;
float anilloX = 0, anilloY = 0, anilloZ = 0, anilloR = 1.5f;
float eveX5 = 0, eveY5 = 12, eveZ5 = -4, eveRot5 = 180;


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
	loadTexturesFromFile("Texturas/asfalto.bmp", T_ASFALTO);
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
float wCaja = 0;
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
	glTranslated(0, 3.50 - wCaja * 3.0, -0.05);
	glScaled(1 - wCaja * 0.15, 1 - wCaja * 0.15, 1 - wCaja * 0.15);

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
	glTranslated(lado * 1.78, 2.25, 0.35 - wCaja * 1.6);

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
void edificio(double x, double z, double w, double h, double d, int n) {
	int tono = (int)(azar(n) * 50);
	bool roto = azar(n + 9) > 0.55;
	double alto = h;
	if (roto) alto = h * 0.55;
	glColor3ub(150 + tono, 130 + tono, 105 + tono / 2);
	bloque(x, alto / 2, z, w, alto, d);

	// Ventanas
	double cara = x - w / 2 - 0.03;
	if (x < 0) cara = x + w / 2 + 0.03;
	for (double y = 2.5; y < alto - 1.2; y += 2.6) {
		for (double k = -d / 2 + 1.2; k < d / 2 - 0.8; k += 2.2) {
			if (azar(n * 31 + (int)(y * 7) + (int)(k * 13)) > 0.85) glColor3ub(110, 75, 45);
			else glColor3ub(28, 30, 36);
			bloque(cara, y, z + k, 0.08, 1.4, 1.1);
		}
	}

	if (roto) {
		// Pisos rotos
		glColor3ub(130 + tono, 112 + tono, 90);
		for (int i = 0; i < 5; i++) {
			double bx = x + (azar(n * 5 + i) - 0.5) * w * 0.7;
			double bz = z + (azar(n * 7 + i) - 0.5) * d * 0.7;
			double bh = 1 + azar(n * 11 + i) * h * 0.25;
			bloque(bx, alto + bh / 2, bz, w * 0.3, bh, d * 0.3);
		}
		// Losa caida
		glPushMatrix();
		glTranslated(x, alto + 0.3, z);
		glRotated(18, 1, 0, 1);
		bloque(0, 0, 0, w * 0.8, 0.5, d * 0.7);
		glPopMatrix();
		// Hueco
		glColor3ub(20, 18, 16);
		bloque(cara, alto * 0.45, z, 0.12, 3, 3.5);
		// Escombros
		glColor3ub(110 + tono, 95 + tono, 80);
		double lado = 1;
		if (x < 0) lado = -1;
		for (int i = 0; i < 8; i++) {
			double s = 0.4 + azar(n * 13 + i) * 0.8;
			bloque(cara - lado * (0.6 + azar(n * 17 + i) * 2), s / 2, z + (azar(n * 19 + i) - 0.5) * d, s, s, s);
		}
	}
	else if (azar(n + 5) > 0.6) {
		// Techo roto
		glColor3ub(120 + tono, 105 + tono, 85);
		glPushMatrix();
		glTranslated(x, alto + 0.6, z);
		glRotated(12, 0, 0, 1);
		bloque(0, 0, 0, w * 0.7, 1.2, d * 0.6);
		glPopMatrix();
	}
}

void farol(double x, double z, int lado) {
	glColor3ub(70, 72, 76);
	glPushMatrix();
	glTranslated(x, 3, z);
	cilindro(0.12, 6, 10);
	glPopMatrix();
	bloque(x - lado * 0.8, 5.9, z, 1.6, 0.12, 0.12);
	glColor3ub(90, 90, 80);
	bloque(x - lado * 1.5, 5.75, z, 0.6, 0.25, 0.4);
}

// Llanta rin
void llanta(double x, double z) {
	glPushMatrix();
	glTranslated(x, 0.42, z);
	glRotated(90, 0, 1, 0);
	glColor3ub(25, 25, 25);
	glutSolidTorus(0.14, 0.3, 8, 16);
	glColor3ub(150, 150, 155);
	gluDisk(quad, 0, 0.2, 12, 1);
	glPopMatrix();
}

void auto5(double x, double z, double giro, int color, bool volcado) {
	glPushMatrix();
	glTranslated(x, 0, z);
	glRotated(giro, 0, 1, 0);
	glScaled(1.5, 1.5, 1.5);
	if (volcado) {
		glTranslated(0, 1.9, 0);
		glRotated(180, 0, 0, 1);
	}

	// Carroceria
	if (color == 0) glColor3ub(140, 60, 38);
	if (color == 1) glColor3ub(60, 85, 110);
	if (color == 2) glColor3ub(150, 135, 60);
	bloque(0, 0.75, 0, 2.0, 0.7, 4.2);
	bloque(0, 1.4, -0.2, 1.8, 0.65, 2.2);

	// Vidrios
	glColor3ub(35, 45, 55);
	bloque(0, 1.45, 0.92, 1.6, 0.5, 0.05);
	bloque(0, 1.45, -1.32, 1.6, 0.5, 0.05);
	bloque(0.91, 1.45, -0.2, 0.05, 0.45, 1.9);
	bloque(-0.91, 1.45, -0.2, 0.05, 0.45, 1.9);

	// Parachoques
	glColor3ub(90, 90, 95);
	bloque(0, 0.5, 2.15, 2.1, 0.25, 0.15);
	bloque(0, 0.5, -2.15, 2.1, 0.25, 0.15);

	// Faros
	glColor3ub(220, 210, 160);
	glPushMatrix();
	glTranslated(0.65, 0.8, 2.12);
	glutSolidSphere(0.14, 8, 8);
	glTranslated(-1.3, 0, 0);
	glutSolidSphere(0.14, 8, 8);
	glPopMatrix();
	glColor3ub(170, 30, 25);
	bloque(0.7, 0.8, -2.12, 0.3, 0.15, 0.05);
	bloque(-0.7, 0.8, -2.12, 0.3, 0.15, 0.05);

	// Oxido
	glColor3ub(110, 60, 30);
	bloque(0.5, 0.75, 1.0, 0.8, 0.4, 0.05);
	bloque(-1.01, 0.7, -0.8, 0.05, 0.35, 1.2);

	llanta(1.0, 1.35);
	llanta(-1.0, 1.35);
	llanta(1.0, -1.35);
	llanta(-1.0, -1.35);
	glPopMatrix();
}

void calle() {
	// Banquetas
	glColor3ub(120, 115, 105);
	bloque(-8.5, 0.12, 0, 3, 0.25, 180);
	bloque(8.5, 0.12, 0, 3, 0.25, 180);

	// Lineas
	glColor3ub(170, 150, 80);
	for (int i = -14; i <= 14; i++) {
		bloque(0, 0.02, i * 6, 0.25, 0.03, 3);
	}
}

void ciudad() {
	for (int i = 0; i < 9; i++) {
		double z = -60 + i * 15;
		edificio(-16, z, 10, 12 + azar(i) * 26, 12, i);
		edificio(16, z + 4, 10, 12 + azar(i + 20) * 26, 12, i + 20);
	}
	for (int i = -3; i <= 3; i++) {
		farol(-7.2, i * 14, -1);
		farol(7.2, i * 14 + 7, 1);
	}
	auto5(5, -12, 15, 0, false);
	auto5(-5.5, 14, -8, 1, false);
	auto5(6, 3, 170, 2, true);
	auto5(-5, -28, 30, 0, false);

	cuboBasura(-6, 0.6, 6, 1.2, 1.2, 1.2);
	cuboBasura(-6.3, 1.8, 6.2, 1.1, 1.1, 1.1);
	cuboBasura(6.2, 0.6, 9, 1.2, 1.2, 1.2);
	cuboBasura(-5.5, 0.6, -15, 1.2, 1.2, 1.2);

	// Mas basura
	for (int i = 0; i < 22; i++) {
		double bx = 6.2 + azar(i + 900) * 2.5;
		if (i % 2 == 0) bx = -bx;
		double bz = -40 + i * 3.6 + azar(i + 910) * 2;
		if (bz > 0 && bz < 20 && bx < 0 && bx > -7) continue;
		int pisos = 1 + (int)(azar(i + 920) * 3);
		for (int h = 0; h < pisos; h++) {
			cuboBasura(bx, 0.6 + h * 1.15, bz, 1.15, 1.15, 1.15);
		}
	}
	glPushMatrix();
	glTranslated(-7, 0, -8);
	piramide(3, 1.2);
	glPopMatrix();
	glPushMatrix();
	glTranslated(6.5, 0, -24);
	piramide(3, 1.2);
	glPopMatrix();
}

void horizonte() {
	glColor3ub(110, 98, 85);
	bloque(6, 14.5, -72, 12, 29, 12);
}

void personajesE5() {
	walle(walleX5, 0, walleZ5, walleRot5, 0.78);
	eve(eveX5, eveY5, eveZ5, eveRot5, 0.75);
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
		glVertex3d(eveX5 + sin((eveRot5 + eCabY) * PI / 180), eveY5 + 3.5, eveZ5 + cos((eveRot5 + eCabY) * PI / 180));
		glVertex3d(anilloX + cos(a) * anilloR, anilloY, anilloZ + sin(a) * anilloR);
	}
	glEnd();
	glEnable(GL_LIGHTING);
}

// Humo auto
void humoAuto() {
	for (int k = 0; k < 6; k++) {
		double p = fmod(tiempo * 0.12 + k / 6.0, 1.0);
		double dx = sin(k * 2.3 + p * 3) * 1.8 * p;
		double dz = cos(k * 1.7 + p * 2) * 1.4 * p;
		double tam = (0.5 + p * 1.6) * (1 - p);
		int gris = 70 + (int)(p * 100);
		glColor3ub(gris, gris, gris);
		glPushMatrix();
		glTranslated(-5 + dx + p * 1.5, 2 + p * 14, -28 + dz);
		glutSolidSphere(tam, 10, 8);
		glPopMatrix();
	}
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

	niebla(45, 210);
	suelo(texturas[T_ASFALTO], 16, 16);
	calle();

	inicioSombra();
	ciudad();
	personajesE5();
	finSombra();

	ciudad();
	personajesE5();
	escaneo();
	humoAuto();
	horizonte();
	glDisable(GL_FOG);
	paredPolvo();

	fundido(alfa);
	glutSwapBuffers();
}

void flotar() {
	tiempo += 0.014f;
	eveY5 = eveBase + sin(tiempo * 2) * 0.1f;
}

// Mover Wall-E
void mover(float x, float z) {
	float d = sqrt((x - walleX5) * (x - walleX5) + (z - walleZ5) * (z - walleZ5));
	walleX5 = x;
	walleZ5 = z;
	wTacos += d * 2.8f;
	wRuedas += d * 210;
}

void salida(int t) {
	flotar();
	wCabY = sin(tiempo * 1.5f) * 10;
	alfa += 0.018f;
	if (alfa < 1) glutTimerFunc(8, salida, 0);
}

// Wall-E gira
void fase10(int v) {
	flotar();
	float antes = walleRot5;
	walleRot5 = suave(180, 540, 32, 33.6f, tiempo);
	wRuedas += (walleRot5 - antes) * 2;
	eCabY = sin(tiempo * 2) * 8;
	eOjoAlto = 0.55f;
	wCabX = -5;
	wCabY = sin(tiempo * 1.5f) * 10;
	if (tiempo < 36.5f) glutTimerFunc(8, fase10, 0);
	else glutTimerFunc(8, salida, 0);
}

// Eve saluda
void fase9(int v) {
	flotar();
	eBrazoD = suave(0, -150, 29, 29.7f, tiempo);
	eAbreD = 15 + sin(tiempo * 9) * 15 * suave(0, 1, 29.3f, 29.7f, tiempo);
	eOjoAlto = suave(0.75f, 0.5f, 29, 29.5f, tiempo);
	wBrazoD[0] = suave(-48, 10, 30, 30.8f, tiempo);
	wBrazoD[1] = suave(-28, 0, 30, 30.8f, tiempo);
	wBrazoI[0] = suave(12, 10, 30, 30.8f, tiempo);
	wBrazoI[1] = suave(-18, 0, 30, 30.8f, tiempo);
	if (tiempo > 31.5f) {
		eBrazoD = suave(-150, 0, 31.5f, 32, tiempo);
		eAbreD = 0;
	}
	if (tiempo < 32) glutTimerFunc(8, fase9, 0);
	else glutTimerFunc(8, fase10, 0);
}

// Wall-E saluda
void fase8(int v) {
	flotar();
	float s = suave(0, 1, 26, 26.8f, tiempo);
	wBrazoI[0] = 10 + (12 - 10) * s;
	wBrazoI[1] = (-18) * s;
	wBrazoI[2] = 10 + (28 - 10) * s;
	wBrazoI[3] = -15 * s;
	wBrazoD[0] = 10 + (-48 - 10) * s;
	wBrazoD[1] = (-28 + sin(tiempo * 9) * 18) * s;
	wBrazoD[2] = -10 + (-15 + 10) * s;
	wBrazoD[3] = 25 * s;
	wCabY = suave(0, 10, 26, 26.6f, tiempo);
	eCabY = suave(eCabY, 12, 26, 27, tiempo);
	if (tiempo < 29) glutTimerFunc(8, fase8, 0);
	else glutTimerFunc(8, fase9, 0);
}

// Wall-E saca ojos
void fase7(int v) {
	flotar();
	wCaja = suave(1, 0.6f, 24, 25, tiempo);
	if (tiempo > 25.2f) wCaja = suave(0.6f, 0, 25.2f, 26, tiempo);
	wCabX = suave(10, -5, 24, 25, tiempo);
	wCabY = sin(tiempo * 3) * 12 * (1 - suave(0, 1, 25.2f, 26, tiempo));
	eCabX = suave(10, 0, 24, 24.6f, tiempo);
	brazosW(10, 0, 10, 0);
	if (tiempo < 26) glutTimerFunc(8, fase7, 0);
	else glutTimerFunc(8, fase8, 0);
}

// Escaneo, Wall-E escondido
void fase6(int v) {
	flotar();
	eBrazoI = suave(-80, 0, 16, 17, tiempo);
	eBrazoD = eBrazoI;
	eveZ5 = suave(-4, -0.5f, 16.3f, 17.8f, tiempo);
	eOjoAlto = suave(1, 0.75f, 16, 17, tiempo);
	eCabX = suave(0, 10, 17.5f, 18, tiempo);
	wCaja = suave(0, 1, 17.6f, 18.4f, tiempo);
	wCabX = suave(22, 10, 17.6f, 18.4f, tiempo);
	brazosW(suave(22, 10, 17.6f, 18.4f, tiempo), suave(10, 0, 17.6f, 18.4f, tiempo), 10, 0);
	anillo = tiempo > 18.3f && tiempo < 23.2f;
	anilloX = walleX5;
	anilloZ = walleZ5;
	anilloR = 2.6f;
	anilloY = 2.6f - sin((tiempo - 18.3f) * 1.3f) * 2.3f;
	if (tiempo < 24) glutTimerFunc(8, fase6, 0);
	else glutTimerFunc(8, fase7, 0);
}

// Wall-E asustado
void fase5(int v) {
	flotar();
	wCabX = suave(0, 22, 13.5f, 14.2f, tiempo);
	brazosW(suave(8, 22, 13.5f, 14.2f, tiempo), suave(0, 10, 13.5f, 14.2f, tiempo), 10, 0);
	float z = suave(6, 7.2f, 13.7f, 15, tiempo);
	float antes = walleZ5;
	walleZ5 = z;
	wTacos -= fabs(z - antes) * 2.8f;
	wRuedas -= fabs(z - antes) * 210;
	if (tiempo < 16) glutTimerFunc(8, fase5, 0);
	else glutTimerFunc(8, fase6, 0);
}

// Eve defensiva
void fase4(int v) {
	flotar();
	eveRot5 = suave(180, 360, 12, 13, tiempo);
	eCabY = suave(eCabY, 0, 12, 12.4f, tiempo);
	eBrazoI = suave(0, -80, 12.2f, 13.2f, tiempo);
	eBrazoD = eBrazoI;
	wCabY = 0;
	if (tiempo < 13.5f) glutTimerFunc(8, fase4, 0);
	else glutTimerFunc(8, fase5, 0);
}

// Wall-E sale
void fase3(int v) {
	flotar();
	eCabY = sin((tiempo - 4) * 1.2f) * 60;
	if (tiempo > 9) anillo = false;
	else {
		float rad = (eveRot5 + eCabY) * PI / 180;
		anilloX = eveX5 + sin(rad) * 5;
		anilloZ = eveZ5 + cos(rad) * 5;
		anilloY = 0.3f + (sin((tiempo - 4) * 3) + 1) * 0.6f;
	}
	walleRot5 = suave(180, 90, 8, 8.4f, tiempo);
	walleRot5 = suave(walleRot5, 180, 9.6f, 10, tiempo);
	if (tiempo < 9.8f) mover(suave(-5.5f, -1, 8.4f, 9.6f, tiempo), 19.5f);
	else mover(-1, suave(19.5f, 6, 10, 11.8f, tiempo));
	wCabX = suave(-5, 0, 8, 8.5f, tiempo);
	wCabY = sin(tiempo * 2) * 8;
	if (tiempo < 12) glutTimerFunc(8, fase3, 0);
	else glutTimerFunc(8, fase4, 0);
}

// Eve explora
void fase2(int v) {
	flotar();
	eCabY = sin((tiempo - 4) * 1.2f) * 60;
	float rad = (eveRot5 + eCabY) * PI / 180;
	anillo = true;
	anilloX = eveX5 + sin(rad) * 5;
	anilloZ = eveZ5 + cos(rad) * 5;
	anilloR = 1.4f;
	anilloY = 0.3f + (sin((tiempo - 4) * 3) + 1) * 0.6f;
	wCabY = 25 + sin(tiempo * 1.5f) * 15;
	wCabX = suave(10, -5, 4, 5, tiempo);
	if (tiempo < 8) glutTimerFunc(8, fase2, 0);
	else glutTimerFunc(8, fase3, 0);
}

// Eve baja
void fase1(int v) {
	flotar();
	eveBase = suave(12, 0.6f, 0, 3.5f, tiempo);
	eCabX = suave(-20, 0, 2.5f, 4, tiempo);
	wCabX = 10;
	wCabY = sin(tiempo * 1.5f) * 20;
	if (tiempo < 4) glutTimerFunc(8, fase1, 0);
	else glutTimerFunc(8, fase2, 0);
}

void entrada(int t) {
	alfa -= 0.018f;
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
	glutCreateWindow("Escena 5 - Wall-E y Eve se conocen");
	quad = gluNewQuadric();
	quadTex = gluNewQuadric();
	gluQuadricTexture(quadTex, GL_TRUE);
	poseEve();
	poseW(2);
	brazosW(8, 0, 10, 0);
	cargarImagenes();
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(0, inicio, 0);
	glutMainLoop();
	return 0;
}