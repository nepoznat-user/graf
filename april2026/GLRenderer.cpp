#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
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
	PIXELFORMATDESCRIPTOR pfd ;
   	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
   	pfd.nSize  = sizeof(PIXELFORMATDESCRIPTOR);
   	pfd.nVersion   = 1; 
   	pfd.dwFlags    = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;   
   	pfd.iPixelType = PFD_TYPE_RGBA; 
   	pfd.cColorBits = 32;
   	pfd.cDepthBits = 24; 
   	pfd.iLayerType = PFD_MAIN_PLANE;
	
	int nPixelFormat = ChoosePixelFormat(pDC->m_hDC, &pfd);
	
	if (nPixelFormat == 0) return false; 

	BOOL bResult = SetPixelFormat (pDC->m_hDC, nPixelFormat, &pfd);
  	
	if (!bResult) return false; 

   	m_hrc = wglCreateContext(pDC->m_hDC); 

	if (!m_hrc) return false; 

	return true;	
}

void CGLRenderer::PrepareScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClearColor(0, 0, 0, 1.0f);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_NORMALIZE);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);

	
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	// SVETLO U OKU POSMATRACA - mora PRE gluLookAt!
	float lightPos[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	float lightDiff[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float lightAmb[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);

	gluLookAt(eyex, eyey, eyez, centerx, centery, centerz, upx, upy, upz);

	DrawPanoramicWheel(delta, nParts);

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}
void CGLRenderer::Reshape(CDC *pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(45, (double)w / h, 0.1, 2000);

	glMatrixMode(GL_MODELVIEW);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	// ... 
	wglMakeCurrent(NULL,NULL); 
	if(m_hrc) 
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

void CGLRenderer::SetMaterial(float diffuse[])
{
	float ambient[] = { diffuse[0] / 2,diffuse[1] / 2,diffuse[2] / 2,1.0f };
	float specular[] = { 1.0f,1.0f,1.0f,1.0f };
	float emission[] = { 0,0,0,1.0f };

	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 64.0f);
}

void CGLRenderer::DrawRoller(float r, float h, int nR)
{
	double step = 2 * PI / nR;
	double hHalf = h / 2.0f;
	//donja baza
	glNormal3f(0, -1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		glVertex3f(0, -hHalf, 0);
		for (int i = 0; i <= nR; i++) {
			double a = i * step;
			double x = r * cos(a);
			double z = r * sin(a);

			glVertex3f(x, -hHalf, z);
		}
	}
	glEnd();
	//gornja baza
	glNormal3f(0, 1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		glVertex3f(0, hHalf, 0);
		for (int i = nR; i >= 0; i--) {
			double a = i * step;
			double x = r*cos(a);
			double z = r*sin(a);

			glVertex3f(x, hHalf, z);
		}
	}
	glEnd();

	//omotac
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= nR; i++) {
			double a = i * step;
			double x = r * cos(a);
			double z = r * sin(a);

			glNormal3d(cos(a), 0, sin(a));
			glVertex3f(x, -hHalf, z);
			glVertex3f(x, hHalf, z);
		}
		

	}
	glEnd();

	

}

void CGLRenderer::DrawCabin(float w, float h, float d)
{
	double hHalf = h / 2.0f;
	double wHalf = w / 2.0f;
	double dHalf = d / 2.0f;
	//prva strana
	glNormal3f(0, 0, 1);
	glBegin(GL_QUADS);
	{
		//dole desno
		glVertex3f(-wHalf, -hHalf, dHalf);
		//dole levo
		glVertex3f(wHalf, -hHalf, dHalf);
		//gore desno
		glVertex3f(wHalf, hHalf, dHalf);
		//gore levo
		glVertex3f(-wHalf, hHalf, dHalf);

	}
	glEnd();
	//zadnja
	glNormal3f(0, 0, -1);
	glBegin(GL_QUADS);
	{
		//dole levo
		glVertex3f(wHalf, -hHalf, -dHalf);

		//dole desno
		glVertex3f(-wHalf, -hHalf, -dHalf);

		//gore desno
		glVertex3f(-wHalf, hHalf, -dHalf);

		//gore levo
		glVertex3f(wHalf, hHalf, -dHalf);

	}
	glEnd();

	//desna
	glNormal3f(1, 0, 0);
	glBegin(GL_QUADS);
	{
		//dole levo
		glVertex3f(wHalf, -hHalf, dHalf);

		//dole desno
		glVertex3f(wHalf, -hHalf, -dHalf);

		//gore Desno
		glVertex3f(wHalf, hHalf, -dHalf);

		//gore levo
		glVertex3f(wHalf, hHalf, dHalf);
	}
	glEnd();

	//leva
	glNormal3f(-1, 0, 0);
	glBegin(GL_QUADS); {

		//dole levo
		glVertex3f(-wHalf, -hHalf, -dHalf);

		//dole desno
		glVertex3f(-wHalf,-hHalf,dHalf);

		//gore desno
		glVertex3f(-wHalf, hHalf, dHalf);

		//gore levo
		glVertex3f(-wHalf, hHalf, -dHalf);
		
	}
	glEnd();

	//dole

	glNormal3f(0, -1, 0);
	glBegin(GL_QUADS);
	{
		//dole levo
		glVertex3f(-wHalf,-hHalf,-dHalf);

		//dole desno
		glVertex3f(wHalf, -hHalf, -dHalf);

		//gore desno
		glVertex3f(wHalf, -hHalf, dHalf);

		//gore levo
		glVertex3f(-wHalf, -hHalf, dHalf);
	}
	glEnd();
	//gore
	glNormal3f(0, 1, 0);
	glBegin(GL_QUADS);
	{
		//dole levo
		glVertex3f(-wHalf,hHalf,dHalf);
		//dole desno
		glVertex3f(wHalf, hHalf, dHalf);
		//gore desno
		glVertex3f(wHalf, hHalf, -dHalf);
		//gore levo
		glVertex3f(-wHalf, hHalf, -dHalf);
	}
	glEnd();

	//trougao
	//h+h/2 od dna kutije
	//dno je na -h/2=>y=h
	

	glBegin(GL_TRIANGLES);
	{
		//prednji +z
		glNormal3f(0, d, h);
		glVertex3f(-wHalf, hHalf, dHalf);
		glVertex3f(wHalf, hHalf, dHalf);
		glVertex3f(0, h, 0);

		//zadnji -z
		glNormal3f(0, d, -h);
		//dole levo
		glVertex3f(wHalf, hHalf, -dHalf);
		//dole desno
		glVertex3f(-wHalf, hHalf, -dHalf);
		//gore
		glVertex3f(0, h, 0);

		//desni 
		glNormal3f(h, w, 0);
		//dole levo
		glVertex3f(wHalf,hHalf,dHalf);
		//dole desno
		glVertex3f(wHalf, hHalf, -dHalf);
		//gore
		glVertex3f(0, h, 0);

		//levo
		glNormal3f(-h, w, 0);
		//dole levo
		glVertex3f(-wHalf, hHalf, -dHalf);
		//dole desno
		glVertex3f(-wHalf, hHalf, dHalf);
		//gore
		glVertex3f(0, h, 0);

	}
	glEnd();

	float plaviProzor[] = { 0.5f,0.8f,1.0f,1.0f };
	SetMaterial(plaviProzor);

	glNormal3f(0, 0, 1);
	glBegin(GL_QUADS);
	{
		//dole levo

		//+0.001f zbog z indeksa da bude ispred kabine
		glVertex3f(-wHalf * 0.5, -hHalf * 0.3f, dHalf + 0.001f);
		//dole desno
		glVertex3f(wHalf * 0.5, -hHalf * 0.3f, dHalf + 0.001f);
		//gore desno
		glVertex3f(wHalf * 0.5, hHalf * 0.3f, dHalf + 0.001f);
		//gore levo
		glVertex3f(-wHalf * 0.5, hHalf * 0.3f, dHalf + 0.001f);
	}
	glEnd();
 }

 void CGLRenderer::DrawTorus(float R, float r, int nR, int nr)
 {
	 double stepU = 2 * PI / nR;		// korak oko glavne ose
	 double stepV = 2 * PI / nr;		// korak oko cevi

	 for (int i = 0; i < nR; i++)		// jedan prsten po iteraciji
	 {
		 double u0 = i * stepU;
		 double u1 = (i + 1) * stepU;

		 glBegin(GL_QUAD_STRIP);
		 {
			 for (int j = 0; j <= nr; j++)	// <= da se cev zatvori
			 {
				 double v = j * stepV;
				 double cv = cos(v);
				 double sv = sin(v);

				 // teme na u1
				 glNormal3d(cv * cos(u1), sv, cv * sin(u1));
				 glVertex3d((R + r * cv) * cos(u1), r * sv, (R + r * cv) * sin(u1));

				 // teme na u0
				 glNormal3d(cv * cos(u0), sv, cv * sin(u0));
				 glVertex3d((R + r * cv) * cos(u0), r * sv, (R + r * cv) * sin(u0));
			 }
		 }
		 glEnd();
	 }
 }

 void CGLRenderer::DrawWheel(float R, float rTorus, int nCab, float delta)
 {
	 float plava[] = { 0.2f, 0.4f, 0.9f, 1.0f };
	 float siva[] = { 0.5f, 0.5f, 0.55f, 1.0f };

	 // ---------- a) OBOD (torus) ----------
	 SetMaterial(plava);
	 glPushMatrix();
	 {
		 glRotatef(delta, 0, 0, 1);		// tocak se okrece oko Z
		 glRotatef(90, 1, 0, 0);			// torus iz XZ u XY ravan
		 DrawTorus(R, rTorus, 60, 16);
	 }
	 glPopMatrix();

	 // ---------- b) ZBICE ----------
	 SetMaterial(siva);
	 glPushMatrix();
	 {
		 glRotatef(delta, 0, 0, 1);		// zbice se okrecu sa tockom

		 for (int i = 0; i < nCab; i++)
		 {
			 glPushMatrix();
			 {
				 glRotatef(i * 360.0f / nCab, 0, 0, 1);	// 3. na svoje mesto
				 glTranslatef(0, R / 2, 0);				// 2. da krece iz centra
				 DrawRoller(rTorus * 0.4f, R, 10);		// 1. valjak duzine R
			 }
			 glPopMatrix();
		 }
	 }
	 glPopMatrix();

	 // ---------- c) OSOVINA ZA KABINE ----------
	 SetMaterial(siva);
	 glPushMatrix();
	 {
		 glRotatef(90, 1, 0, 0);			// osa valjka iz Y u Z
		 DrawRoller(rTorus, rTorus * 5.0f, 16);
	 }
	 glPopMatrix();

	 // ---------- d) KABINE (ostaju USPRAVNE) ----------
	 float boje[4][4] = {
		 { 0.9f, 0.1f, 0.1f, 1.0f },		// crvena
		 { 0.1f, 0.8f, 0.1f, 1.0f },		// zelena
		 { 0.2f, 0.2f, 0.9f, 1.0f },		// plava
		 { 0.7f, 0.1f, 0.8f, 1.0f }		// ljubicasta
	 };

	 float wCab = R * 0.18f;
	 float hCab = R * 0.22f;
	 float dCab = R * 0.16f;

	 for (int i = 0; i < nCab; i++)
	 {
		 float rad = TO_RAD(delta + i * 360.0f / nCab);
		 float x = R * cos(rad);
		 float y = R * sin(rad);

		 SetMaterial(boje[i % 4]);
		 glPushMatrix();
		 {
			 glTranslatef(x, y, 0);			// SAMO pomeraj, bez rotacije
			 glTranslatef(0, -hCab, 0);		// kabina visi ispod oboda
			 DrawCabin(wCab, hCab, dCab);
		 }
		 glPopMatrix();
	 }
 }
 void CGLRenderer::DrawSupportFrame(float R, float h, int n)
 {
	 float siva[] = { 0.6f, 0.6f, 0.65f, 1.0f };
	 SetMaterial(siva);

	 float rLeg = R * 0.04f;			// poluprecnik svih valjaka
	 float zOff = R * 0.3f;				// razmak nosaca OD CENTRA
	 float xHalf = R * 1.2f / 2;			// POLA razmaka izmedju nogu

	 float legLen = sqrt(xHalf * xHalf + h * h);
	 float ugao = atan(xHalf / h) * 180 / PI;		// u STEPENE!

	 for (int s = 0; s < 2; s++)			// prednji i zadnji nosac
	 {
		 float z = (s == 0) ? zOff : -zOff;

		 // --- dve nagnute noge ---
		 for (int k = 0; k < 2; k++)
		 {
			 float sign = (k == 0) ? 1.0f : -1.0f;

			 glPushMatrix();
			 {
				 glTranslatef(sign * xHalf / 2, h / 2, z);	// 2. na sredinu noge
				 glRotatef(sign * ugao, 0, 0, 1);			// 1. nagni je
				 DrawRoller(rLeg, legLen, n);
			 }
			 glPopMatrix();
		 }

		 // --- tri horizontalne spojnice ---
		 for (int i = 1; i <= 3; i++)
		 {
			 float y = i * h / 4.0f;					// na h/4, h/2, 3h/4
			 float len = 2 * xHalf * (1 - y / h);		// gornje su KRACE

			 glPushMatrix();
			 {
				 glTranslatef(0, y, z);
				 glRotatef(90, 0, 0, 1);		// valjak iz Y u X pravac
				 DrawRoller(rLeg, len, n);
			 }
			 glPopMatrix();
		 }
	 }

	 // --- osovina tocka na visini h, spaja prednji i zadnji nosac ---
	 glPushMatrix();
	 {
		 glTranslatef(0, h, 0);
		 glRotatef(90, 1, 0, 0);			// valjak iz Y u Z pravac
		 DrawRoller(rLeg, 2 * zOff, n);
	 }
	 glPopMatrix();
 }

 void CGLRenderer::DrawPanoramicWheel(float delta, int nCab)
 {
	 double R = 2;
	 double h = 3;
	 // noseca konstrukcija - stoji na zemlji (y = 0), vrh na y = h
	 DrawSupportFrame(R, h, 12);
	 // tocak - podignut na visinu osovine
	 glPushMatrix();
	 {
		 glTranslatef(0, h, 0);
		 DrawWheel(R, R * 0.04f, nCab, delta);
	 }
	 glPopMatrix();
 }

void CGLRenderer::CalculatePosition()
{
	double alpha = TO_RAD(viewAngleXY);		// vertikalni ugao
	double beta = TO_RAD(viewAngleXZ);		// horizontalni ugao

	eyex = viewR * cos(alpha) * cos(beta);
	eyey = viewR * sin(alpha);				// bilo eyez - GRESKA!
	eyez = viewR * cos(alpha) * sin(beta);
}

void CGLRenderer::ZoomView(bool zoomIn)
{

	viewR+= zoomIn ? -0.5 : 0.5;

	
	CalculatePosition();
}

void CGLRenderer::RotateView(double dXY, double dXZ)
{
	viewAngleXY += dXY;
	viewAngleXZ += dXZ;

	if (viewAngleXY < -89)viewAngleXY = -89;
	if (viewAngleXY > 89)viewAngleXY = 89;
	CalculatePosition();
}

void CGLRenderer::RotateWheel(double d)
{
	delta += d;
}

void CGLRenderer::ChangeParts(int d)
{
	nParts += d;
	if (nParts < 4)nParts = 4;
	if (nParts > 12)nParts = 12;
}
