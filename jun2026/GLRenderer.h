
#pragma once
#include "GL/gl.h"
class CGLRenderer
{
public:
	CGLRenderer(void); 
	virtual ~CGLRenderer(void);
		
	bool CreateGLContext(CDC* pDC);			// kreira OpenGL Rendering Context
	void PrepareScene(CDC* pDC);			// inicijalizuje scenu,
	void Reshape(CDC* pDC, int w, int h);	// kod koji treba da se izvrsi svaki put kada se promeni velicina prozora ili pogleda i
	void DrawScene(CDC* pDC);				// iscrtava scenu
	void DestroyScene(CDC* pDC);			// dealocira resurse alocirane u drugim funkcijama ove klase,

	void DrawRing(double r1, double r2, double h, int n);
	void DrawDisk(double R, double h, int n);

	GLuint LoadTexture(char* fileName);
	void DrawKeychain(double angInner, double angRing, double
		angSwing, GLuint tex, bool useTex);

	void SetMetalicMaterial();   // Stavka 6
	void DrawAxes();             // pomoćno, za orijentaciju dok razvijaš

	void CalculatePosition();
	void RotateView(double dXY, double dXZ);
	void ZoomView(bool zoomIn);

	void ChangeInner(double d) {
		angInner += d;
	}
	void ChangeRing(double d) {
		angRing += d;
	}
	void ChangeSwing(double d);

protected:
	HGLRC	 m_hrc;							//OpenGL Rendering Context 
	GLuint texLogo;
	double eyex = 0, eyey = 0, eyez = 0;
	double centerx = 0, centery = 0, centerz = 0;
	double upx = 0, upy = 1, upz = 0;

	double viewR = 5;
	double viewAngleXY = 20;
	double viewAngleXZ = 0;

	double angInner = 0;
	double angRing = 0;
	double angSwing = 0;

	

};
