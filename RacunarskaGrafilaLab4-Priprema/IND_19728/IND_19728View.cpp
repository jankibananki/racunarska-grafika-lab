
// IND_19728View.cpp : implementation of the CIND19728View class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "IND_19728.h"
#endif

#include "IND_19728Doc.h"
#include "IND_19728View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CIND19728View

IMPLEMENT_DYNCREATE(CIND19728View, CView)

BEGIN_MESSAGE_MAP(CIND19728View, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CIND19728View construction/destruction

CIND19728View::CIND19728View() noexcept
{
	m_bDragging = false;
}

CIND19728View::~CIND19728View()
{
}

BOOL CIND19728View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CIND19728View drawing

void CIND19728View::OnDraw(CDC* pDC)
{
	CIND19728Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	m_glRenderer.DrawScene(pDC);
}


// CIND19728View printing

BOOL CIND19728View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CIND19728View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CIND19728View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CIND19728View diagnostics

#ifdef _DEBUG
void CIND19728View::AssertValid() const
{
	CView::AssertValid();
}

void CIND19728View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CIND19728Doc* CIND19728View::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIND19728Doc)));
	return (CIND19728Doc*)m_pDocument;
}
#endif //_DEBUG


// CIND19728View message handlers


// ---------------------------------------------------------------------------
// OpenGL: pravljenje konteksta, promena velicine, inicijalizacija, unistavanje
// ---------------------------------------------------------------------------
int CIND19728View::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	CDC* pDC = GetDC();
	m_glRenderer.CreateGLContext(pDC);
	ReleaseDC(pDC);

	return 0;
}

void CIND19728View::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	CDC* pDC = GetDC();
	m_glRenderer.Reshape(pDC, cx, cy);
	ReleaseDC(pDC);
}

void CIND19728View::OnDestroy()
{
	CView::OnDestroy();

	CDC* pDC = GetDC();
	m_glRenderer.DestroyScene(pDC);
	ReleaseDC(pDC);
}

BOOL CIND19728View::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;	// OpenGL sam brise pozadinu – ovako nema treperenja
}

void CIND19728View::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	CDC* pDC = GetDC();
	m_glRenderer.PrepareScene(pDC);
	ReleaseDC(pDC);
}

// ---------------------------------------------------------------------------
// Kamera misem: prevlacenje levim tasterom okrece kameru, tockic zumira.
// ---------------------------------------------------------------------------
void CIND19728View::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bDragging = true;
	m_lastMouse = point;
	SetCapture();			// i dalje dobijamo poruke misa kad izadje iz prozora
	SetFocus();				// da bi tastatura radila posle klika
	CView::OnLButtonDown(nFlags, point);
}

void CIND19728View::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bDragging = false;
	ReleaseCapture();
	CView::OnLButtonUp(nFlags, point);
}

void CIND19728View::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_bDragging)
	{
		double dx = point.x - m_lastMouse.x;
		double dy = point.y - m_lastMouse.y;
		m_glRenderer.RotateCamera(-dx * 0.5, dy * 0.5);
		m_lastMouse = point;
		Invalidate();
	}
	CView::OnMouseMove(nFlags, point);
}

BOOL CIND19728View::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	m_glRenderer.ZoomCamera(zDelta > 0 ? -0.5 : 0.5);
	Invalidate();
	return TRUE;
}

// ---------------------------------------------------------------------------
// Tastatura:
//   1 / 2      – okretanje dela molekula iza zute veze za +5° / -5°
//   strelice   – okretanje kamere
//   + / -      – zum
// ---------------------------------------------------------------------------
void CIND19728View::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	switch (nChar)
	{
	case '1':         case VK_NUMPAD1:	m_glRenderer.RotateYellow(+5);		break;
	case '2':         case VK_NUMPAD2:	m_glRenderer.RotateYellow(-5);		break;
	case VK_LEFT:						m_glRenderer.RotateCamera(-5, 0);	break;
	case VK_RIGHT:						m_glRenderer.RotateCamera(+5, 0);	break;
	case VK_UP:							m_glRenderer.RotateCamera(0, +5);	break;
	case VK_DOWN:						m_glRenderer.RotateCamera(0, -5);	break;
	case VK_ADD:      case VK_OEM_PLUS:	m_glRenderer.ZoomCamera(-0.5);		break;
	case VK_SUBTRACT: case VK_OEM_MINUS:m_glRenderer.ZoomCamera(+0.5);		break;
	default:
		CView::OnKeyDown(nChar, nRepCnt, nFlags);
		return;
	}
	Invalidate();
}
