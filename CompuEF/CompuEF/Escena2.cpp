#include <GL/glut.h>
#include <math.h>
#include <iostream>
#include "Texturas/RgbImage.h"

using namespace std;

#define PI 3.14159265
#define T_LEJANO 0
#define T_BASURA 1
#define T_PISO 2

GLuint texturas[3];
GLUquadric* quad;
GLUquadric* quadTex;

#define C_TAM 1.35
#define CX 0
#define CZ 5

bool modoSombra = false;
GLfloat dirSol[4] = { -0.40f, 0.60f, 0.70f, 0.0f };
GLfloat colorPolvo[4] = { 0.42f, 0.31f, 0.21f, 1.0f };

// Camara fija
float camaraY = 5.5f;
float radio = 20;
float angulo = -45;
float centroY = 2.2f;

float tiempo = 0;
float alfa = 1;
float walleX = 0, walleZ = 12;
float walleRot = 180;
bool wTapa = false;
bool guardado = false;
float wPuerta = 0;
float giroTapa = 0;
float cuboY = 0.68f, cuboZ = 10.1f;
float hombroX = 10, hombroZ = 0, codo = 10, muneca = 0;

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

	// Torres medias
	for (int t = 0; t < 22; t++) {
		double ang = (t + azar(t + 600) * 0.6) * 2 * PI / 22;
		if (sin(ang) > 0.75) continue;
		double rad = 34.0 + azar(t + 610) * 16.0;
		glPushMatrix();
		glTranslated(cos(ang) * rad, 0, sin(ang) * rad);
		glRotated(azar(t + 620) * 90, 0, 1, 0);
		for (int c = 0; c < 2; c++) {
			int alt = 8 + (int)(azar(t * 3 + c + 630) * 9);
			for (int h = 0; h < alt; h++) {
				cuboBasura(c * C_TAM * 1.1, (h + 0.5) * C_TAM * 1.2, 0, C_TAM * 1.2, C_TAM * 1.2, C_TAM * 1.2);
			}
		}
		glPopMatrix();
	}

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

	// Compuerta abierta
	if (wPuerta > 0.01f) {
		glColor3ub(25, 22, 20);
		bloque(0, -0.2, 1.41, 2.6, 1.7, 0.03);
		glPushMatrix();
		glTranslated(0, -1.05, 1.44);
		glRotated(wPuerta * 100, 1, 0, 0);
		glColor3ub(205, 155, 40);
		bloque(0, 0.85, 0, 2.7, 1.7, 0.08);
		glColor3ub(135, 72, 32);
		bloque(0.6, 0.9, 0.05, 0.8, 0.6, 0.02);
		glPopMatrix();
	}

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
	if (wTapa && lado == 1) {
		glPushMatrix();
		glTranslated(0, 0, 0.95);
		glRotated(giroTapa, 0, 0, 1);
		glRotated(90, 0, 1, 0);
		glColor3ub(170, 170, 178);
		glutSolidTorus(0.06, 0.38, 8, 20);
		gluDisk(quad, 0, 0.36, 16, 1);
		glPopMatrix();
	}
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
// Objetos
// Transicion suave
float suave(float a, float b, float t0, float t1, float t) {
	if (t <= t0) return a;
	if (t >= t1) return b;
	float p = (t - t0) / (t1 - t0);
	p = p * p * (3 - 2 * p);
	return a + (b - a) * p;
}

void objetosE2() {
	glColor3ub(85, 70, 60);
	for (int k = 0; k < 20; k++) {
		bloque(sin(k * 1.8) * 24, 0.12, cos(k * 2.4) * 24, 1.3, 0.25, 0.9);
	}
	monticulo();
	basuraCercana();

	cuboBasura(0, cuboY, cuboZ, C_TAM, C_TAM, C_TAM);
	cuboBasura(-3.2, C_TAM * 0.5, 10.6, C_TAM * 0.95, C_TAM * 0.95, C_TAM * 0.95);
	cuboBasura(4.3, C_TAM * 0.5, 10.8, C_TAM * 0.92, C_TAM * 0.92, C_TAM * 0.92);

	// Tapacubos
	if (!wTapa && !guardado) {
		glPushMatrix();
		glTranslated(-2.1, 0.06, 13.6);
		glRotated(-90, 1, 0, 0);
		glColor3ub(170, 170, 178);
		glutSolidTorus(0.06, 0.38, 8, 20);
		gluDisk(quad, 0, 0.36, 16, 1);
		glPopMatrix();
	}

	brazosW(hombroX, hombroZ, codo, muneca);
	walle(walleX, 0, walleZ, walleRot, 0.78);
}

void iniciarVentana(int w, int h) {
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(50, (float)w / (float)h, 0.5, 300);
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

void dibujar() {
	inicializarLuces();
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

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
	objetosE2();
	finSombra();

	objetosE2();
	basuraLejana();
	glDisable(GL_FOG);
	paredPolvo();

	fundido(alfa);
	glutSwapBuffers();
}

void entrada(int t) {
	alfa -= 0.04f;
	if (alfa > 0) glutTimerFunc(8, entrada, 0);
	else alfa = 0;
}

void salida(int t) {
	alfa += 0.048f;
	if (alfa < 1) glutTimerFunc(8, salida, 0);
}

// Contento
void fase14(int v) {
	tiempo += 0.032f;
	hombroX = 8;
	hombroZ = 0;
	wCabY = sin(tiempo * 3) * 15;
	wCabX = -6;
	if (tiempo < 29) glutTimerFunc(8, fase14, 0);
	else glutTimerFunc(8, salida, 0);
}

// Cierra compuerta
void fase13(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 25.8f) / 1.2f;
	hombroX = 18 - suave(0, 1, 0, 0.5f, p) * 10;
	hombroZ = 12 - suave(0, 1, 0, 0.5f, p) * 12;
	wPuerta = 1 - suave(0, 1, 0.3f, 1, p);
	wCabX = 15 - p * 15;
	if (tiempo < 27) glutTimerFunc(8, fase13, 0);
	else glutTimerFunc(8, fase14, 0);
}

// Guarda tapacubos
void fase12(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 24.2f) / 1.6f;
	hombroX = -20 + suave(0, 1, 0, 0.8f, p) * 38;
	hombroZ = suave(0, 1, 0, 0.8f, p) * 12;
	if (p > 0.85f) {
		wTapa = false;
		guardado = true;
	}
	if (tiempo < 25.8f) glutTimerFunc(8, fase12, 0);
	else glutTimerFunc(8, fase13, 0);
}

// Abre compuerta
void fase11(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 23) / 1.2f;
	wPuerta = suave(0, 1, 0, 1, p);
	wCabX = -6 + p * 21;
	wCabY = 0;
	if (tiempo < 24.2f) glutTimerFunc(8, fase11, 0);
	else glutTimerFunc(8, fase12, 0);
}

// Gira camara
void fase10(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 21.5f) / 1.5f;
	walleRot = 270 + suave(0, 1, 0, 1, p) * 154;
	wRuedas += 3;
	giroTapa += 2;
	hombroX = -20;
	wCabY = 0;
	wCabX = -6;
	if (tiempo < 23) glutTimerFunc(8, fase10, 0);
	else glutTimerFunc(8, fase11, 0);
}

// Examina tapacubos
void fase9(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 18.4f) / 3.1f;
	hombroX = 26 - suave(0, 1, 0, 0.4f, p) * 50;
	giroTapa += 3;
	wCabX = 14 - suave(0, 1, 0, 0.4f, p) * 24;
	wCabY = sin(p * PI * 3) * 18;
	if (tiempo < 21.5f) glutTimerFunc(8, fase9, 0);
	else glutTimerFunc(8, fase10, 0);
}

// Recoge tapacubos
void fase8(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 16.6f) / 1.8f;
	hombroX = 8 + suave(0, 1, 0, 0.6f, p) * 18;
	hombroZ = 0;
	codo = 10;
	if (p < 0.75f) wPinza = 0.2f;
	else {
		wPinza = 0;
		wTapa = true;
	}
	if (tiempo < 18.4f) glutTimerFunc(8, fase8, 0);
	else glutTimerFunc(8, fase9, 0);
}

// Ve tapacubos
void fase7(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 15.6f) / 1.0f;
	walleRot = 180 + suave(0, 1, 0, 1, p) * 90;
	wRuedas += 3;
	wCabY = 0;
	wCabX = 5 + p * 9;
	if (tiempo < 16.6f) glutTimerFunc(8, fase7, 0);
	else glutTimerFunc(8, fase8, 0);
}

// Retrocede
void fase6(int v) {
	float dt = 0.032f;
	tiempo += dt;
	float p = (tiempo - 12.6f) / 3.0f;
	walleZ = 4.4f + p * 7.8f;
	wTacos -= dt * 3.5f;
	wRuedas -= dt * 260;
	hombroX = 8;
	hombroZ = 0;
	codo = 10;
	wPinza = 0.05f;
	wCabY = cos(tiempo * 2.5f) * 12;
	wCabX = 5;
	if (tiempo < 15.6f) glutTimerFunc(8, fase6, 0);
	else glutTimerFunc(8, fase7, 0);
}

// Celebra
void fase5(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 11.2f) / 1.4f;
	cuboZ = 2.05f;
	cuboY = 0.68f;
	hombroX = -20 + sin(p * PI * 3) * 6;
	wPinza = 0.22f;
	wCabY = sin(p * PI * 2) * 14;
	wCabX = -8 + sin(p * PI) * 6;
	if (tiempo < 12.6f) glutTimerFunc(8, fase5, 0);
	else glutTimerFunc(8, fase6, 0);
}

// Coloca cubo
void fase4(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 9.0f) / 2.2f;
	walleZ = 4.4f;
	wTacos = 0;
	hombroX = 10 - p * 30;
	hombroZ = 7 - p * 4;
	codo = 24 - p * 8;
	cuboZ = 2.55f - p * 0.5f;
	cuboY = 1.15f - p * 0.47f;
	if (p > 0.6f) wPinza = (p - 0.6f) * 0.55f;
	else wPinza = 0;
	wCabY = 0;
	wCabX = -10 * p;
	if (tiempo < 11.2f) glutTimerFunc(8, fase4, 0);
	else glutTimerFunc(8, fase5, 0);
}

// Lleva cubo
void fase3(int v) {
	float dt = 0.032f;
	tiempo += dt;
	float p = (tiempo - 3.8f) / 5.2f;
	walleZ = 11.9f - p * 7.5f;
	wTacos += dt * 4;
	wRuedas += dt * 300;
	hombroX = 10 + sin(tiempo * 7) * 2;
	hombroZ = 7;
	codo = 24;
	wPinza = 0;
	cuboZ = walleZ - 1.85f;
	cuboY = 1.15f;
	wCabY = sin(tiempo * 3) * 6;
	wCabX = 4;
	if (tiempo < 9.0f) glutTimerFunc(8, fase3, 0);
	else glutTimerFunc(8, fase4, 0);
}

// Levanta cubo
void fase2(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 2.2f) / 1.6f;
	walleZ = 11.9f;
	wTacos = 0;
	hombroX = 26 - p * 16;
	hombroZ = 7;
	codo = 24;
	wPinza = 0;
	cuboZ = walleZ - 1.85f;
	cuboY = 0.68f + p * 0.47f;
	wCabX = 14 * (1 - p);
	wCabY = 0;
	if (tiempo < 3.8f) glutTimerFunc(8, fase2, 0);
	else glutTimerFunc(8, fase3, 0);
}

// Agarra cubo
void fase1(int v) {
	float dt = 0.032f;
	tiempo += dt;
	float p = tiempo / 2.2f;
	walleZ = 12.2f - p * 0.3f;
	wTacos += dt * 1.5f;
	wRuedas += dt * 120;
	hombroX = 10 + p * 16;
	hombroZ = 7;
	codo = 22;
	muneca = 0;
	if (p < 0.6f) wPinza = p * 0.35f;
	else wPinza = (1 - p) * 0.35f;
	wCabY = 0;
	wCabX = 14 * p;
	if (tiempo < 2.2f) glutTimerFunc(8, fase1, 0);
	else glutTimerFunc(8, fase2, 0);
}

void inicio(int t) {
	poseW(2);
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
	glutCreateWindow("Escena 2 - Wall-E");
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