#pragma once
#include "GL/gl.h"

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

	UINT LoadTexture(char* fileName);
	void SetMaterial(float diffuse[]);
	void DrawRoller(float r, float h, int n, bool bHalf);
	void DrawRing(double r1, double r2, double h, int n);
	void DrawTorus(float R, float r, int nR, int nr);
	void DrawSeat(float w, float h, float d);
	void DrawSwing(float r, float h, int n, float beta, float clr[]);
	void DrawCarousel(float r, float h, int n, float alpha, float beta, float gamma,
		float slide, int nSeats);

	void CalculatePosition();
	void RotateView(double dXY, double dXZ);
	void ZoomView(bool zoomIn);

	void ChangeGamma(float d)
	{
		gamma += d;
		if (gamma > 15) gamma = 15;
		if (gamma < -15) gamma = -15;
	}

	void ChangeBeta(float d)
	{
		beta += d;
		if (beta > 45) beta = 45;
		if (beta < 0) beta = 0;
	}

	void ChangeAlpha(float d)
	{
		alpha += d;
	}

	void ChangeSlide(float d)
	{
		slide += d;
		if (slide > 0.6f) slide = 0.6f;
		if (slide < 0) slide = 0;
	}

	void ChangeSeats(int d)
	{
		nSeats += d;
		if (nSeats > 8) nSeats = 8;
		if (nSeats < 4) nSeats = 4;
	}

protected:
	HGLRC m_hrc;

	UINT texSator;
	UINT texMetal;

	double eyex = 0;
	double eyey = 0;
	double eyez = 0;
	double centerx = 0;
	double centery = 0;
	double centerz = 0;
	double upx = 0;
	double upy = 1;
	double upz = 0;

	double viewR = 8;
	double viewAngleXY = 15;
	double viewAngleXZ = 45;

	float alpha = 0;
	float beta = 0;
	float gamma = 0;
	float slide = 0;
	int nSeats = 6;
};

