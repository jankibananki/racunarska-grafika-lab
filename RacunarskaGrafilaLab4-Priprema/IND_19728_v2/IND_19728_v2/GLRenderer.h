#pragma once

// Boje kuglica (indeksi u tabelu boja u GLRenderer.cpp)
#define BOJA_CRVENA    0
#define BOJA_TIRKIZNA  1
#define BOJA_BELA      2
#define BOJA_ROZE      3
#define BOJA_PLAVA     4
#define BOJA_ZELENA    5
#define BOJA_LJUBICASTA 6

// Tipovi veze
#define SINGLE 0   // obicna veza  - cilindar
#define CONE   1   // kupasta veza - kupa

class CGLRenderer
{
public:
	CGLRenderer(void);
	virtual ~CGLRenderer(void);

	bool CreateGLContext(CDC* pDC);			// kreira OpenGL Rendering Context
	void PrepareScene(CDC* pDC);			// inicijalizuje scenu
	void Reshape(CDC* pDC, int w, int h);	// poziva se kada se promeni velicina prozora
	void DrawScene(CDC* pDC);				// iscrtava scenu
	void DestroyScene(CDC* pDC);			// oslobadja resurse

	// --- osnovna tela ---
	void DrawSphere(double r, int nSegAlpha, int nSegBeta);
	void DrawCylinder(double h, double r1, double r2, int nSeg);
	void DrawCone(double h, double r, int nSeg);
	void DrawAxis(double width);
	void DrawGrid(double width, double height, int nSegW, int nSegH);

	// --- delovi molekula ---
	void DrawBall(double r, int color);
	void DrawBond(double len, int type, bool yellow);
	void DrawFigure(double angle);

	// --- upravljanje ---
	void RotateYellow(double dAngle);			// tasteri 1 / 2
	void RotateCamera(double dAzim, double dElev);	// strelice / mis
	void ZoomCamera(double dR);					// + / -

protected:
	HGLRC m_hrc;			// OpenGL Rendering Context

	double m_angle;			// ugao okretanja dela iza zute veze (stepeni)

	// kamera u sfernim koordinatama oko tacke (0, m_lookY, 0)
	double m_camR;			// rastojanje
	double m_camAzim;		// okret oko y ose (stepeni)
	double m_camElev;		// elevacija (stepeni)
	double m_lookY;
};
