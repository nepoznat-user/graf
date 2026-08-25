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


	UINT LoadTexture(char* fileName);
	void SetMaterial(float diffuse[]);
	void DrawRoller(float r, float h, int nR, bool bHalf);
	void DrawCarouselPart(float r, float h, int n, float alpha);
	void DrawCarouselPartWithArm(float r, float h, int n, float alpha, float beta,
		float gamma, float slide);
	void DrawCarousel(float r, float h, int n, float alpha, float beta, float gamma,
		float slide, float delta, int nParts);
	void DrawAxes();
	void CalculatePosition();
	void ZoomView(bool zoomIn);
	void RotateView(double dXY, double dXZ);


	float alpha = 0;
	float beta = 0;
	float gamma = 0;
	float slide = 0;
	float delta = 0;
	int nParts = 5;
	int n = 20;
protected:
	HGLRC	 m_hrc;							//OpenGL Rendering Context 
	UINT texMetal;
	UINT texProstorija;
	double eyex = 0, eyey = 0, eyez = 0;
	double centerx = 0, centery = -1.5, centerz = 0;
	double upx = 0, upy = 1, upz = 0;

	double viewR = 3.5;
	double angleViewXY = 0;
	double angleViewXZ = 20;
	

	
};
