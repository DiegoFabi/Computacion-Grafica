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
#define CZ 40

bool modoSombra = false;
GLfloat dirSol[4] = { -0.40f, 0.60f, 0.70f, 0.0f };
GLfloat colorPolvo[4] = { 0.42f, 0.31f, 0.21f, 1.0f };

// Camara fija
float camaraY = 6;
float radio = 49;
float angulo = 168;
float centroY = 16;

float tiempo = 0;
float tImpacto = 0;
float alfa = 1;
float caidaRayo = 0;
float carga = 0;
float walleRot = 180;
float walleX = 0, walleZ = 8.5f;
float naveX = 0, naveY = 110, naveZ = 80;
float impX = 0, impY = 0.06f, impZ = 34;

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

// Transicion suave
float suave(float a, float b, float t0, float t1, float t) {
	if (t <= t0) return a;
	if (t >= t1) return b;
	float p = (t - t0) / (t1 - t0);
	p = p * p * (3 - 2 * p);
	return a + (b - a) * p;
}
// Movimiento parejo
float lineal(float a, float b, float t0, float t1, float t) {
	if (t <= t0) return a;
	if (t >= t1) return b;
	return a + (b - a) * (t - t0) / (t1 - t0);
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
// Ventana casco
void ventana(double x, double y, double z) {
	bloque(x, y, z, 1.6, 0.6, 0.2);
	bloque(x, y, -z, 1.6, 0.6, 0.2);
}

// Nave nodriza
void nave() {
	glPushMatrix();
	glTranslated(naveX, naveY, naveZ);

	// Casco
	glColor3ub(205, 205, 215);
	glPushMatrix();
	glScaled(30, 6, 11);
	glutSolidSphere(1, 40, 20);
	glPopMatrix();

	// Cubierta superior
	glColor3ub(225, 225, 232);
	glPushMatrix();
	glTranslated(4, 3.5, 0);
	glScaled(22, 4, 8);
	glutSolidSphere(1, 40, 20);
	glPopMatrix();

	// Puente
	glColor3ub(180, 185, 195);
	glPushMatrix();
	glTranslated(10, 7, 0);
	glScaled(6, 2.5, 4);
	glutSolidSphere(1, 30, 16);
	glPopMatrix();

	// Franja
	glColor3ub(70, 90, 140);
	glPushMatrix();
	glScaled(30.2, 0.6, 11.2);
	glutSolidSphere(1, 40, 10);
	glPopMatrix();

	// Ventanas
	glColor3ub(40, 50, 70);
	for (int i = -8; i <= 8; i++) {
		double x = i * 2.6;
		double k = 1 - (x / 30) * (x / 30) - 0.11;
		if (k > 0) ventana(x, 2, 11 * sqrt(k) + 0.05);
		double u = (x - 4) / 22;
		double k2 = 1 - u * u - 0.0625;
		if (k2 > 0 && i % 2 == 0) ventana(x, 4.5, 8 * sqrt(k2) + 0.05);
	}

	// Proa
	glColor3ub(190, 190, 200);
	glPushMatrix();
	glTranslated(27, -0.5, 0);
	glRotated(90, 0, 1, 0);
	glScaled(1, 0.5, 1);
	glutSolidCone(4, 10, 20, 4);
	glPopMatrix();

	// Bloque motores
	glColor3ub(160, 160, 170);
	bloque(-25, 0.5, 0, 6, 4, 13);

	// Alas
	glColor3ub(175, 175, 185);
	bloque(-16, -1, 12, 12, 0.7, 5);
	bloque(-16, -1, -12, 12, 0.7, 5);

	// Mastil
	glColor3ub(160, 160, 170);
	glPushMatrix();
	glTranslated(-6, 11, 0);
	cilindro(0.3, 8, 8);
	glTranslated(0, 4, 0);
	glRotated(-90, 1, 0, 0);
	glutSolidCone(0.6, 2, 8, 2);
	glPopMatrix();

	// Modulo inferior
	glColor3ub(170, 170, 180);
	glPushMatrix();
	glTranslated(0, -8, 0);
	cilindro(3, 6, 24);
	glPopMatrix();
	glPushMatrix();
	glTranslated(0, -11.5, 0);
	glScaled(1, 0.7, 1);
	glutSolidSphere(2.5, 20, 12);
	glPopMatrix();

	// Motores luces
	glDisable(GL_LIGHTING);
	for (int k = -1; k <= 1; k++) {
		glPushMatrix();
		glTranslated(-28, 0.5 + (k == 0 ? 1.5 : 0), k * 4.5);
		glRotated(-90, 0, 1, 0);
		glColor3ub(90, 90, 100);
		gluCylinder(quad, 1.8, 2.3, 3, 20, 1);
		glTranslated(0, 0, 3);
		glColor3ub(130, 200, 255);
		glutSolidCone(1.8, 4 + sin(tiempo * 20) * 0.5, 16, 2);
		glPopMatrix();
	}
	glColor3ub(255, 40, 30);
	glPushMatrix();
	glTranslated(-16, -1, 14.6);
	glutSolidSphere(0.4, 8, 8);
	glPopMatrix();
	glColor3ub(60, 255, 90);
	glPushMatrix();
	glTranslated(-16, -1, -14.6);
	glutSolidSphere(0.4, 8, 8);
	glPopMatrix();
	if (sin(tiempo * 8) > 0) glColor3ub(255, 230, 100);
	else glColor3ub(90, 80, 40);
	glPushMatrix();
	glTranslated(-6, 17.2, 0);
	glutSolidSphere(0.4, 8, 8);
	glPopMatrix();
	glEnable(GL_LIGHTING);
	glPopMatrix();

	// Emisor rayo
	if (carga > 0) {
		float pulso = 0.8f + 0.2f * sin(tiempo * 25);
		glDisable(GL_LIGHTING);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glPushMatrix();
		glTranslated(naveX, naveY - 14, naveZ);
		glColor4f(0.9f, 0.95f, 1.0f, 0.95f * carga);
		glutSolidSphere(0.85 * pulso, 10, 10);
		glColor4f(0.1f, 0.4f, 1.0f, 0.60f * carga);
		glutSolidSphere(1.8 * pulso, 12, 12);
		glPopMatrix();
		glDisable(GL_BLEND);
		glEnable(GL_LIGHTING);
	}
}

void anillo(float radio, float y) {
	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < 32; i++) {
		double a = i * 2 * PI / 32;
		glVertex3f((float)(cos(a) * radio), y, (float)(sin(a) * radio));
	}
	glEnd();
}

void rayo(float x1, float y1, float z1, float x2, float y2, float z2) {
	if (caidaRayo <= 0.001f) return;

	float cx = x1 + (x2 - x1) * caidaRayo;
	float cy = y1 + (y2 - y1) * caidaRayo;
	float cz = z1 + (z2 - z1) * caidaRayo;
	float dx = cx - x1, dy = cy - y1, dz = cz - z1;
	float dist = sqrt(dx * dx + dy * dy + dz * dz);
	if (dist < 0.1f) return;

	glDisable(GL_LIGHTING);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	glDepthMask(GL_FALSE);

	float pulso = 0.85f + 0.15f * sin(tiempo * 30);

	// Nucleo
	glColor4f(0.9f, 0.95f, 1.0f, 0.95f * pulso);
	glLineWidth(4.5f);
	glBegin(GL_LINES);
	glVertex3f(x1, y1, z1);
	glVertex3f(cx, cy, cz);
	glEnd();

	// Haz
	float rRayo = 0.45f * pulso;
	float rBrillo = 1.15f * pulso;
	double horiz = sqrt(dx * dx + dz * dz);
	glPushMatrix();
	glTranslated(x1, y1, z1);
	glRotated(atan2(dx, dz) * 180 / PI, 0, 1, 0);
	glRotated(atan2(-dy, horiz) * 180 / PI, 1, 0, 0);
	glColor4f(0.05f, 0.3f, 1.0f, 0.75f * pulso);
	gluCylinder(quad, rRayo, rRayo, dist, 16, 1);
	glColor4f(0.1f, 0.4f, 1.0f, 0.28f * pulso);
	gluCylinder(quad, rBrillo, rBrillo, dist, 16, 1);

	// Anillos
	for (int i = 0; i < 4; i++) {
		float pos = fmod(tiempo * 2.4f + i * 0.25f, 1.0f);
		glPushMatrix();
		glTranslated(0, 0, pos * dist);
		glRotated(90, 1, 0, 0);
		glColor4f(0.4f, 0.7f, 1.0f, 0.50f * (1 - pos));
		glutSolidTorus(0.09, rBrillo * 0.85, 8, 14);
		glPopMatrix();
	}
	glPopMatrix();

	// Punta
	if (caidaRayo < 1) {
		glPushMatrix();
		glTranslated(cx, cy, cz);
		glColor4f(0.9f, 0.95f, 1.0f, 0.95f);
		glutSolidSphere(1.2, 12, 12);
		glColor4f(0.2f, 0.5f, 1.0f, 0.60f);
		glutSolidSphere(2.4, 12, 12);
		glPopMatrix();
	}

	// Impacto
	if (caidaRayo >= 1) {
		glPushMatrix();
		glTranslated(x2, y2, z2);

		float tImp = tImpacto;
		if (tImp >= 0 && tImp < 1.8f) {
			glColor4f(0.3f, 0.6f, 1.0f, (1 - tImp / 1.8f) * 0.95f);
			glLineWidth(3.5f);
			anillo(tImp * 10, 0.02f);
		}

		glBegin(GL_TRIANGLE_FAN);
		glColor4f(0.9f, 0.95f, 1.0f, 0.95f);
		glVertex3f(0, 0.02f, 0);
		glColor4f(0.1f, 0.3f, 1.0f, 0);
		for (int i = 0; i <= 20; i++) {
			double a = i * 2 * PI / 20;
			glVertex3f((float)(cos(a) * 1.3), 0.02f, (float)(sin(a) * 1.3));
		}
		glEnd();

		glLineWidth(2.5f);
		for (int i = 0; i < 3; i++) {
			float p = fmod(tiempo * 0.8f + i * 0.33f, 1.0f);
			glColor4f(0.15f, 0.4f, 1.0f, (1 - p) * 0.85f);
			anillo(0.6f + p * 4.8f, 0.02f);
		}
		glPopMatrix();
	}

	glLineWidth(1);
	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glEnable(GL_LIGHTING);
}

void iniciarVentana(int w, int h) {
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60, (float)w / (float)h, 0.5, 500);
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

// Rocas
void rocas() {
	double rocaX[] = { 6.5, 10, -13, 14, -15, 3, -3.5, 9, -11, 17, -18, 12, -9, 0, 5, -6 };
	double rocaZ[] = { 15, 19, 19, 25, 27, 19, 21, 31, 33, 14, 12, 10, 24, 46, 26, 37 };
	double rocaT[] = { 0.9, 1.1, 1.0, 1.3, 1.2, 0.7, 0.8, 1.1, 1.2, 0.9, 1.1, 0.8, 0.7, 1.4, 0.9, 1.0 };
	for (int i = 0; i < 16; i++) {
		double t = rocaT[i];
		int c = 105 + (int)(azar(i + 2300) * 30);
		glColor3ub(c + 10, c - 5, c - 20);
		glPushMatrix();
		glTranslated(rocaX[i], t * 0.1, rocaZ[i]);
		glRotated(azar(i + 2400) * 90, 0, 1, 0);
		glRotated(15 + azar(i + 2500) * 25, 1, 0, 0);
		glRotated(azar(i + 2600) * 30, 0, 0, 1);
		glScaled(t * 1.4, t * 0.6, t);
		glutSolidCube(1);
		glPopMatrix();
	}
}

void objetos() {
	monticulo();
	cuboBasura(0, C_TAM * 0.5, 2.05, C_TAM, C_TAM, C_TAM);
	cuboBasura(-3.2, C_TAM * 0.5, 10.6, C_TAM * 0.95, C_TAM * 0.95, C_TAM * 0.95);
	cuboBasura(4.3, C_TAM * 0.5, 10.8, C_TAM * 0.92, C_TAM * 0.92, C_TAM * 0.92);
	cuboBasura(-1.5, C_TAM * 0.5, 5.8, C_TAM * 0.90, C_TAM * 0.90, C_TAM * 0.90);
	cuboBasura(1.8, C_TAM * 0.5, 6.2, C_TAM * 0.90, C_TAM * 0.90, C_TAM * 0.90);
	basuraCercana();
	rocas();
	walle(walleX, 0, walleZ, walleRot, 0.78);
}

// Estrellas fugaces
void fugaces(double cx, double cy, double cz) {
	double inicioY[] = { 58, 45, 62, 38 };
	glDisable(GL_LIGHTING);
	for (int i = 0; i < 4; i++) {
		double p = fmod(tiempo * 0.07 + i * 0.27, 1.0);
		if (p > 0.45) continue;
		double avance = p / 0.45 * 160;
		double x = cx + 80 - avance;
		double y = cy + inicioY[i] - avance * 0.2;
		double z = cz + 80;

		// Cola
		glBegin(GL_LINES);
		glColor3ub(255, 255, 255);
		glVertex3d(x, y, z);
		glColor3ub(80, 90, 120);
		glVertex3d(x + 25, y + 5, z);
		glVertex3d(x, y - 0.3, z);
		glVertex3d(x + 20, y + 3.7, z);
		glEnd();

		// Cabeza
		glColor3ub(255, 255, 230);
		glPushMatrix();
		glTranslated(x, y, z);
		glutSolidSphere(0.8, 8, 8);
		glPopMatrix();
	}
	glEnable(GL_LIGHTING);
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

	// Luz impacto
	if (caidaRayo >= 1) {
		float flash = 1;
		if (tImpacto < 0.6f) flash = 1.8f;
		GLfloat pos[] = { impX, impY + 1.2f, impZ, 1 };
		GLfloat dif[] = { 0.10f * flash, 0.35f * flash, 1.0f * flash, 1 };
		glEnable(GL_LIGHT1);
		glLightfv(GL_LIGHT1, GL_POSITION, pos);
		glLightfv(GL_LIGHT1, GL_DIFFUSE, dif);
		glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.4f);
		glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.05f);
		glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.008f);
	}

	// Luz nave
	GLfloat posN[] = { naveX, naveY - 14, naveZ, 1 };
	GLfloat difN[] = { 0.45f, 0.70f, 1.0f, 1 };
	glEnable(GL_LIGHT2);
	glLightfv(GL_LIGHT2, GL_POSITION, posN);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, difN);
	glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 0.5f);
	glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.012f);
	glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.0003f);

	cielo(ojoX, camaraY, ojoZ);
	fugaces(ojoX, camaraY, ojoZ);
	glClear(GL_DEPTH_BUFFER_BIT);

	niebla(45, 240);
	suelo(texturas[T_PISO], 84, 28);
	inicioSombra();
	objetos();
	finSombra();
	objetos();
	basuraLejana();
	glDisable(GL_FOG);
	paredPolvo();

	nave();
	rayo(naveX, naveY - 14, naveZ, impX, impY, impZ);

	fundido(alfa);
	glutSwapBuffers();
}

void entrada(int t) {
	alfa -= 0.04f;
	if (alfa > 0) glutTimerFunc(8, entrada, 0);
	else alfa = 0;
}

// Punto azul
void escanear() {
	tImpacto += 0.032f;
	impX = sin(tImpacto * 1.6f) * 1.8f;
	impZ = 34 + cos(tImpacto * 1.2f) * 1.4f;
}

// Wall-E escondido
void esconder() {
	float ax = walleX, az = walleZ;
	walleRot = suave(360, 247, 14.5f, 14.8f, tiempo);
	walleRot = suave(walleRot, 310.6f, 15.8f, 16.2f, tiempo);
	walleRot = suave(walleRot, 360, 17.3f, 17.9f, tiempo);
	walleX = lineal(0, -3.5f, 14.6f, 16, tiempo);
	walleZ = lineal(8.5f, 7, 14.6f, 16, tiempo);
	walleX = lineal(walleX, -7, 16, 17.6f, tiempo);
	walleZ = lineal(walleZ, 10, 16, 17.6f, tiempo);
	float d = sqrt((walleX - ax) * (walleX - ax) + (walleZ - az) * (walleZ - az));
	wTacos += d * 2.8f;
	wRuedas += d * 210 + 1;
	wCabY = 0;
	wCabX = suave(-2, 25, 17.9f, 18.5f, tiempo);
	if (tiempo > 20.5f) wCabX = 25 - (sin((tiempo - 20.5f) * 2) + 1) * 15;
	brazosW(suave(-25, 25, 14.5f, 15.5f, tiempo), 8, 10, 0);
	wPinza = 0.05f;
}

void salida(int t) {
	tiempo += 0.032f;
	escanear();
	esconder();
	alfa += 0.04f;
	if (alfa < 1) glutTimerFunc(8, salida, 0);
}

// Nave baja
void fase6(int v) {
	tiempo += 0.032f;
	escanear();
	naveY = suave(60, 48, 14.5f, 22, tiempo);
	esconder();
	if (tiempo < 23) glutTimerFunc(8, fase6, 0);
	else glutTimerFunc(8, salida, 0);
}

// Wall-E asustado
void fase5(int v) {
	tiempo += 0.032f;
	caidaRayo = 1;
	escanear();
	brazosW(suave(10, -25, 12, 12.6f, tiempo), 8, 10, 0);
	wPinza = 0.20f + sin(tiempo * 6) * 0.08f;
	wCabY = sin(tiempo * 3) * 6;
	if (tiempo < 14.5f) glutTimerFunc(8, fase5, 0);
	else glutTimerFunc(8, fase6, 0);
}

// Rayo cae
void fase4(int v) {
	tiempo += 0.032f;
	float p = (tiempo - 10) / 2;
	caidaRayo = pow(p, 3.5f);
	wCabX = suave(-20, -2, 10, 12, tiempo);
	if (tiempo < 12) glutTimerFunc(8, fase4, 0);
	else glutTimerFunc(8, fase5, 0);
}

// Nave carga energia
void fase3(int v) {
	tiempo += 0.032f;
	if (tiempo > 8.5f) carga = (tiempo - 8.5f) / 1.5f;
	wCabY = sin(tiempo * 1.2f) * 4;
	if (tiempo < 10) glutTimerFunc(8, fase3, 0);
	else {
		carga = 1;
		glutTimerFunc(8, fase4, 0);
	}
}

// Gira nave
void fase2(int v) {
	tiempo += 0.032f;
	naveY = suave(110, 60, 0, 7.5f, tiempo);
	walleRot = suave(180, 360, 3.5f, 7.5f, tiempo);
	wRuedas += 0.032f * 150;
	wCabX = suave(10, -20, 4, 7.5f, tiempo);
	wCabY = 0;
	if (tiempo < 7.5f) glutTimerFunc(8, fase2, 0);
	else glutTimerFunc(8, fase3, 0);
}

// Mira cubos
void fase1(int v) {
	tiempo += 0.032f;
	naveY = suave(110, 60, 0, 7.5f, tiempo);
	wCabX = 10 + sin(tiempo * 2) * 3;
	wCabY = sin(tiempo * 1.6f) * 8;
	if (tiempo < 3.5f) glutTimerFunc(8, fase1, 0);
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
	glutCreateWindow("Escena 3 - La nave");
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