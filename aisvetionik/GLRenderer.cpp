#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
#include "DImage.h"

#define PI 3.14159265
#define TO_RAD(X) ((X)*PI/180.0)

CGLRenderer::CGLRenderer(void)
{
	CalculatePosition();
}

CGLRenderer::~CGLRenderer(void)
{
}

bool CGLRenderer::CreateGLContext(CDC* pDC)
{
	PIXELFORMATDESCRIPTOR pfd;
	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;
	pfd.iLayerType = PFD_MAIN_PLANE;

	int nPixelFormat = ChoosePixelFormat(pDC->m_hDC, &pfd);
	if (nPixelFormat == 0) return false;

	BOOL bResult = SetPixelFormat(pDC->m_hDC, nPixelFormat, &pfd);
	if (!bResult) return false;

	m_hrc = wglCreateContext(pDC->m_hDC);
	if (!m_hrc) return false;

	return true;
}

// =====================================================================
// STAVKA 1 — inicijalizacija
// =====================================================================
void CGLRenderer::PrepareScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClearColor(0.0f, 0.0f, 0.2f, 1.0f);   // tamnoplava pozadina
	glEnable(GL_DEPTH_TEST);                // test dubine
	glShadeModel(GL_SMOOTH);                // glatko sencenje
	glEnable(GL_NORMALIZE);                 // automatska normalizacija normala

	// ISPRAVKA 2: osvetljenje se stvarno podesava
	SetupLighting();

	// STAVKA 2 — teksture
	texNebo = LoadTexture("nebo.jpg");
	texCelik = LoadTexture("celik.jpg");
	texBeton = LoadTexture("beton.jpg");

	glEnable(GL_TEXTURE_2D);

	// za blending (bonus stavka 12)
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

// =====================================================================
// STAVKA 10 — osvetljenje (samo parametri koji se ne menjaju po frejmu!)
// Pozicije se postavljaju u DrawScene / DrawLighthouse, jer ih mnozi
// TEKUCA MODELVIEW matrica.
// =====================================================================
void CGLRenderer::SetupLighting()
{
	glEnable(GL_LIGHTING);

	// c) globalna ambijentalna komponenta modela
	float globalAmb[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);
	glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_FALSE);

	// a) GL_LIGHT0 — reflektor (spot) na sijalici
	float l0amb[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	float l0diff[] = { 1.0f, 1.0f, 0.8f, 1.0f };
	float l0spec[] = { 1.0f, 1.0f, 1.0f, 1.0f };

	glLightfv(GL_LIGHT0, GL_AMBIENT, l0amb);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, l0diff);
	glLightfv(GL_LIGHT0, GL_SPECULAR, l0spec);

	glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 25.0f);    // ugao kupe 25 stepeni
	glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 8.0f);   // koncentracija snopa

	glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
	glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.02f);
	glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.001f);

	glEnable(GL_LIGHT0);

	// b) GL_LIGHT1 — slabo direkciono svetlo
	float l1amb[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	float l1diff[] = { 0.35f, 0.35f, 0.35f, 1.0f };
	float l1spec[] = { 0.2f, 0.2f, 0.2f, 1.0f };

	glLightfv(GL_LIGHT1, GL_AMBIENT, l1amb);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, l1diff);
	glLightfv(GL_LIGHT1, GL_SPECULAR, l1spec);
	glEnable(GL_LIGHT1);
}

// =====================================================================
// STAVKA 9 — cela scena
// =====================================================================
void CGLRenderer::DrawScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	gluLookAt(eyex, eyey, eyez, centerx, centery, centerz, upx, upy, upz);

	// ISPRAVKA 4: pozicija LIGHT1 posle gluLookAt, a pre transformacija
	// objekata -> svetlo je fiksirano za SCENU, ne za oko.
	// w = 0  ->  direkciono svetlo iz pravca (1,1,1)
	float l1pos[] = { 1.0f, 1.0f, 1.0f, 0.0f };
	glLightfv(GL_LIGHT1, GL_POSITION, l1pos);

	// ukljucivanje / iskljucivanje reflektora (taster L)
	if (m_spotOn) glEnable(GL_LIGHT0);
	else          glDisable(GL_LIGHT0);

	float nebo[] = { 0.9f, 0.9f, 1.0f, 1.0f };
	float siva[] = { 0.6f, 0.6f, 0.6f, 1.0f };

	glColor3f(1, 1, 1);   // zbog GL_MODULATE

	// ---------------- nebeska sfera ----------------
	// emisiona komponenta: nebo "svetli" ravnomerno, ali ne osvetljava scenu
	SetMaterial(nebo, 0.0f, true);
	glBindTexture(GL_TEXTURE_2D, texNebo);

	glEnable(GL_CULL_FACE);
	DrawSphere(40.0f, 40, 40, true);        // bInner = true -> gleda se iznutra
	glDisable(GL_CULL_FACE);

	// ---------------- pod ----------------
	SetMaterial(siva, 8.0f, false);         // emisija se ovde gasi
	glBindTexture(GL_TEXTURE_2D, texBeton);

	// teksturna matrica: tekstura se ponavlja 8x8
	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();
	glScalef(8.0f, 8.0f, 1.0f);

	glMatrixMode(GL_MODELVIEW);             // OBAVEZAN povratak!
	glPushMatrix();
	{
		glTranslatef(0, -0.2f, 0);          // gornja strana u ravni XZ
		DrawBox(60.0f, 0.4f, 60.0f);
	}
	glPopMatrix();

	glMatrixMode(GL_TEXTURE);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);             // i opet povratak!

	// ---------------- svetionik ----------------
	DrawLighthouse(2.0f, 8.0f, m_n, m_alpha, m_beta);

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::Reshape(CDC* pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(45, (double)w / h, 0.1, 2000);   // FOV = 45

	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);

	glDeleteTextures(1, &texCelik);
	glDeleteTextures(1, &texBeton);
	glDeleteTextures(1, &texNebo);

	wglMakeCurrent(NULL, NULL);
	if (m_hrc)
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

// =====================================================================
// STAVKA 11 — kamera i parametri modela
// =====================================================================
void CGLRenderer::CalculatePosition()
{
	double a = TO_RAD(viewAngleXY);
	double b = TO_RAD(viewAngleXZ);

	eyex = centerx + viewR * cos(a) * cos(b);
	eyey = centery + viewR * sin(a);
	eyez = centerz + viewR * cos(a) * sin(b);
}

void CGLRenderer::ZoomView(bool zoomIn)
{
	viewR += zoomIn ? -0.5 : 0.5;

	if (viewR < 1)  viewR = 1;
	if (viewR > 38) viewR = 38;    // da oko ostane UNUTAR nebeske sfere (R = 40)

	CalculatePosition();
}

void CGLRenderer::RotateView(double dXY, double dXZ)
{
	// ISPRAVKA 7: ogranicava se UGAO ELEVACIJE, ne rastojanje
	viewAngleXY += dXY;
	if (viewAngleXY > 85)  viewAngleXY = 85;
	if (viewAngleXY < -10) viewAngleXY = -10;

	viewAngleXZ += dXZ;

	CalculatePosition();
}

void CGLRenderer::RotateSpot(double d)
{
	m_alpha += (float)d;
}

void CGLRenderer::TiltSpot(double d)
{
	m_beta += (float)d;
	if (m_beta > 10)  m_beta = 10;
	if (m_beta < -60) m_beta = -60;
}

void CGLRenderer::ChangeSegments(int d)
{
	m_n += d;
	if (m_n < 3)  m_n = 3;
	if (m_n > 36) m_n = 36;
}

void CGLRenderer::ToggleSpot()
{
	m_spotOn = !m_spotOn;
}

// =====================================================================
// STAVKA 2 — ucitavanje teksture
// =====================================================================
UINT CGLRenderer::LoadTexture(char* fileName)
{
	UINT texID;
	DImage img;
	img.Load(CString(fileName));

	if (img.Width() == 0 || img.Height() == 0)
		AfxMessageBox(CString("Tekstura nije ucitana! ") + fileName);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glGenTextures(1, &texID);
	glBindTexture(GL_TEXTURE_2D, texID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);   // ponavljanje po S
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);    // odsecanje po T
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, img.Width(), img.Height(),
		GL_BGRA_EXT, GL_UNSIGNED_BYTE, img.GetDIBBits());

	return texID;
}

// =====================================================================
// STAVKA 3 — materijal
// =====================================================================
void CGLRenderer::SetMaterial(float diffuse[], float shininess, bool bEmissive)
{
	float amb[] = { diffuse[0] * 0.25f, diffuse[1] * 0.25f, diffuse[2] * 0.25f, 1.0f };
	float spec[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float emis[] = { 0.0f, 0.0f, 0.0f, 1.0f };

	if (bEmissive) {
		emis[0] = diffuse[0] * 0.8f;
		emis[1] = diffuse[1] * 0.8f;
		emis[2] = diffuse[2] * 0.8f;
	}

	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emis);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

// =====================================================================
// STAVKA 4 — kvadar (centar u koordinatnom pocetku)
// =====================================================================
void CGLRenderer::DrawBox(float a, float b, float c)
{
	float aH = a / 2, bH = b / 2, cH = c / 2;

	glBegin(GL_QUADS);
	{
		// napred
		glNormal3f(0, 0, 1);
		glTexCoord2d(0, 0); glVertex3f(-aH, -bH, cH);
		glTexCoord2d(1, 0); glVertex3f(aH, -bH, cH);
		glTexCoord2d(1, 1); glVertex3f(aH, bH, cH);
		glTexCoord2d(0, 1); glVertex3f(-aH, bH, cH);

		// nazad
		glNormal3f(0, 0, -1);
		glTexCoord2d(0, 0); glVertex3f(aH, -bH, -cH);
		glTexCoord2d(1, 0); glVertex3f(-aH, -bH, -cH);
		glTexCoord2d(1, 1); glVertex3f(-aH, bH, -cH);
		glTexCoord2d(0, 1); glVertex3f(aH, bH, -cH);

		// desno
		glNormal3f(1, 0, 0);
		glTexCoord2d(0, 0); glVertex3f(aH, -bH, cH);
		glTexCoord2d(1, 0); glVertex3f(aH, -bH, -cH);
		glTexCoord2d(1, 1); glVertex3f(aH, bH, -cH);
		glTexCoord2d(0, 1); glVertex3f(aH, bH, cH);

		// levo
		glNormal3f(-1, 0, 0);
		glTexCoord2d(0, 0); glVertex3f(-aH, -bH, -cH);
		glTexCoord2d(1, 0); glVertex3f(-aH, -bH, cH);
		glTexCoord2d(1, 1); glVertex3f(-aH, bH, cH);
		glTexCoord2d(0, 1); glVertex3f(-aH, bH, -cH);

		// dole
		glNormal3f(0, -1, 0);
		glTexCoord2d(0, 0); glVertex3f(-aH, -bH, -cH);
		glTexCoord2d(1, 0); glVertex3f(aH, -bH, -cH);
		glTexCoord2d(1, 1); glVertex3f(aH, -bH, cH);
		glTexCoord2d(0, 1); glVertex3f(-aH, -bH, cH);

		// gore
		glNormal3f(0, 1, 0);
		glTexCoord2d(0, 0); glVertex3f(-aH, bH, cH);
		glTexCoord2d(1, 0); glVertex3f(aH, bH, cH);
		glTexCoord2d(1, 1); glVertex3f(aH, bH, -cH);
		glTexCoord2d(0, 1); glVertex3f(-aH, bH, -cH);
	}
	glEnd();
}

// =====================================================================
// STAVKA 5 — zarubljena kupa / valjak
// centar DONJE osnove je u koordinatnom pocetku, osa = Y
// =====================================================================
void CGLRenderer::DrawCylinder(float r1, float r2, float h, int n, bool bCaps)
{
	double step = 2 * PI / n;

	// ---- omotac ----
	// normala uzima u obzir nagib izvodnice:
	//   izvodnica ide od (r1, 0) do (r2, h)  ->  n = (h*cos, r1-r2, h*sin) / l
	float l = sqrt(h * h + (r1 - r2) * (r1 - r2));

	glBegin(GL_TRIANGLE_STRIP);
	{
		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			float x = (float)cos(a);
			float z = (float)sin(a);
			float t = (float)i / n;          // tekstura se jednom obavije

			glNormal3f(x * h / l, (r1 - r2) / l, z * h / l);

			glTexCoord2f(t, 0); glVertex3f(r1 * x, 0, r1 * z);
			glTexCoord2f(t, 1); glVertex3f(r2 * x, h, r2 * z);
		}
	}
	glEnd();

	// ISPRAVKA 5: osnove samo ako je bCaps
	if (!bCaps) return;

	// ---- gornja osnova ----
	if (r2 > 0)
	{
		glNormal3f(0, 1, 0);
		glBegin(GL_TRIANGLE_FAN);
		{
			glTexCoord2d(0.5, 0.5);
			glVertex3f(0, h, 0);
			for (int i = n; i >= 0; i--)          // obrnut smer -> normala navise
			{
				double a = i * step;
				double x = cos(a), z = sin(a);
				glTexCoord2d(0.5 + 0.5 * x, 0.5 + 0.5 * z);
				glVertex3f(r2 * (float)x, h, r2 * (float)z);
			}
		}
		glEnd();
	}

	// ---- donja osnova ----
	if (r1 > 0)
	{
		glNormal3f(0, -1, 0);
		glBegin(GL_TRIANGLE_FAN);
		{
			glTexCoord2d(0.5, 0.5);
			glVertex3f(0, 0, 0);
			for (int i = 0; i <= n; i++)
			{
				double a = i * step;
				double x = cos(a), z = sin(a);
				glTexCoord2d(0.5 + 0.5 * x, 0.5 + 0.5 * z);
				glVertex3f(r1 * (float)x, 0, r1 * (float)z);
			}
		}
		glEnd();
	}
}

// =====================================================================
// STAVKA 6 — puna kupa
// =====================================================================
void CGLRenderer::DrawCone(float r, float h, int n)
{
	double step = 2 * PI / n;
	double l = sqrt(h * h + r * r);

	// ---- osnova ----
	glNormal3f(0, -1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		glTexCoord2d(0.5, 0.5);
		glVertex3f(0, 0, 0);
		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			double x = cos(a), z = sin(a);
			glTexCoord2d(0.5 + 0.5 * x, 0.5 + 0.5 * z);
			glVertex3f(r * (float)x, 0, r * (float)z);
		}
	}
	glEnd();

	// ---- omotac ----
	glBegin(GL_TRIANGLE_STRIP);
	{
		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			double x = cos(a), z = sin(a);
			double u = (double)i / n;

			glNormal3f((float)(x * h / l), (float)(r / l), (float)(z * h / l));

			glTexCoord2d(u, 0); glVertex3f(r * (float)x, 0, r * (float)z);
			glTexCoord2d(u, 1); glVertex3f(0, h, 0);
		}
	}
	glEnd();
}

// =====================================================================
// STAVKA 7 — cela sfera (spolja / iznutra)
// =====================================================================
void CGLRenderer::DrawSphere(float R, int nu, int nv, bool bInner)
{
	double stepU = 2 * PI / nu;      // azimut
	double stepV = PI / nv;          // elevacija

	for (int j = 0; j < nv; j++)
	{
		double v1 = -PI / 2 + j * stepV;
		double v2 = -PI / 2 + (j + 1) * stepV;

		double t1 = (double)j / nv;
		double t2 = (double)(j + 1) / nv;

		glBegin(GL_QUAD_STRIP);
		{
			for (int i = 0; i <= nu; i++)
			{
				double a = i * stepU;
				double u = (double)i / nu;

				float x1 = (float)(cos(v1) * cos(a));
				float y1 = (float)sin(v1);
				float z1 = (float)(cos(v1) * sin(a));

				float x2 = (float)(cos(v2) * cos(a));
				float y2 = (float)sin(v2);
				float z2 = (float)(cos(v2) * sin(a));

				if (!bInner)
				{
					glNormal3f(x1, y1, z1);
					glTexCoord2d(u, t1); glVertex3f(R * x1, R * y1, R * z1);

					glNormal3f(x2, y2, z2);
					glTexCoord2d(u, t2); glVertex3f(R * x2, R * y2, R * z2);
				}
				else
				{
					// obrnute normale I obrnut redosled temena (zbog GL_CULL_FACE)
					glNormal3f(-x2, -y2, -z2);
					glTexCoord2d(u, t2); glVertex3f(R * x2, R * y2, R * z2);

					glNormal3f(-x1, -y1, -z1);
					glTexCoord2d(u, t1); glVertex3f(R * x1, R * y1, R * z1);
				}
			}
		}
		glEnd();
	}
}

// =====================================================================
// STAVKA 8 — svetionik
// =====================================================================
void CGLRenderer::DrawLighthouse(float a, float H, int n, float alpha, float beta)
{
	float siva[] = { 0.6f, 0.6f, 0.6f, 1.0f };
	float zuta[] = { 1.0f, 1.0f, 0.6f, 1.0f };
	float staklo[] = { 0.7f, 0.85f, 1.0f, 0.35f };   // alfa < 1 -> providno

	// kumulativne visine
	float yTemelj = 0.4f * a;                 // vrh temelja
	float yKula = yTemelj + H;                // vrh kule
	float yGal = yKula + 0.12f * a;           // vrh galerije
	float yLant = yGal + 0.6f * a;            // vrh lanterne
	float yKrov = yLant + 0.5f * a;           // vrh krova
	float yOsa = yGal + 0.3f * a;             // polovina lanterne

	glColor3f(1, 1, 1);

	// ---------------- temelj (beton) ----------------
	SetMaterial(siva, 8.0f, false);
	glBindTexture(GL_TEXTURE_2D, texBeton);
	glPushMatrix();
	{
		glTranslatef(0, 0.2f * a, 0);
		DrawBox(2 * a, 0.4f * a, 2 * a);
	}
	glPopMatrix();

	glBindTexture(GL_TEXTURE_2D, texCelik);

	// ---------------- kula ----------------
	glPushMatrix();
	{
		glTranslatef(0, yTemelj, 0);
		DrawCylinder(0.5f * a, 0.3f * a, H, n, false);
	}
	glPopMatrix();

	// ---------------- galerija ----------------
	glPushMatrix();
	{
		glTranslatef(0, yKula, 0);
		DrawCylinder(0.45f * a, 0.45f * a, 0.12f * a, n, true);
	}
	glPopMatrix();

	// ---------------- ograda ----------------
	for (int i = 0; i < n; i++)
	{
		glPushMatrix();
		{
			glRotatef(i * 360.0f / n, 0, 1, 0);
			glTranslatef(0.42f * a, yGal, 0);
			DrawCylinder(0.02f * a, 0.02f * a, 0.25f * a, 8, true);
		}
		glPopMatrix();
	}

	// ---------------- krov ----------------
	glPushMatrix();
	{
		glTranslatef(0, yLant, 0);
		DrawCone(0.4f * a, 0.5f * a, n);
	}
	glPopMatrix();

	// ---------------- kuglica ----------------
	glPushMatrix();
	{
		glTranslatef(0, yKrov, 0);
		DrawSphere(0.08f * a, 16, 16, false);
	}
	glPopMatrix();

	// ---------------- obrtni deo + REFLEKTOR ----------------
	glPushMatrix();
	{
		glTranslatef(0, yOsa, 0);
		glRotatef(alpha, 0, 1, 0);      // rotacija oko vertikalne ose
		glRotatef(beta, 0, 0, 1);       // ISPRAVKA 6: beta < 0 -> snop naNIZE

		// ISPRAVKA 3: pozicija i pravac svetla UNUTAR transformacija
		// -> mnoze se tekucom modelview matricom -> svetlo prati lampu
		float l0pos[] = { 0.0f, 0.0f, 0.0f, 1.0f };   // w = 1 -> poziciono
		float l0dir[] = { 1.0f, 0.0f, 0.0f };         // lokalna +X osa
		glLightfv(GL_LIGHT0, GL_POSITION, l0pos);
		glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, l0dir);

		// sijalica — emisiona komponenta
		SetMaterial(zuta, 32.0f, m_spotOn);
		DrawSphere(0.12f * a, 16, 16, false);

		// kuciste reflektora — emisija se OBAVEZNO gasi
		SetMaterial(siva, 16.0f, false);
		glPushMatrix();
		{
			glTranslatef(-0.18f * a, 0, 0);
			DrawBox(0.25f * a, 0.3f * a, 0.3f * a);
		}
		glPopMatrix();
	}
	glPopMatrix();

	// ---------------- lanterna (BONUS: providno staklo) ----------------
	// crta se POSLEDNJA, jer je providna
	glEnable(GL_BLEND);
	glDepthMask(GL_FALSE);
	{
		SetMaterial(staklo, 64.0f, false);
		glPushMatrix();
		{
			glTranslatef(0, yGal, 0);
			DrawCylinder(0.3f * a, 0.3f * a, 0.6f * a, n, false);
		}
		glPopMatrix();
	}
	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
}