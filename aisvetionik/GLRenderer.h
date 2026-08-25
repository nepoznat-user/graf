#pragma once

class CGLRenderer
{
public:
	CGLRenderer(void);
	virtual ~CGLRenderer(void);

	bool CreateGLContext(CDC* pDC);
	void PrepareScene(CDC* pDC);
	void Reshape(CDC* pDC, int w, int h);
	void DrawScene(CDC* pDC);
	void DestroyScene(CDC* pDC);

	// --- kamera ---
	void CalculatePosition();
	void ZoomView(bool zoomIn);
	void RotateView(double dXY, double dXZ);

	// --- resursi / pomocne ---
	UINT LoadTexture(char* fileName);
	void SetMaterial(float diffuse[], float shininess, bool bEmissive);
	void SetupLighting();

	// --- primitive ---
	void DrawBox(float a, float b, float c);
	void DrawCylinder(float r1, float r2, float h, int n, bool bCaps);
	void DrawCone(float r, float h, int n);
	void DrawSphere(float R, int nu, int nv, bool bInner);

	// --- sklop ---
	void DrawLighthouse(float a, float H, int n, float alpha, float beta);

	// --- parametri modela (stavka 11) ---
	void RotateSpot(double d);        // Q / W
	void TiltSpot(double d);          // T / Y
	void ChangeSegments(int d);       // G / H
	void ToggleSpot();                // L

	float m_alpha = 0.0f;             // rotacija obrtnog dela
	float m_beta = -20.0f;            // nagib snopa, [-60, 10]
	int   m_n = 20;                   // segmenti po obodu, [3, 36]
	bool  m_spotOn = true;

protected:
	HGLRC m_hrc;

	UINT texCelik;
	UINT texNebo;
	UINT texBeton;

	// --- kamera (sferne koordinate oka oko centra scene) ---
	double eyex = 0, eyey = 0, eyez = 0;
	double centerx = 0, centery = 4, centerz = 0;
	double upx = 0, upy = 1, upz = 0;

	double viewR = 30;                // rastojanje oka od centra  [1, 38]
	double viewAngleXY = 20;          // elevacija               [-10, 85]
	double viewAngleXZ = 50;          // azimut
};