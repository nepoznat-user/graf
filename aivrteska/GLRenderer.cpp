#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
#include "DImage.h"
//#pragma comment(lib, "GL\\glut32.lib")

#define PI 3.14159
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

void CGLRenderer::PrepareScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_NORMALIZE);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);

	float globalAmbient[] = { 0.15f, 0.15f, 0.15f, 1.0f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
	glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

	texSator = LoadTexture((char*)"sator.png");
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
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(eyex, eyey, eyez, centerx, centery, centerz, upx, upy, upz);

	float lightPos[] = { 0.0f, 2.0f, 0.0f, 1.0f };
	float lightDir[] = { 0.0f, -1.0f, 0.0f };
	float white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float ambient[] = { 0.15f, 0.15f, 0.15f, 1.0f };

	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, lightDir);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, white);
	glLightfv(GL_LIGHT0, GL_SPECULAR, white);
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
	glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 60.0f);
	glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 2.0f);

	//prostorija
	float zelena[] = { 0.7f, 1.0f, 0.7f, 1.0f };
	SetMaterial(zelena);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texSator);

	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);
	DrawRoller(5.0f, 4.0f, 24, false);
	glCullFace(GL_BACK);
	glDisable(GL_CULL_FACE);

	//vrteska
	glPushMatrix();
	{
		glTranslatef(0, -2.0f, 0.5f);
		DrawCarousel(1.0f, 0.8f, 24, alpha, beta, gamma, slide, nSeats);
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

	gluPerspective(45, (double)w / h, 0.1, 2000);

	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	// ...
	glDeleteTextures(1, &texSator);
	glDeleteTextures(1, &texMetal);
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
		AfxMessageBox(CString("Greska pri ucitavanju! ") + fileName);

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

void CGLRenderer::DrawRoller(float r, float h, int n, bool bHalf)
{
	double hHalf = h / 2.0;
	double step = bHalf ? PI / n : 2 * PI / n;

	//donja baza
	glNormal3f(0, -1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		glTexCoord2f(0.5f, 0.5f);
		glVertex3f(0, -hHalf, 0);

		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			double x = cos(a);
			double z = sin(a);

			glTexCoord2f(0.5f + 0.5f * x, 0.5f + 0.5f * z);
			glVertex3f(r * x, -hHalf, r * z);
		}
	}
	glEnd();

	//gornja baza
	glNormal3f(0, 1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		glTexCoord2f(0.5f, 0.5f);
		glVertex3f(0, hHalf, 0);

		for (int i = n; i >= 0; i--)
		{
			double a = i * step;
			double x = cos(a);
			double z = sin(a);

			glTexCoord2f(0.5f + 0.5f * x, 0.5f + 0.5f * z);
			glVertex3f(r * x, hHalf, r * z);
		}
	}
	glEnd();

	//omotac
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			double x = cos(a);
			double z = sin(a);
			double s = (double)i / n;

			glNormal3d(x, 0, z);

			glTexCoord2f(s, 0);
			glVertex3f(r * x, -hHalf, r * z);

			glTexCoord2f(s, 1);
			glVertex3f(r * x, hHalf, r * z);
		}
	}
	glEnd();

	if (bHalf)
	{
		double dx = 2.0 * r / n;

		//ravna strana
		glNormal3f(0, 0, -1);
		glBegin(GL_QUAD_STRIP);
		{
			for (int i = 0; i <= n; i++)
			{
				double x = r - i * dx;
				double s = (double)i / n;

				glTexCoord2f(s, 0);
				glVertex3f(x, -hHalf, 0);

				glTexCoord2f(s, 1);
				glVertex3f(x, hHalf, 0);
			}
		}
		glEnd();
	}
}

void CGLRenderer::DrawRing(double r1, double r2, double h, int n)
{
	double hHalf = h / 2;
	double step = 2 * PI / n;

	//gornja strana
	glNormal3f(0, 1, 0);
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			double x = cos(a);
			double z = sin(a);

			glVertex3f(r2 * x, hHalf, r2 * z);
			glVertex3f(r1 * x, hHalf, r1 * z);
		}
	}
	glEnd();

	//donja strana
	glNormal3f(0, -1, 0);
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = n; i >= 0; i--)
		{
			double a = i * step;
			double x = cos(a);
			double z = sin(a);

			glVertex3f(r2 * x, -hHalf, r2 * z);
			glVertex3f(r1 * x, -hHalf, r1 * z);
		}
	}
	glEnd();

	//spoljasnji omotac
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			double x = cos(a);
			double z = sin(a);

			glNormal3f(x, 0, z);
			glVertex3f(r2 * x, -hHalf, r2 * z);
			glVertex3f(r2 * x, hHalf, r2 * z);
		}
	}
	glEnd();

	//unutrasnji omotac
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= n; i++)
		{
			double a = i * step;
			double x = cos(a);
			double z = sin(a);

			glNormal3f(-x, 0, -z);
			glVertex3f(r1 * x, hHalf, r1 * z);
			glVertex3f(r1 * x, -hHalf, r1 * z);
		}
	}
	glEnd();
}

void CGLRenderer::DrawTorus(float R, float r, int nR, int nr)
{
	double stepU = 2 * PI / nR;
	double stepV = 2 * PI / nr;

	for (int i = 0; i < nR; i++)
	{
		double u0 = i * stepU;
		double u1 = (i + 1) * stepU;

		glBegin(GL_QUAD_STRIP);
		{
			for (int j = 0; j <= nr; j++)
			{
				double v = j * stepV;
				double cv = cos(v);
				double sv = sin(v);
				double t = (double)j / nr;

				glNormal3d(cv * cos(u1), sv, cv * sin(u1));
				glTexCoord2d((double)(i + 1) / nR, t);
				glVertex3d((R + r * cv) * cos(u1),
					r * sv,
					(R + r * cv) * sin(u1));

				glNormal3d(cv * cos(u0), sv, cv * sin(u0));
				glTexCoord2d((double)i / nR, t);
				glVertex3d((R + r * cv) * cos(u0),
					r * sv,
					(R + r * cv) * sin(u0));
			}
		}
		glEnd();
	}
}

void CGLRenderer::DrawSeat(float w, float h, float d)
{
	float wHalf = w / 2.0f;
	float dHalf = d / 2.0f;
	float seatH = 0.28f * h;
	float backD = 0.18f * d;

	//sediste
	glBegin(GL_QUADS);
	{
		//prednja
		glNormal3f(0, 0, 1);
		glVertex3f(-wHalf, 0, dHalf);
		glVertex3f(wHalf, 0, dHalf);
		glVertex3f(wHalf, seatH, dHalf);
		glVertex3f(-wHalf, seatH, dHalf);

		//zadnja
		glNormal3f(0, 0, -1);
		glVertex3f(wHalf, 0, -dHalf);
		glVertex3f(-wHalf, 0, -dHalf);
		glVertex3f(-wHalf, seatH, -dHalf);
		glVertex3f(wHalf, seatH, -dHalf);

		//desna
		glNormal3f(1, 0, 0);
		glVertex3f(wHalf, 0, dHalf);
		glVertex3f(wHalf, 0, -dHalf);
		glVertex3f(wHalf, seatH, -dHalf);
		glVertex3f(wHalf, seatH, dHalf);

		//leva
		glNormal3f(-1, 0, 0);
		glVertex3f(-wHalf, 0, -dHalf);
		glVertex3f(-wHalf, 0, dHalf);
		glVertex3f(-wHalf, seatH, dHalf);
		glVertex3f(-wHalf, seatH, -dHalf);

		//donja
		glNormal3f(0, -1, 0);
		glVertex3f(-wHalf, 0, -dHalf);
		glVertex3f(wHalf, 0, -dHalf);
		glVertex3f(wHalf, 0, dHalf);
		glVertex3f(-wHalf, 0, dHalf);

		//gornja
		glNormal3f(0, 1, 0);
		glVertex3f(-wHalf, seatH, dHalf);
		glVertex3f(wHalf, seatH, dHalf);
		glVertex3f(wHalf, seatH, -dHalf);
		glVertex3f(-wHalf, seatH, -dHalf);
	}
	glEnd();

	//naslon
	float z0 = -dHalf;
	float z1 = -dHalf + backD;
	float y0 = seatH;
	float y1 = seatH + h;

	glBegin(GL_QUADS);
	{
		//prednja
		glNormal3f(0, 0, 1);
		glVertex3f(-wHalf, y0, z1);
		glVertex3f(wHalf, y0, z1);
		glVertex3f(wHalf, y1, z1);
		glVertex3f(-wHalf, y1, z1);

		//zadnja
		glNormal3f(0, 0, -1);
		glVertex3f(wHalf, y0, z0);
		glVertex3f(-wHalf, y0, z0);
		glVertex3f(-wHalf, y1, z0);
		glVertex3f(wHalf, y1, z0);

		//desna
		glNormal3f(1, 0, 0);
		glVertex3f(wHalf, y0, z1);
		glVertex3f(wHalf, y0, z0);
		glVertex3f(wHalf, y1, z0);
		glVertex3f(wHalf, y1, z1);

		//leva
		glNormal3f(-1, 0, 0);
		glVertex3f(-wHalf, y0, z0);
		glVertex3f(-wHalf, y0, z1);
		glVertex3f(-wHalf, y1, z1);
		glVertex3f(-wHalf, y1, z0);

		//donja
		glNormal3f(0, -1, 0);
		glVertex3f(-wHalf, y0, z0);
		glVertex3f(wHalf, y0, z0);
		glVertex3f(wHalf, y0, z1);
		glVertex3f(-wHalf, y0, z1);

		//gornja
		glNormal3f(0, 1, 0);
		glVertex3f(-wHalf, y1, z1);
		glVertex3f(wHalf, y1, z1);
		glVertex3f(wHalf, y1, z0);
		glVertex3f(-wHalf, y1, z0);
	}
	glEnd();
}

void CGLRenderer::DrawSwing(float r, float h, int n, float beta, float clr[])
{
	float rodH = 1.35f * h;
	float seatW = 0.42f * r;
	float seatH = 0.40f * r;
	float seatD = 0.36f * r;

	glPushMatrix();
	{
		glRotatef(beta, 0, 0, 1);

		//sipka
		float metal[] = { 0.7f, 0.7f, 0.7f, 1.0f };
		SetMaterial(metal);
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, texMetal);

		glPushMatrix();
		{
			glTranslatef(0, -rodH / 2.0f, 0);
			DrawRoller(0.045f * r, rodH, n, false);
		}
		glPopMatrix();

		//sediste
		glDisable(GL_TEXTURE_2D);
		SetMaterial(clr);

		glPushMatrix();
		{
			glTranslatef(0, -rodH - 0.28f * seatH, seatD / 2.0f);
			DrawSeat(seatW, seatH, seatD);
		}
		glPopMatrix();
	}
	glPopMatrix();
}

void CGLRenderer::DrawCarousel(float r, float h, int n, float alpha, float beta,
	float gamma, float slide, int nSeats)
{
	float siva[] = { 0.65f, 0.65f, 0.7f, 1.0f };
	float tamnoSiva[] = { 0.45f, 0.45f, 0.5f, 1.0f };
	float crvena[] = { 0.9f, 0.15f, 0.15f, 1.0f };

	float seatColors[4][4] =
	{
		{ 0.8f, 0.15f, 0.15f, 1.0f },
		{ 0.15f, 0.35f, 0.9f, 1.0f },
		{ 0.15f, 0.75f, 0.25f, 1.0f },
		{ 0.65f, 0.15f, 0.8f, 1.0f }
	};

	//osnova
	glDisable(GL_TEXTURE_2D);
	SetMaterial(siva);

	glPushMatrix();
	{
		glTranslatef(0, 0.125f * h, 0);
		DrawRoller(1.2f * r, 0.25f * h, n, false);
	}
	glPopMatrix();

	//nepokretni stub
	SetMaterial(tamnoSiva);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texMetal);

	glPushMatrix();
	{
		glTranslatef(0, 1.25f * h, 0);
		DrawRoller(0.15f * r, 2.0f * h, n, false);
	}
	glPopMatrix();

	//klizni stub
	glPushMatrix();
	{
		glTranslatef(0, (3.0f + slide) * h, 0);
		DrawRoller(0.10f * r, 2.0f * h, n, false);
	}
	glPopMatrix();

	//glava i delovi koje nosi
	glPushMatrix();
	{
		glTranslatef(0, (4.075f + slide) * h, 0);
		glRotatef(gamma, 0, 0, 1);
		glRotatef(alpha, 0, 1, 0);

		//glava
		glDisable(GL_TEXTURE_2D);
		SetMaterial(crvena);
		DrawRing(0.15f * r, r, 0.15f * h, n);

		//kapa
		glPushMatrix();
		{
			glTranslatef(0, 0.20f * h, 0);
			DrawRoller(0.18f * r, 0.25f * h, n, false);
		}
		glPopMatrix();

		//obruc
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, texMetal);
		SetMaterial(tamnoSiva);

		glPushMatrix();
		{
			glTranslatef(0, -0.625f * h, 0);
			DrawTorus(0.95f * r, 0.05f * r, n, 12);
		}
		glPopMatrix();

		//ljuljaske
		for (int i = 0; i < nSeats; i++)
		{
			glPushMatrix();
			{
				glRotatef(i * 360.0f / nSeats, 0, 1, 0);
				glTranslatef(0.95f * r, -0.075f * h, 0);
				DrawSwing(r, h, n, beta, seatColors[i % 4]);
			}
			glPopMatrix();
		}
	}
	glPopMatrix();

	glEnable(GL_TEXTURE_2D);
}

void CGLRenderer::CalculatePosition()
{
	double alpha = TO_RAD(viewAngleXY);
	double beta = TO_RAD(viewAngleXZ);

	eyex = viewR * cos(alpha) * cos(beta);
	eyey = viewR * sin(alpha);
	eyez = viewR * cos(alpha) * sin(beta);
}

void CGLRenderer::RotateView(double dXY, double dXZ)
{
	viewAngleXY += dXY;
	viewAngleXZ += dXZ;

	if (viewAngleXY > 89) viewAngleXY = 89;
	if (viewAngleXY < -89) viewAngleXY = -89;

	CalculatePosition();
}

void CGLRenderer::ZoomView(bool zoomIn)
{
	viewR += zoomIn ? -0.5 : 0.5;

	if (viewR < 1) viewR = 1;
	if (viewR > 50) viewR = 50;

	CalculatePosition();
}