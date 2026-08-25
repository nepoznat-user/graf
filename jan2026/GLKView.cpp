
// GLKView.cpp : implementation of the CGLKView class
//

#include "stdafx.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "GLK.h"
#endif

#include "GLKDoc.h"
#include "GLKView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CGLKView

IMPLEMENT_DYNCREATE(CGLKView, CView)

BEGIN_MESSAGE_MAP(CGLKView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CGLKView construction/destruction

CGLKView::CGLKView()
{
	// TODO: add construction code here

}

CGLKView::~CGLKView()
{
}

BOOL CGLKView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CGLKView drawing

void CGLKView::OnDraw(CDC* pDC)
{
	CGLKDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	m_glRenderer.DrawScene(pDC); 
}


// CGLKView printing

BOOL CGLKView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CGLKView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CGLKView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CGLKView diagnostics

#ifdef _DEBUG
void CGLKView::AssertValid() const
{
	CView::AssertValid();
}

void CGLKView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CGLKDoc* CGLKView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CGLKDoc)));
	return (CGLKDoc*)m_pDocument;
}
#endif //_DEBUG


// CGLKView message handlers


int CGLKView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	CDC* pDC = GetDC();
	m_glRenderer.CreateGLContext(pDC);
	ReleaseDC(pDC);

	return 0;
}


void CGLKView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);

	CDC* pDC = GetDC();
	m_glRenderer.Reshape(pDC, cx, cy);
	ReleaseDC(pDC);
}


void CGLKView::OnDestroy()
{
	CView::OnDestroy();

	CDC* pDC = GetDC();
	m_glRenderer.DestroyScene(pDC);
	ReleaseDC(pDC);	
}


BOOL CGLKView::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}


void CGLKView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	CDC* pDC = GetDC();
	m_glRenderer.PrepareScene(pDC);
	ReleaseDC(pDC);
}

void CGLKView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	switch (nChar)
	{
		// ---- a) rotacija posmatraca oko Y ose, po 5 ----
	case VK_LEFT:   m_glRenderer.RotateView(-5, 0); break;
	case VK_RIGHT:  m_glRenderer.RotateView(5, 0); break;

		// ---- b) rotacija posmatraca navise/nanize, po 5 ----
	case VK_UP:     m_glRenderer.RotateView(0, 5); break;
	case VK_DOWN:   m_glRenderer.RotateView(0, -5); break;

		// ---- c) priblizavanje / udaljavanje, po 0.5 ----
	case 'A':       m_glRenderer.ZoomView(true);  break;
	case 'S':       m_glRenderer.ZoomView(false); break;

		// ---- d) gamma: zglob u vertikalnoj ravni, [-10, 20] ----
	case 'Q':
		m_glRenderer.gamma -= 5;
		if (m_glRenderer.gamma < -10) m_glRenderer.gamma = -10;
		break;
	case 'W':
		m_glRenderer.gamma += 5;
		if (m_glRenderer.gamma > 20) m_glRenderer.gamma = 20;
		break;

		// ---- e) beta: nagib korpe, [-20, 20] ----
	case 'E':
		m_glRenderer.beta -= 5;
		if (m_glRenderer.beta < -20) m_glRenderer.beta = -20;
		break;
	case 'R':
		m_glRenderer.beta += 5;
		if (m_glRenderer.beta > 20) m_glRenderer.beta = 20;
		break;

		// ---- f) alpha: korpa oko svoje ose, bez ogranicenja ----
	case 'T':       m_glRenderer.alpha -= 5; break;
	case 'Y':       m_glRenderer.alpha += 5; break;

		// ---- g) slide: klizanje nosaca, po 0.025, [-0.1, 0.1] ----
	case 'U':
		m_glRenderer.slide -= 0.025f;
		if (m_glRenderer.slide < -0.1f) m_glRenderer.slide = -0.1f;
		break;
	case 'I':
		m_glRenderer.slide += 0.025f;
		if (m_glRenderer.slide > 0.1f) m_glRenderer.slide = 0.1f;
		break;

		// ---- h) delta: ceo ringispil oko svoje ose ----
	case 'D':       m_glRenderer.delta -= 5; break;
	case 'F':       m_glRenderer.delta += 5; break;

		// ---- i) nParts: broj korpi, [4, 6] ----
	case 'G':
		m_glRenderer.nParts--;
		if (m_glRenderer.nParts < 4) m_glRenderer.nParts = 4;
		break;
	case 'H':
		m_glRenderer.nParts++;
		if (m_glRenderer.nParts > 6) m_glRenderer.nParts = 6;
		break;
	}

	Invalidate(FALSE);      // <<< BEZ OVOGA SE SLIKA NE MENJA
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
