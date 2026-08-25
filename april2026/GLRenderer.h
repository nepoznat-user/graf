#pragma once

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


	void SetMaterial(float diffuse[]);
	void DrawRoller(float r, float h, int nR);
	void DrawCabin(float w, float h, float d);
	void DrawTorus(float R, float r, int nR, int nr);
	void DrawWheel(float R, float rTorus, int nCab, float delta);

	void DrawSupportFrame(float R, float h, int n);
	void DrawPanoramicWheel(float delta, int nCab);


	void CalculatePosition();
	void ZoomView(bool zoomIn);
	void RotateView(double dXY, double dXZ);
	void RotateWheel(double d);
	void ChangeParts(int d);
protected:
	HGLRC	 m_hrc; //OpenGL Rendering Context 

	double viewR = 20;
	double eyex = 0, eyey = 20, eyez = 0;
	double centerx = 0, centery = 3, centerz = 0;
	double upx = 0, upy = 1, upz = 0;

	double viewAngleXY =20;
	double viewAngleXZ = 60;
	double delta=0;
	int nParts = 10;

};
