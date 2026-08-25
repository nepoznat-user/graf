#include "StdAfx.h"
#include "GLRenderer.h"
#include "GL\gl.h"
#include "GL\glu.h"
#include "GL\glaux.h"
#include "GL\glut.h"
//#pragma comment(lib, "GL\\glut32.lib")
#include "DImage.h"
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
	glClearColor(0.6f, 0.6f, 0.6f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);


	float ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	float diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };

	float globalAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
	glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

	glEnable(GL_NORMALIZE);
	glShadeModel(GL_SMOOTH);


	texLogo = LoadTexture("logo.bmp");

	glEnable(GL_TEXTURE_2D);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DrawScene(CDC *pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	gluLookAt(eyex, eyey, eyez, centerx, centery, centerz,upx,upy,upz);
	
	float lightPos[] = { 2.0f,4.0f,3.0f,1.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

	
	//DrawRing(0.86, 1.12, 0.12, 40);
	DrawKeychain(angInner, angRing, angSwing, texLogo, true);

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::Reshape(CDC *pDC, int w, int h)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	//---------------------------------
	if (h == 0)h = 1;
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
	//---------------------------------
	glDeleteTextures(1, &texLogo);
	//---------------------------------
	wglMakeCurrent(NULL,NULL);
	if(m_hrc) 
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

void CGLRenderer::DrawRing(double r1, double r2, double h, int n)
{
	double hHalf = h / 2;
	double step = 2 * PI / n;
	
	//gornji obruc
	glNormal3f(0, 1, 0);
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= n; i++) {
			double a = i * step;
			double x = cos(a);
			double z = sin(a);

			glVertex3f(r2 * x, hHalf, r2 * z); //spoljasnja ivica
			glVertex3f(r1 * x, hHalf, r1 * z);//unutrasnja ivica
		}
	}
	glEnd();

	//donji obruc 
	glNormal3f(0, -1, 0);
	glBegin(GL_QUAD_STRIP);
	{
		for (int i = n; i >= 0; i--) {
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
		for (int i = 0; i <= n; i++) {
			double a = i * step;
			double x = cos(a);
			double z = sin(a);


			//napolje
			glNormal3f(x, 0, z);

			glVertex3f(r2 * x, -hHalf, r2 * z);//dole
			glVertex3f(r2 * x, hHalf, r2 * z);//gore
		}
	}
	glEnd();

	///unutransji omotac/rupa

	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= n; i++) {
			double a = i * step;
			double x = cos(a);
			double z = sin(a);
			//ka osi
			glNormal3f(-x, 0, -z);

			glVertex3f(r1 * x, hHalf, r1 * z);
			glVertex3f(r1 * x, -hHalf, r1 * z);
		}

	}
	glEnd();
}

void CGLRenderer::DrawDisk(double R, double h, int n)
{
	double hHalf = h / 2;
	double step = 2 * PI / n;

	//gornja baza
	glNormal3f(0, 1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		
		glTexCoord2d(0.5, 0.5);
		glVertex3f(0, hHalf, 0);
		for (int i = n; i >= 0; i--) {

			double a = i * step;

			double x = R * cos(a);
			double z = R * sin(a);
			
			
			glTexCoord2d(0.5 + 0.5 * cos(a), 0.5 + 0.5 * sin(a));
			glVertex3f(x, hHalf, z);

		}
	}
	glEnd();

	//donja baza

	glNormal3f(0, -1, 0);
	glBegin(GL_TRIANGLE_FAN);
	{
		glTexCoord2d(0.5, 0.5);
		glVertex3f(0, -hHalf, 0);
		for (int i = 0; i <= n; i++) {
			double a = i * step;

			double x = R * cos(a);
			double z = R * sin(a);

			glTexCoord2d(0.5 + 0.5 * cos(a), 0.5 + 0.5 * sin(a));
			glVertex3f(x, -hHalf, z);
		}
	}
	glEnd();

	//omotac

	glBegin(GL_QUAD_STRIP);
	{
		for (int i = 0; i <= n; i++) {
			double a = i * step;

			double x = R * cos(a);
			double z = R * sin(a);

			glNormal3f(cos(a), 0, sin(a));

			double s = (double)i / n;

			glTexCoord2d(s, 0);
			glVertex3f(x, -hHalf, z);

			glTexCoord2d(s, 1);
			glVertex3f(x, hHalf, z);
		}
	}
	glEnd();

}

GLuint CGLRenderer::LoadTexture(char* fileName)
{
	GLuint texID;
	DImage img;
	img.Load(CString(fileName));
	if (img.Height() == 0 || img.Width() == 0) {
		AfxMessageBox(CString("Greska pri ucitavanju fajla!") + fileName);

	}
	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

	glGenTextures(1, &texID);
	glBindTexture(GL_TEXTURE_2D, texID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, img.Width(), img.Height(), GL_BGRA_EXT, GL_UNSIGNED_BYTE, img.GetDIBBits());

	return texID;
}

void CGLRenderer::DrawKeychain(double angInner, double angRing, double angSwing, GLuint tex, bool useTex)
{

	int n = 40;
	glDisable(GL_TEXTURE_2D);//metalni delovi nemaju teksturu
	glColor3f(0.7, 0.7, 0.7);
	glPushMatrix();
	{
		glPushMatrix();
		{
			glRotated(90, 1, 0, 0); //USPRAVI Prsten
			DrawRing(0.44, 0.56, 0.08, n);
		}
		glPopMatrix();

		//kicma telo se ljulja oko alke
		glRotated(angSwing, 0, 0, 1);
		glTranslatef(0, -0.50, 0);


		glPushMatrix();
		{
			glRotatef(90, 0, 0, 1);//osa prstena y->x
			DrawRing(0.10, 0.17, 0.06,40);
		}
		glPopMatrix();
		//nosac
		glPushMatrix();
		{
			glTranslated(0, -0.30, 0);
			DrawDisk(0.07, 0.26, n);
		}
		glPopMatrix();
		//sklop prstenova
		glTranslated(0, -1.55, 0);
		glRotated(angRing, 0, 1, 0);//oba prstena oko vertikale

		glPushMatrix();
		{
			glRotated(90, 1, 0, 0);
			DrawRing(0.86, 1.12, 0.12, n);
		}
		glPopMatrix();

		glPushMatrix();
		{
			glTranslated(0, 0.83, 0);
			DrawDisk(0.03, 0.08, 16);
		}
		glPopMatrix();

		glRotated(angInner, 0, 1, 0);
		// ------- GRANA: unutrasnji prsten -------
		glPushMatrix();
		{
			glRotated(90, 1, 0, 0);
			DrawRing(0.64, 0.80, 0.10, n);
		}
		glPopMatrix();

		glPushMatrix();
		{
			glRotatef(90, 1, 0, 0);
			if (useTex)
			{
				glEnable(GL_TEXTURE_2D);
				glBindTexture(GL_TEXTURE_2D, tex);
				glEnable(GL_COLOR_MATERIAL);            // da glColor(1,1,1) prodje
				glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
				glColor3f(1, 1, 1);
			}

			DrawDisk(0.66, 0.06, n);

			glDisable(GL_COLOR_MATERIAL);
			glDisable(GL_TEXTURE_2D);
		}
		glPopMatrix();

	}
	glPopMatrix();
}

void CGLRenderer::SetMetalicMaterial()
{
	float amb[] = { 0.25f,0.25f,0.25f,1.0f };
	float diff[] = { 0.60f,0.60f,0.65f,1.0f };
	float specular[] = { 0.95f,0.95f,0.95f,1.0f };

	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, amb);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diff);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 64.0f);

}

void CGLRenderer::CalculatePosition()
{
	double alpha = TO_RAD(viewAngleXY);
	double beta = TO_RAD(viewAngleXZ);
	eyex = viewR * cos(alpha) * cos(beta);
	eyey = viewR * sin(alpha);
	eyez = viewR * cos(alpha)*sin(beta);
}

void CGLRenderer::RotateView(double dXY, double dXZ)
{
	viewAngleXY += dXY;
	viewAngleXZ += dXZ;

	if (viewAngleXY > 89)viewAngleXY = 89;
	if (viewAngleXY < -89)viewAngleXY = -89;

	CalculatePosition();
}

void CGLRenderer::ZoomView(bool zoomIn)
{
	 viewR+= zoomIn ? -0.2 : 0.2;
	 if (viewR < 1)viewR = 1;
	 if (viewR > 50)viewR = 50;
	 CalculatePosition();

}

void CGLRenderer::ChangeSwing(double d)
{
	angSwing += d;
	if (angSwing > 45)angSwing = 45;
	if (angSwing < -45)angSwing = -45;
}

