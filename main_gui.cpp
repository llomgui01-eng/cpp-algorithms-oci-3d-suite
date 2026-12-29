#include <wx/wx.h>
#include <wx/spinctrl.h>
#include <chrono>
#include <cstdlib>
#include "stdafx.h"
#include "Classb.h"
#include "cmaths.h"
#include "igraph.h"

class CameraDialog : public wxDialog {
public:
    wxSpinCtrlDouble *spFocale, *spRayon, *spScale;
    CameraDialog(wxWindow* parent, double foc, double ray, double sc)
        : wxDialog(parent, wxID_ANY, "Parametres Camera & Projection", wxDefaultPosition, wxSize(340, 220)) {
        wxBoxSizer* vbox = new wxBoxSizer(wxVERTICAL);
        wxFlexGridSizer* grid = new wxFlexGridSizer(3, 2, 10, 10);
        grid->Add(new wxStaticText(this, wxID_ANY, "Focale (TCameraP) :"), 0, wxALIGN_CENTER_VERTICAL);
        spFocale = new wxSpinCtrlDouble(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 5.0, 2000.0, foc, 10.0);
        grid->Add(spFocale, 1, wxEXPAND);
        grid->Add(new wxStaticText(this, wxID_ANY, "Rayon (TCamFish) :"), 0, wxALIGN_CENTER_VERTICAL);
        spRayon = new wxSpinCtrlDouble(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 10.0, 2000.0, ray, 20.0);
        grid->Add(spRayon, 1, wxEXPAND);
        grid->Add(new wxStaticText(this, wxID_ANY, "Echelle Document :"), 0, wxALIGN_CENTER_VERTICAL);
        spScale = new wxSpinCtrlDouble(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0.1, 20.0, sc, 0.2);
        grid->Add(spScale, 1, wxEXPAND);
        vbox->Add(grid, 1, wxALL | wxEXPAND, 15);
        vbox->Add(CreateButtonSizer(wxOK | wxCANCEL), 0, wxALIGN_CENTER | wxBOTTOM, 10);
        SetSizerAndFit(vbox);
    }
};
class SourisFrame : public wxFrame {
public:
    TDocCoo* docCoo;
    TCameraO* camO;
    TCameraP* camP;
    TCamFish* camF;
    int camMode = 0, sceneMode = 0;
    double focale = 250.0, fishRay = 300.0;
    TPolyEdre* cube;
    TPolyLine *axeX, *axeY, *axeZ;
    TGBTree* avlTree;
    TABTree* abTree;
    TGraphe* geoGraph;
    TList *geoNodes, *geoArcs;
    bool dragging = false;
    wxPoint lastMouse;

    SourisFrame() : wxFrame(nullptr, wxID_ANY, "Souris3DBMS - 3D, AVL & Graphes", wxDefaultPosition, wxSize(980, 680)) {
        docCoo = new TDocCoo(MM_TEXT); docCoo->Scale(1.6);
        camO = new TCameraO(3, 0.0); camP = new TCameraP(focale, 800.0, 600.0, 3); camF = new TCamFish(fishRay);
        docCoo->CamDoc = camO;
        BuildScene3D(); BuildSceneAVL(); BuildSceneGraph(); BuildSceneAB();

        Bind(wxEVT_PAINT, &SourisFrame::OnPaint, this);
        Bind(wxEVT_LEFT_DOWN, [this](wxMouseEvent& e) { SetFocus(); dragging = true; lastMouse = e.GetPosition(); });
        Bind(wxEVT_LEFT_UP, [this](wxMouseEvent&) { dragging = false; });
        Bind(wxEVT_MOTION, [this](wxMouseEvent& e) {
            if (dragging && e.Dragging() && sceneMode == 0) {
                wxPoint cur = e.GetPosition();
                cube->RotCtrSCUObj(1, (cur.x - lastMouse.x) * 0.015);
                cube->RotCtrSCUObj(0, (cur.y - lastMouse.y) * 0.015);
                lastMouse = cur; Refresh();
            }
        });
        Bind(wxEVT_MOUSEWHEEL, [this](wxMouseEvent& e) { docCoo->Scale(e.GetWheelRotation() > 0 ? 1.15 : 0.87); Refresh(); });
        auto openParams = [this]() {
            CameraDialog dlg(this, focale, fishRay, docCoo->GetScalDoc());
            if (dlg.ShowModal() == wxID_OK) {
                focale = dlg.spFocale->GetValue(); fishRay = dlg.spRayon->GetValue();
                if (docCoo->GetScalDoc() > 0) docCoo->Scale(dlg.spScale->GetValue() / docCoo->GetScalDoc());
                SetCameraMode(camMode);
            }
        };

        Bind(wxEVT_RIGHT_DOWN, [this, openParams](wxMouseEvent&) {
            wxMenu menu;
            menu.AppendRadioItem(201, "Scene 1 : Cube 3D & Axes [F7]")->Check(sceneMode == 0);
            menu.AppendRadioItem(202, "Scene 2 : Arbre AVL (TGBTree::Draw) [F8]")->Check(sceneMode == 1);
            menu.AppendRadioItem(203, "Scene 3 : Graphe Geographique (TGraphe) [F9]")->Check(sceneMode == 2);
            menu.AppendRadioItem(205, "Scene 4 : Arbre (2,4) (TABTree::Draw)")->Check(sceneMode == 3);
            menu.Append(204, "  -> Inserer cle aleatoire dans AVL [F10]");
            menu.AppendSeparator();
            menu.AppendRadioItem(101, "Camera Orthogonale (TCameraO) [F1]")->Check(camMode == 0);
            menu.AppendRadioItem(102, "Camera Perspective (TCameraP) [F2]")->Check(camMode == 1);
            menu.AppendRadioItem(103, "Camera Fisheye (TCamFish) [F3]")->Check(camMode == 2);
            menu.AppendSeparator();
            menu.Append(104, "Parametres Camera & Echelle... [F4]");
            menu.Append(105, "Reinitialiser la vue [F5]");
            menu.Append(106, "Lancer Bench 3D (1000 frames) [F6]");
            int sel = GetPopupMenuSelectionFromUser(menu);
            if (sel == 201) { sceneMode = 0; Refresh(); }
            else if (sel == 202) { sceneMode = 1; SetCameraMode(0); }
            else if (sel == 203) { sceneMode = 2; SetCameraMode(0); }
            else if (sel == 205) { sceneMode = 3; SetCameraMode(0); }
            else if (sel == 204) InsertRandomAVL();
            else if (sel == 101) SetCameraMode(0);
            else if (sel == 102) SetCameraMode(1);
            else if (sel == 103) SetCameraMode(2);
            else if (sel == 104) openParams();
            else if (sel == 105) { if (docCoo->GetScalDoc() > 0) docCoo->Scale(1.6 / docCoo->GetScalDoc()); Refresh(); }
            else if (sel == 106) RunBench3D();
        });

        Bind(wxEVT_CHAR_HOOK, [this, openParams](wxKeyEvent& e) {
            int k = e.GetKeyCode();
            if (k == WXK_LEFT && sceneMode == 0)  cube->RotCtrSCUObj(1, -0.1);
            if (k == WXK_RIGHT && sceneMode == 0) cube->RotCtrSCUObj(1,  0.1);
            if (k == WXK_UP && sceneMode == 0)    cube->RotCtrSCUObj(0, -0.1);
            if (k == WXK_DOWN && sceneMode == 0)  cube->RotCtrSCUObj(0,  0.1);
            if (k == '1') { sceneMode = 0; Refresh(); return; }
            if (k == '2') { sceneMode = 1; SetCameraMode(0); return; }
            if (k == '3') { sceneMode = 2; SetCameraMode(0); return; }
            if (k == '4') { sceneMode = 3; SetCameraMode(0); return; }
            if (k == '+' || k == '=' || k == WXK_SPACE) { InsertRandomAVL(); return; }
            if (k == 'O' || k == 'o') { SetCameraMode(0); return; }
            if (k == 'P' || k == 'p') { SetCameraMode(1); return; }
            if (k == 'F' || k == 'f') { SetCameraMode(2); return; }
            if (k == 'C' || k == 'c') { openParams(); return; }
            if (k == 'R' || k == 'r') { if (docCoo->GetScalDoc() > 0) docCoo->Scale(1.6 / docCoo->GetScalDoc()); Refresh(); return; }
            if (k == 'B' || k == 'b') { RunBench3D(); return; }
            if (k == WXK_F1)  { SetCameraMode(0); return; }
            if (k == WXK_F2)  { SetCameraMode(1); return; }
            if (k == WXK_F3)  { SetCameraMode(2); return; }
            if (k == WXK_F4)  { openParams(); return; }
            if (k == WXK_F5)  { if (docCoo->GetScalDoc() > 0) docCoo->Scale(1.6 / docCoo->GetScalDoc()); Refresh(); return; }
            if (k == WXK_F6)  { RunBench3D(); return; }
            if (k == WXK_F7)  { sceneMode = 0; Refresh(); return; }
            if (k == WXK_F8)  { sceneMode = 1; SetCameraMode(0); return; }
            if (k == WXK_F9)  { sceneMode = 2; SetCameraMode(0); return; }
            if (k == WXK_F10) { InsertRandomAVL(); return; }
            Refresh();
        });
    }
    void BuildScene3D() {
        double s = 60.0;
        TVect *p0 = new TVect(-s,-s,-s), *p1 = new TVect(s,-s,-s), *p2 = new TVect(s,s,-s), *p3 = new TVect(-s,s,-s);
        TVect *p4 = new TVect(-s,-s, s), *p5 = new TVect(s,-s, s), *p6 = new TVect(s,s, s), *p7 = new TVect(-s,s, s);
        cube = new TPolyEdre();
        TPolyGon* f1 = new TPolyGon(RGB(220, 80, 80));  f1->AddPoint(p0, p1, p2, p3, NULL);
        TPolyGon* f2 = new TPolyGon(RGB(80, 180, 100)); f2->AddPoint(p4, p5, p6, p7, NULL);
        TPolyGon* f3 = new TPolyGon(RGB(80, 130, 220)); f3->AddPoint(p0, p1, p5, p4, NULL);
        TPolyGon* f4 = new TPolyGon(RGB(230, 190, 60)); f4->AddPoint(p2, p3, p7, p6, NULL);
        cube->AddFace(f1); cube->AddFace(f2); cube->AddFace(f3); cube->AddFace(f4);
        cube->MovObj(TVect(0.0, 0.0, 450.0)); cube->CentreGrav();
        cube->RotCtrSCUObj(0, 0.45); cube->RotCtrSCUObj(1, 0.65);
        axeX = new TPolyLine(RGB(220, 40, 40), 2); axeX->AddPoint(new TVect(0,0,450), new TVect(120,0,450), NULL);
        axeY = new TPolyLine(RGB(40, 180, 40), 2); axeY->AddPoint(new TVect(0,0,450), new TVect(0,120,450), NULL);
        axeZ = new TPolyLine(RGB(40, 80, 220), 2); axeZ->AddPoint(new TVect(0,0,450), new TVect(0,0,570), NULL);
    }

    void BuildSceneAVL() {
        avlTree = new TGBTree();
        avlTree->tf = 28; avlTree->deltaX = 0; avlTree->deltaY = 120;
        int keys[] = {50, 25, 75, 12, 37, 62, 88, 6, 18, 30, 43, 55, 70, 82, 95};
        for (int k : keys) avlTree->InsKey(new TReel((double)k), NULL);
    }

    void BuildSceneAB() {
        abTree = new TABTree(2, 4);
        abTree->tf = 26;
        abTree->SetPosition(-260, 120);
        int keys[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 15, 25, 35, 45, 55, 65, 75, 85};
        for (int k : keys) abTree->InsKey(new TKeyObj(new TLong((long)k), NULL));
    }

    void InsertRandomAVL() { int v = 1 + rand() % 99; if (sceneMode == 3) { abTree->InsKey(new TKeyObj(new TLong((long)v), NULL)); } else { sceneMode = 1; avlTree->InsKey(new TReel((double)v), NULL); } Refresh(); }
    void BuildSceneGraph() {
        geoGraph = new TGraphe(); geoNodes = new TList(); geoArcs = new TList();
        TVect vP(-120.0, 80.0), vL(40.0, -40.0), vM(60.0, -150.0), vB(-180.0, -80.0), vLi(-90.0, 160.0), vN(-210.0, 40.0), vS(140.0, 90.0);
        auto* nP  = new TGraphGraphicNode("HUB PARIS", vP, 36, 16, RGB(220, 50, 50));
        auto* nL  = new TGraphGraphicNode("HUB LYON", vL, 32, 14, RGB(230, 130, 30));
        auto* nM  = new TGraphGraphicNode("PORT MARSEILLE", vM, 30, 12, RGB(40, 120, 220));
        auto* nB  = new TGraphGraphicNode("RELAIS BORDEAUX", vB, 24, 8, RGB(50, 170, 90));
        auto* nLi = new TGraphGraphicNode("RELAIS LILLE", vLi, 24, 8, RGB(50, 170, 90));
        auto* nN  = new TGraphGraphicNode("CAPTEUR NANTES", vN, 18, 0, RGB(140, 70, 200));
        auto* nS  = new TGraphGraphicNode("CAPTEUR STRASBOURG", vS, 18, 0, RGB(140, 70, 200));
        geoNodes->Append(nP, NULL); geoNodes->Append(nL, NULL); geoNodes->Append(nM, NULL); geoNodes->Append(nB, NULL); geoNodes->Append(nLi, NULL); geoNodes->Append(nN, NULL); geoNodes->Append(nS, NULL);
        auto addArc = [&](TGraphGraphicNode* a, TGraphGraphicNode* b, int ep, COLORREF col, TVect* via = nullptr) {
            TList* pts = new TList(); pts->Append(new TVect(*(a->position)), NULL);
            if (via) pts->Append(via, NULL);
            pts->Append(new TVect(*(b->position)), NULL);
            auto* arc = new TGraphGraphicArc(pts, ep, col); arc->FromNode = a; arc->ToNode = b; geoArcs->Append(arc, NULL);
        };
        addArc(nP, nL, 4, RGB(210, 45, 45), new TVect(-30.0, 10.0));
        addArc(nL, nM, 4, RGB(210, 45, 45), new TVect(65.0, -95.0));
        addArc(nP, nLi, 3, RGB(40, 110, 210));
        addArc(nP, nB, 3, RGB(40, 110, 210), new TVect(-160.0, 0.0));
        addArc(nP, nS, 2, RGB(80, 150, 90), new TVect(10.0, 105.0));
        addArc(nB, nN, 2, RGB(120, 90, 180)); addArc(nN, nP, 2, RGB(120, 90, 180));
        addArc(nL, nS, 2, RGB(80, 150, 90), new TVect(110.0, 20.0));
    }

    void SetCameraMode(int mode) {
        camMode = mode;
        if (mode == 0) docCoo->CamDoc = camO;
        else if (mode == 1) { camP->focale = focale; docCoo->CamDoc = camP; }
        else { camF->Ray = fishRay; docCoo->CamDoc = camF; }
        Refresh();
    }

    void RunBench3D() {
        using Clk = std::chrono::high_resolution_clock;
        wxClientDC dc(this); wxSize sz = GetClientSize();
        auto t0 = Clk::now();
        for (int i = 0; i < 1000; ++i) {
            cube->RotCtrSCUObj(1, 0.02); cube->RotCtrSCUObj(0, 0.013);
            dc.SetDeviceOrigin(0, 0); dc.SetBrush(*wxWHITE_BRUSH); dc.DrawRectangle(sz);
            dc.SetDeviceOrigin(sz.x / 2, sz.y / 2); CDC mfcDC(&dc);
            axeX->Draw(&mfcDC, docCoo); axeY->Draw(&mfcDC, docCoo); axeZ->Draw(&mfcDC, docCoo); cube->Draw(&mfcDC, docCoo);
        }
        double ms = std::chrono::duration<double, std::milli>(Clk::now() - t0).count();
        CString msg; msg.Format("1000 frames en %.2f ms (%.1f FPS)", ms, 1000000.0 / ms);
        wxMessageBox((const char*)msg, "Bench 3D", wxOK | wxICON_INFORMATION, this); Refresh();
    }

    void ExportScreenshots() {
        wxInitAllImageHandlers();
        const char* files[] = {"docs/preview_3d.png", "docs/preview_avl.png", "docs/preview_graph.png", "docs/preview_abtree.png"};
        for (int m = 0; m < 4; ++m) {
            sceneMode = m;
            wxBitmap bmp(980, 680);
            wxMemoryDC dc(bmp);
            dc.SetBrush(*wxWHITE_BRUSH);
            dc.DrawRectangle(0, 0, 980, 680);
            CDC hudDC(&dc);
            const char* sc[] = {"1: Cube 3D", "2: Arbre AVL (TGBTree)", "3: Graphe Geo (TGraphe)", "4: Arbre (2,4) (TABTree)"};
            CString hud; hud.Format("Souris3DBMS - Scene %s | Portage Linux wxWidgets", sc[sceneMode]);
            hudDC.SetTextColor(RGB(20, 30, 50)); hudDC.TextOut(15, 12, hud);
            dc.SetDeviceOrigin(490, 340);
            CDC mfcDC(&dc);
            if (sceneMode == 0) { axeX->Draw(&mfcDC, docCoo); axeY->Draw(&mfcDC, docCoo); axeZ->Draw(&mfcDC, docCoo); cube->Draw(&mfcDC, docCoo); }
            else if (sceneMode == 1) avlTree->Draw(&mfcDC, docCoo);
            else if (sceneMode == 2) {
                for (long i = 0; i < geoArcs->Cardinal(); ++i) ((TGraphGraphicArc*)&((*geoArcs)[i]))->Draw(&mfcDC, docCoo);
                for (long i = 0; i < geoNodes->Cardinal(); ++i) ((TGraphGraphicNode*)&((*geoNodes)[i]))->Draw(&mfcDC, docCoo);
            } else abTree->Draw(&mfcDC, docCoo);
            dc.SelectObject(wxNullBitmap);
            bmp.SaveFile(files[m], wxBITMAP_TYPE_PNG);
        }
    }

    void OnPaint(wxPaintEvent&) {
        wxPaintDC dc(this); wxSize sz = GetClientSize();
        dc.SetBrush(*wxWHITE_BRUSH); dc.DrawRectangle(sz);
        CDC hudDC(&dc);
        const char* sc[] = {"1: Cube 3D", "2: Arbre AVL (TGBTree)", "3: Graphe Geo (TGraphe)", "4: Arbre (2,4) (TABTree)"};
        CString hud; hud.Format("Scene: %s | Zoom: %.2f | Clic Droit ou [1]=3D [2]=AVL [3]=Graphe [4]=Arbre(a,b) [Espace/+]=+Cle [O/P/F]=Cam [C]=Params [R]=Reset [B]=Bench", sc[sceneMode], docCoo->GetScalDoc());
        hudDC.SetTextColor(RGB(20, 30, 50)); hudDC.TextOut(15, 12, hud);
        dc.SetDeviceOrigin(sz.x / 2, sz.y / 2); CDC mfcDC(&dc);
        if (sceneMode == 0) { axeX->Draw(&mfcDC, docCoo); axeY->Draw(&mfcDC, docCoo); axeZ->Draw(&mfcDC, docCoo); cube->Draw(&mfcDC, docCoo); }
        else if (sceneMode == 1) avlTree->Draw(&mfcDC, docCoo);
        else if (sceneMode == 3) abTree->Draw(&mfcDC, docCoo);
        else {
            for (long i = 0; i < geoArcs->Cardinal(); ++i) ((TGraphGraphicArc*)&((*geoArcs)[i]))->Draw(&mfcDC, docCoo);
            for (long i = 0; i < geoNodes->Cardinal(); ++i) ((TGraphGraphicNode*)&((*geoNodes)[i]))->Draw(&mfcDC, docCoo);
        }
    }
};
class SourisGuiApp : public wxApp { public: bool OnInit() override {
        SourisFrame* f = new SourisFrame();
        if (argc > 1 && wxString(argv[1]) == "--export-screenshots") { f->ExportScreenshots(); f->Destroy(); return false; }
        f->Show(true); return true;
    } };
wxIMPLEMENT_APP(SourisGuiApp);
