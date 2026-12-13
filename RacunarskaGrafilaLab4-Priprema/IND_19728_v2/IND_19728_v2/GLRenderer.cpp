#include "pch.h"
#include "GLRenderer.h"
#include <GL/gl.h>		// OpenGL iz Windows SDK-a
#include <GL/glu.h>		// GLU (gluPerspective, gluLookAt)
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#include <math.h>

// ==== POCETAK: CRTANJE ====

#define PI 3.14159265358979

static double ToRad(double deg)
{
	return deg * PI / 180.0;
}

// Tabela boja kuglica (R, G, B) – redosled odgovara konstantama BOJA_* iz GLRenderer.h
static const double BALL_COLORS[][3] =
{
	{ 0.9,  0.2,  0.2  },	// BOJA_CRVENA
	{ 0.1,  0.8,  0.8  },	// BOJA_TIRKIZNA
	{ 0.95, 0.95, 0.95 },	// BOJA_BELA
	{ 1.0,  0.5,  0.75 },	// BOJA_ROZE
	{ 0.2,  0.4,  0.95 },	// BOJA_PLAVA
	{ 0.2,  0.75, 0.3  },	// BOJA_ZELENA
	{ 0.6,  0.3,  0.85 },	// BOJA_LJUBICASTA
};

// ---------------------------------------------------------------------------
// Sfera poluprecnika r sa centrom u koordinatnom pocetku.
// alpha – "geografska sirina", od -90° (juzni pol) do +90° (severni pol), nSegAlpha delova
// beta  – "geografska duzina", od 0° do 360°, nSegBeta delova
// Tacka na sferi:  x = r cos(a) cos(b),  y = r sin(a),  z = r cos(a) sin(b)
// Svaki pojas izmedju dve susedne sirine crta se jednim GL_QUAD_STRIP-om.
// ---------------------------------------------------------------------------
void CGLRenderer::DrawSphere(double r, int nSegAlpha, int nSegBeta)
{
	double dAlpha = PI / nSegAlpha;
	double dBeta = 2 * PI / nSegBeta;

	for (int i = 0; i < nSegAlpha; i++)
	{
		double a1 = -PI / 2 + i * dAlpha;	// donja ivica pojasa
		double a2 = a1 + dAlpha;			// gornja ivica pojasa

		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= nSegBeta; j++)	// <= da bi se pojas zatvorio
		{
			double b = j * dBeta;
			glVertex3d(r * cos(a2) * cos(b), r * sin(a2), r * cos(a2) * sin(b));
			glVertex3d(r * cos(a1) * cos(b), r * sin(a1), r * cos(a1) * sin(b));
		}
		glEnd();
	}
}

// ---------------------------------------------------------------------------
// Cilindar (zarubljena kupa) duz y ose: donja osnova r1 u y = 0, gornja r2 u y = h.
// ---------------------------------------------------------------------------
void CGLRenderer::DrawCylinder(double h, double r1, double r2, int nSeg)
{
	double dAngle = 2 * PI / nSeg;

	// donja osnova
	glBegin(GL_TRIANGLE_FAN);
	glVertex3d(0, 0, 0);
	for (int i = 0; i <= nSeg; i++)
		glVertex3d(r1 * cos(i * dAngle), 0, r1 * sin(i * dAngle));
	glEnd();

	// gornja osnova
	glBegin(GL_TRIANGLE_FAN);
	glVertex3d(0, h, 0);
	for (int i = 0; i <= nSeg; i++)
		glVertex3d(r2 * cos(i * dAngle), h, r2 * sin(i * dAngle));
	glEnd();

	// omotac
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= nSeg; i++)
	{
		double c = cos(i * dAngle), s = sin(i * dAngle);
		glVertex3d(r2 * c, h, r2 * s);
		glVertex3d(r1 * c, 0, r1 * s);
	}
	glEnd();
}

// ---------------------------------------------------------------------------
// Kupa: osnova poluprecnika r u y = 0, vrh u (0, h, 0).
// ---------------------------------------------------------------------------
void CGLRenderer::DrawCone(double h, double r, int nSeg)
{
	double dAngle = 2 * PI / nSeg;

	// osnova
	glBegin(GL_TRIANGLE_FAN);
	glVertex3d(0, 0, 0);
	for (int i = 0; i <= nSeg; i++)
		glVertex3d(r * cos(i * dAngle), 0, r * sin(i * dAngle));
	glEnd();

	// omotac – lepeza iz vrha
	glBegin(GL_TRIANGLE_FAN);
	glVertex3d(0, h, 0);
	for (int i = 0; i <= nSeg; i++)
		glVertex3d(r * cos(i * dAngle), 0, r * sin(i * dAngle));
	glEnd();
}

// ---------------------------------------------------------------------------
// Koordinatne ose: x crvena, y zelena, z plava, duzine width.
// ---------------------------------------------------------------------------
void CGLRenderer::DrawAxis(double width)
{
	glLineWidth(2.0);
	glBegin(GL_LINES);
	glColor3d(1, 0, 0);  glVertex3d(0, 0, 0);  glVertex3d(width, 0, 0);
	glColor3d(0, 1, 0);  glVertex3d(0, 0, 0);  glVertex3d(0, width, 0);
	glColor3d(0, 0, 1);  glVertex3d(0, 0, 0);  glVertex3d(0, 0, width);
	glEnd();
	glLineWidth(1.0);
}

// ---------------------------------------------------------------------------
// Mreza u ravni y = 0, centrirana u koordinatnom pocetku.
// width – duz x ose, height – duz z ose.
// ---------------------------------------------------------------------------
void CGLRenderer::DrawGrid(double width, double height, int nSegW, int nSegH)
{
	double x0 = -width / 2, z0 = -height / 2;
	double dx = width / nSegW, dz = height / nSegH;

	glColor3d(1, 1, 1);
	glBegin(GL_LINES);
	for (int i = 0; i <= nSegW; i++)		// linije paralelne z osi
	{
		glVertex3d(x0 + i * dx, 0, z0);
		glVertex3d(x0 + i * dx, 0, z0 + height);
	}
	for (int j = 0; j <= nSegH; j++)		// linije paralelne x osi
	{
		glVertex3d(x0, 0, z0 + j * dz);
		glVertex3d(x0 + width, 0, z0 + j * dz);
	}
	glEnd();
}

// ---------------------------------------------------------------------------
// Kuglica poluprecnika r u koordinatnom pocetku, boja iz tabele BALL_COLORS.
// ---------------------------------------------------------------------------
void CGLRenderer::DrawBall(double r, int color)
{
	glColor3dv(BALL_COLORS[color]);
	DrawSphere(r, 20, 30);
}

// ---------------------------------------------------------------------------
// Veza duz +y ose, od y = 0 do y = len.
// SINGLE – cilindar r = 0.08;  CONE – kupa r = 0.18, siroka kod prve kuglice (y = 0),
// siljak kod druge (y = len).
// ---------------------------------------------------------------------------
void CGLRenderer::DrawBond(double len, int type, bool yellow)
{
	if (yellow)
		glColor3d(1, 0.88, 0);
	else
		glColor3d(0.55, 0.55, 0.6);

	if (type == CONE)
		DrawCone(len, 0.18, 16);
	else
		DrawCylinder(len, 0.08, 0.08, 16);
}

// ---------------------------------------------------------------------------
// Molekul, crtan hijerarhijski.
// Prelaz iz sistema kuglice A u sistem kuglice B (veza A–B):
//     glRotated(okret,  0, 1, 0);   // okret oko lokalne y
//     glRotated(otklon, 0, 0, 1);   // otklon oko lokalne z
//     DrawBond(duzina, ...);        // veza ide duz nove +y ose
//     glTranslated(0, duzina, 0);   // centar kuglice B je na kraju veze
// Posle toga +y osa sistema kuglice B gleda duz veze A–B.
// Svaka grana koja se posle vraca na istu kuglicu uokvirena je sa
// glPushMatrix / glPopMatrix.
//
// Stablo (v2):   K1 ─(zuta)─ K2 ─ K3 ─ K4
//                 │           ├─ K5
//                 │           └─ K6
//                 └─ K7 ─(kupasta)─ K8
// ---------------------------------------------------------------------------
void CGLRenderer::DrawFigure(double angle)
{
	glPushMatrix();

	// K1 – sistem sveta pomeren u (0, 2, 0)
	glTranslated(0, 2.0, 0);
	DrawBall(0.5, BOJA_PLAVA);					// K1

	// ---- grana K1 -> K2 (zuta veza) i sve iza nje: K2, K3, K4, K5, K6 ----
	glPushMatrix();
		// K1 -> K2: obicna, zuta, 1.75, okret 270, otklon 60
		glRotated(270, 0, 1, 0);
		glRotated(60, 0, 0, 1);
		DrawBond(1.75, SINGLE, true);

		// Okretanje dela iza zute veze: lokalna +y osa je sada osa veze K1–K2.
		glRotated(angle, 0, 1, 0);

		glTranslated(0, 1.75, 0);
		DrawBall(0.2, BOJA_CRVENA);				// K2

		// K2 -> K3 -> K4
		glPushMatrix();
			// K2 -> K3: obicna, 1.5, okret 180, otklon 80
			glRotated(180, 0, 1, 0);
			glRotated(80, 0, 0, 1);
			DrawBond(1.5, SINGLE, false);
			glTranslated(0, 1.5, 0);
			DrawBall(0.2, BOJA_ROZE);			// K3

			// K3 -> K4: obicna, 1, okret 180, otklon 30
			glRotated(180, 0, 1, 0);
			glRotated(30, 0, 0, 1);
			DrawBond(1.0, SINGLE, false);
			glTranslated(0, 1.0, 0);
			DrawBall(0.3, BOJA_CRVENA);			// K4
		glPopMatrix();

		// K2 -> K5: obicna, 1, okret 300, otklon 50
		glPushMatrix();
			glRotated(300, 0, 1, 0);
			glRotated(50, 0, 0, 1);
			DrawBond(1.0, SINGLE, false);
			glTranslated(0, 1.0, 0);
			DrawBall(0.2, BOJA_ZELENA);			// K5
		glPopMatrix();

		// K2 -> K6: obicna, 1.5, okret 60, otklon 65
		glPushMatrix();
			glRotated(60, 0, 1, 0);
			glRotated(65, 0, 0, 1);
			DrawBond(1.5, SINGLE, false);
			glTranslated(0, 1.5, 0);
			DrawBall(0.2, BOJA_BELA);			// K6
		glPopMatrix();
	glPopMatrix();

	// ---- grana K1 -> K7 -> K8 (ne okrece se) ----
	glPushMatrix();
		// K1 -> K7: obicna, 1.25, okret 0, otklon 90
		glRotated(0, 0, 1, 0);
		glRotated(90, 0, 0, 1);
		DrawBond(1.25, SINGLE, false);
		glTranslated(0, 1.25, 0);
		DrawBall(0.25, BOJA_LJUBICASTA);		// K7

		// K7 -> K8: kupasta, 1.5, okret 0, otklon 30
		glRotated(0, 0, 1, 0);
		glRotated(30, 0, 0, 1);
		DrawBond(1.5, CONE, false);
		glTranslated(0, 1.5, 0);
		DrawBall(0.3, BOJA_ROZE);				// K8
	glPopMatrix();

	glPopMatrix();
}

// ==== KRAJ: CRTANJE ====

// ---------------------------------------------------------------------------
// Konstruktor / kontekst / scena
// ---------------------------------------------------------------------------
CGLRenderer::CGLRenderer(void)
{
	m_hrc = NULL;
	m_angle = 0;

	m_camR = 14.0;
	m_camAzim = 45.0;
	m_camElev = 25.0;
	m_lookY = 2.5;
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
	glClearColor(0.5f, 0.75f, 1.0f, 1.0f);	// svetloplava pozadina
	glEnable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);					// osvetljenje se ne koristi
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
	gluPerspective(45, (double)w / (double)h, 0.1, 100);
	glMatrixMode(GL_MODELVIEW);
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

	// kamera na sferi poluprecnika m_camR oko tacke (0, m_lookY, 0)
	double az = ToRad(m_camAzim), el = ToRad(m_camElev);
	double eyeX = m_camR * cos(el) * sin(az);
	double eyeY = m_lookY + m_camR * sin(el);
	double eyeZ = m_camR * cos(el) * cos(az);
	gluLookAt(eyeX, eyeY, eyeZ, 0, m_lookY, 0, 0, 1, 0);

	DrawGrid(10, 10, 10, 10);
	DrawAxis(6);
	DrawFigure(m_angle);

	glFlush();
	SwapBuffers(pDC->m_hDC);
	//---------------------------------
	wglMakeCurrent(NULL, NULL);
}

void CGLRenderer::DestroyScene(CDC* pDC)
{
	wglMakeCurrent(pDC->m_hDC, m_hrc);
	wglMakeCurrent(NULL, NULL);
	if (m_hrc)
	{
		wglDeleteContext(m_hrc);
		m_hrc = NULL;
	}
}

// ---------------------------------------------------------------------------
// Upravljanje
// ---------------------------------------------------------------------------
void CGLRenderer::RotateYellow(double dAngle)
{
	m_angle += dAngle;
	if (m_angle >= 360) m_angle -= 360;
	if (m_angle < 0) m_angle += 360;
}

void CGLRenderer::RotateCamera(double dAzim, double dElev)
{
	m_camAzim += dAzim;
	m_camElev += dElev;
	// elevaciju ogranicavamo da kamera ne bi presla preko pola (up vektor bi se "prevrnuo")
	if (m_camElev > 89) m_camElev = 89;
	if (m_camElev < -89) m_camElev = -89;
}

void CGLRenderer::ZoomCamera(double dR)
{
	m_camR += dR;
	if (m_camR < 3) m_camR = 3;
	if (m_camR > 40) m_camR = 40;
}
