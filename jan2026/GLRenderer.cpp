#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
#include "DImage.h"
//#pragma comment(lib, "GL\\glut32.lib")

#define PI 3.14159
#define TO_RAD(X) ((X)*PI/180)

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

void CGLRenderer::PrepareScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClearColor(0, 0, 0, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);

	texProstorija = LoadTexture((char*)"prostorija.png");
	texMetal = LoadTexture((char*)"metal.jpg");

	glEnable(GL_TEXTURE_2D);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	// 1. kamera
	gluLookAt(eyex, eyey, eyez, centerx, centery, centerz, upx, upy, upz);

	// 2. svetlo - OBAVEZNO posle gluLookAt (da bude nezavisno od posmatraca)
	float lightPos[] = { 0.0f, 1.9f, 0.0f, 1.0f };   // w=1 -> POZICIONO
	float lightDir[] = { 0.0f, -1.0f, 0.0f };        // usmereno nadole
	float white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float amb[] = { 0.3f, 0.3f, 0.3f, 1.0f };

	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, white);
	glLightfv(GL_LIGHT0, GL_SPECULAR, white);
	glLightfv(GL_LIGHT0, GL_AMBIENT, amb);
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, lightDir);
	glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 60.0f);

	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

	// 3. PROSTORIJA - valjak r=5, h=4, gleda se iznutra
	float zelena[] = { 0.7f, 1.0f, 0.7f, 1.0f };
	SetMaterial(zelena);
	glBindTexture(GL_TEXTURE_2D, texProstorija);

	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);
	DrawRoller(5.0f, 4.0f, n, false);
	glDisable(GL_CULL_FACE);

	// 4. RINGISPIL - pod je na y=-2, x=0, z=10% od 5 = 0.5
	float bela[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	SetMaterial(bela);
	glBindTexture(GL_TEXTURE_2D, texMetal);

	glPushMatrix();
	{
		glTranslatef(0, -2.0f, 0.5f);
		DrawCarousel(0.8f, 0.2f, n, alpha, beta, gamma, slide, delta, nParts);
	}
	glPopMatrix();

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::Reshape(CDC* pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	if (h == 0) h = 1;

	glViewport(0, 0, w, h);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45, (double)w / h, 0.1, 1000);

	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glDeleteTextures(1, &texMetal);
	glDeleteTextures(1, &texProstorija);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
	if (m_hrc)
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

UINT CGLRenderer::LoadTexture(char* fileName)
{
	UINT texID;
	DImage img;
	img.Load(CString(fileName));

	if (img.Width() == 0 || img.Height() == 0)
		AfxMessageBox(CString("Nije ucitana tekstura! ") + fileName);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glGenTextures(1, &texID);
	glBindTexture(GL_TEXTURE_2D, texID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, img.Width(), img.Height(),
		GL_BGRA_EXT, GL_UNSIGNED_BYTE, img.GetDIBBits());

	return texID;
}

void CGLRenderer::SetMaterial(float diffuse[])
{
	float ambient[] = { diffuse[0] / 2, diffuse[1] / 2, diffuse[2] / 2, 1.0f };
	float specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };

	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 64.0f);
}

void CGLRenderer::DrawRoller(float r, float h, int nR, bool bHalf)
{
	double hHalf = h / 2.0;
	double step = bHalf ? PI / nR : 2 * PI / nR;

	// ---------- DONJA BAZA ----------
	glNormal3f(0, -1, 0);                 // ravna povrs -> jedna normala za sve
	glBegin(GL_TRIANGLE_FAN);
	{
		glTexCoord2d(0.5, 0.5);
		glVertex3d(0, -hHalf, 0);         // centar lepeze

		for (int i = 0; i <= nR; i++)     // <= da se krug zatvori
		{
			double a = i * step;          // theta RASTE -> CCW gledano odozdo
			glTexCoord2d(0.5 + 0.5 * cos(a), 0.5 + 0.5 * sin(a));
			glVertex3d(r * cos(a), -hHalf, r * sin(a));
		}
	}
	glEnd();

	// ---------- GORNJA BAZA ----------
	glNormal3f(0, 1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		glTexCoord2d(0.5, 0.5);
		glVertex3d(0, hHalf, 0);

		for (int i = nR; i >= 0; i--)     // theta OPADA -> CCW gledano odozgo
		{
			double a = i * step;
			glTexCoord2d(0.5 + 0.5 * cos(a), 0.5 + 0.5 * sin(a));
			glVertex3d(r * cos(a), hHalf, r * sin(a));
		}
	}
	glEnd();

	// ---------- OMOTAC ----------
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= nR; i++)
		{
			double a = i * step;
			double s = (double)i / nR;    // kast obavezan

			glNormal3d(cos(a), 0, sin(a));  // radijalna, jedinicna (bez r)

			glTexCoord2d(s, 0);  glVertex3d(r * cos(a), -hHalf, r * sin(a));
			glTexCoord2d(s, 1);  glVertex3d(r * cos(a), hHalf, r * sin(a));
		}
	}
	glEnd();

	// ---------- RAVNA STRANA (samo za polovinu) ----------
	if (bHalf)
	{
		double dx = 2.0 * r / nR;         // podela duz precnika

		glNormal3f(0, 0, -1);             // telo je na +z, normala gleda na -z
		glBegin(GL_QUAD_STRIP);
		{
			for (int i = 0; i <= nR; i++)
			{
				double x = r - i * dx;    // od +r ka -r (zbog CCW sa -Z strane)
				double s = (double)i / nR;

				glTexCoord2d(s, 0);  glVertex3d(x, -hHalf, 0);
				glTexCoord2d(s, 1);  glVertex3d(x, hHalf, 0);
			}
		}
		glEnd();                          // <<< OVO JE NEDOSTAJALO
	}
}

void CGLRenderer::DrawCarouselPart(float r, float h, int n, float alpha)
{
	glPushMatrix();
	{
		// 1. zglobna poveznica - POLOVINA valjka, centar u koord. pocetku
		DrawRoller(0.1f * r, h, n, true);

		// 2. stub - seda na vrh poveznice (h/2 + h/2 = h)
		glTranslatef(0, h, 0);
		DrawRoller(0.1f * r, h, n, false);

		// 3. postolje - okrece se OKO SVOG CENTRA -> translate pa rotate
		glTranslatef(0, h, 0);
		glRotatef(alpha, 0, 1, 0);
		DrawRoller(r, h, n, false);

		// 4. pet sedista ravnomerno U KRUG -> rotate pa translate
		for (int i = 0; i < 5; i++)
		{
			glPushMatrix();
			{
				glRotatef(i * 360.0f / 5, 0, 1, 0);
				glTranslatef(0.8f * r, 0.75f * h, 0);
				DrawRoller(0.15f * r, 0.5f * h, n, false);
			}
			glPopMatrix();
		}
	}
	glPopMatrix();
}

void CGLRenderer::DrawCarouselPartWithArm(float r, float h, int n, float alpha,
	float beta, float gamma, float slide)
{
	glPushMatrix();
	{
		// 1. uspravni stub 0.1r x 2h (pruza se 0..2h)
		glTranslatef(0, h, 0);
		DrawRoller(0.1f * r, 2.0f * h, n, false);

		// 2. prva zglobna poveznica - USPRAVNA polovina valjka
		glTranslatef(0, 1.5f * h, 0);       // h (pola stuba) + h/2 (pola poveznice)
		DrawRoller(0.1f * r, h, n, true);

		// 3. ZGLOB: gamma se primenjuje na SVE nizvodno (zato nije u push/pop)
		glRotatef(gamma, 0, 0, 1);

		// druga poveznica - VODORAVNA, isti centar kao prva (bez translacije)
		glPushMatrix();
		{
			glRotatef(90, 1, 0, 0);
			DrawRoller(0.1f * r, h, n, true);
		}
		glPopMatrix();

		// 4. obori sistem: lokalna Y sada gleda DUZ RUKE
		glRotatef(-90, 0, 0, 1);

		// prvi nosac 0.1r x 3h
		glTranslatef(0, 1.5f * h, 0);
		DrawRoller(0.1f * r, 3.0f * h, n, false);

		// 5. drugi nosac: 3h - 0.15h uvlacenja + slide*h
		glTranslatef(0, (2.85f + slide) * h, 0);
		DrawRoller(0.1f * r, 3.0f * h, n, false);

		// 6. zavrsna poveznica na kraju ruke - VODORAVNA
		glTranslatef(0, 1.5f * h, 0);
		glPushMatrix();
		{
			glRotatef(90, 1, 0, 0);
			DrawRoller(0.1f * r, h, n, true);
		}
		glPopMatrix();

		// 7. korpa: prvo VRATI sistem uspravno, pa nagni za beta
		glRotatef(90, 0, 0, 1);            // ponisti obaranje ruke
		glRotatef(-gamma, 0, 0, 1);        // ponisti zglob
		glRotatef(beta, 0, 0, 1);          // nagib korpe
		DrawCarouselPart(r, h, n, alpha);
	}
	glPopMatrix();
}

void CGLRenderer::DrawCarousel(float r, float h, int n, float alpha, float beta,
	float gamma, float slide, float delta, int nParts)
{
	glPushMatrix();
	{
		// osnova 0.5r x h (pruza se 0..h, koord. pocetak je na podu)
		glTranslatef(0, h / 2, 0);
		DrawRoller(0.5f * r, h, n, false);

		// postolje r x h, okrece se za delta (nasledjuju ga i sve korpe)
		glTranslatef(0, h, 0);
		glRotatef(delta, 0, 1, 0);
		DrawRoller(r, h, n, false);

		// nParts konstrukcija ravnomerno u krug na 0.8r
		for (int i = 0; i < nParts; i++)
		{
			glPushMatrix();
			{
				glRotatef(i * 360.0f / nParts, 0, 1, 0);
				glTranslatef(0.8f * r, 0.5f * h, 0);
				DrawCarouselPartWithArm(r, h, n, alpha, beta, gamma, slide);
			}
			glPopMatrix();
		}
	}
	glPopMatrix();
}

void CGLRenderer::DrawAxes()
{
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);

	glDisable(GL_LIGHTING);
	glDisable(GL_TEXTURE_2D);
	glLineWidth(2.0f);

	glBegin(GL_LINES);
	{
		glColor3f(1, 0, 0);  glVertex3f(0, 0, 0);  glVertex3f(3, 0, 0);   // X
		glColor3f(0, 1, 0);  glVertex3f(0, 0, 0);  glVertex3f(0, 3, 0);   // Y
		glColor3f(0, 0, 1);  glVertex3f(0, 0, 0);  glVertex3f(0, 0, 3);   // Z
	}
	glEnd();

	glPopAttrib();
}

void CGLRenderer::CalculatePosition()
{
	double aXY = TO_RAD(angleViewXY);   // azimut - obilazak oko scene
	double aXZ = TO_RAD(angleViewXZ);   // elevacija - visina pogleda

	eyex = centerx + viewR * cos(aXZ) * sin(aXY);
	eyey = centery + viewR * sin(aXZ);
	eyez = centerz + viewR * cos(aXZ) * cos(aXY);
}

void CGLRenderer::ZoomView(bool zoomIn)
{
	viewR += zoomIn ? -0.5 : 0.5;       // korak 0.5 po postavci 8c

	if (viewR < 1.0) viewR = 1.0;       // da ne prodje kroz centar
	if (viewR > 4.0) viewR = 4.0;       // prostorija je r=5, ostani unutra

	CalculatePosition();
}

void CGLRenderer::RotateView(double dXY, double dXZ)
{
	angleViewXY += dXY;
	angleViewXZ += dXZ;

	if (angleViewXZ > 89) angleViewXZ = 89;   // ispravljen znak
	if (angleViewXZ < -89) angleViewXZ = -89;

	CalculatePosition();
}