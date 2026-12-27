#define USE_WX_GUI
#include <wx/wx.h>
#include <wx/spinctrl.h>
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
    int camMode = 0;
    double focale = 250.0, fishRay = 300.0;
    TPolyEdre* cube;
    TPolyLine *axeX, *axeY, *axeZ;
    TCircle* repereCercle;
    bool dragging = false;
    wxPoint lastMouse;

    SourisFrame() : wxFrame(nullptr, wxID_ANY, "Souris3DBMS - Moteur Graphique 2D/3D", wxDefaultPosition, wxSize(900, 660)) {
        docCoo = new TDocCoo(MM_TEXT);
        docCoo->Scale(2.0);
        camO = new TCameraO(3, 0.0);
        camP = new TCameraP(focale, 800.0, 600.0, 3);
        camF = new TCamFish(fishRay);
        docCoo->CamDoc = camO;
        BuildScene();

        Bind(wxEVT_PAINT, &SourisFrame::OnPaint, this);
        Bind(wxEVT_LEFT_DOWN, [this](wxMouseEvent& e) { SetFocus(); dragging = true; lastMouse = e.GetPosition(); });
        Bind(wxEVT_LEFT_UP, [this](wxMouseEvent&) { dragging = false; });
        Bind(wxEVT_MOTION, [this](wxMouseEvent& e) {
            if (dragging && e.Dragging()) {
                wxPoint cur = e.GetPosition();
                cube->RotCtrSCUObj(1, (cur.x - lastMouse.x) * 0.015);
                cube->RotCtrSCUObj(0, (cur.y - lastMouse.y) * 0.015);
                lastMouse = cur;
                Refresh();
            }
        });
        Bind(wxEVT_MOUSEWHEEL, [this](wxMouseEvent& e) {
            docCoo->Scale(e.GetWheelRotation() > 0 ? 1.15 : 0.87);
            Refresh();
        });
        auto openParams = [this]() {
            CameraDialog dlg(this, focale, fishRay, docCoo->GetScalDoc());
            if (dlg.ShowModal() == wxID_OK) {
                focale = dlg.spFocale->GetValue();
                fishRay = dlg.spRayon->GetValue();
                if (docCoo->GetScalDoc() > 0) docCoo->Scale(dlg.spScale->GetValue() / docCoo->GetScalDoc());
                SetCameraMode(camMode);
            }
        };

        Bind(wxEVT_RIGHT_DOWN, [this, openParams](wxMouseEvent&) {
            wxMenu menu;
            menu.AppendRadioItem(101, "Camera Orthogonale (TCameraO) [F1]")->Check(camMode == 0);
            menu.AppendRadioItem(102, "Camera Perspective (TCameraP) [F2]")->Check(camMode == 1);
            menu.AppendRadioItem(103, "Camera Fisheye (TCamFish) [F3]")->Check(camMode == 2);
            menu.AppendSeparator();
            menu.Append(104, "Parametres Camera & Echelle... [F4]");
            menu.Append(105, "Reinitialiser la vue [F5]");
            int sel = GetPopupMenuSelectionFromUser(menu);
            if (sel == 101) SetCameraMode(0);
            else if (sel == 102) SetCameraMode(1);
            else if (sel == 103) SetCameraMode(2);
            else if (sel == 104) openParams();
            else if (sel == 105) { if (docCoo->GetScalDoc() > 0) docCoo->Scale(2.0 / docCoo->GetScalDoc()); Refresh(); }
        });

        Bind(wxEVT_CHAR_HOOK, [this, openParams](wxKeyEvent& e) {
            int k = e.GetKeyCode();
            if (k == WXK_LEFT)  cube->RotCtrSCUObj(1, -0.1);
            if (k == WXK_RIGHT) cube->RotCtrSCUObj(1,  0.1);
            if (k == WXK_UP)    cube->RotCtrSCUObj(0, -0.1);
            if (k == WXK_DOWN)  cube->RotCtrSCUObj(0,  0.1);
            if (k == WXK_F1)    { SetCameraMode(0); return; }
            if (k == WXK_F2)    { SetCameraMode(1); return; }
            if (k == WXK_F3)    { SetCameraMode(2); return; }
            if (k == WXK_F4)    { openParams(); return; }
            if (k == WXK_F5)    { if (docCoo->GetScalDoc() > 0) docCoo->Scale(2.0 / docCoo->GetScalDoc()); Refresh(); return; }
            Refresh();
        });
    }

    void BuildScene() {
        double s = 60.0;
        TVect *p0 = new TVect(-s,-s,-s), *p1 = new TVect(s,-s,-s), *p2 = new TVect(s,s,-s), *p3 = new TVect(-s,s,-s);
        TVect *p4 = new TVect(-s,-s, s), *p5 = new TVect(s,-s, s), *p6 = new TVect(s,s, s), *p7 = new TVect(-s,s, s);
        cube = new TPolyEdre();
        TPolyGon* f1 = new TPolyGon(RGB(220, 80, 80));  f1->AddPoint(p0, p1, p2, p3, NULL);
        TPolyGon* f2 = new TPolyGon(RGB(80, 180, 100)); f2->AddPoint(p4, p5, p6, p7, NULL);
        TPolyGon* f3 = new TPolyGon(RGB(80, 130, 220)); f3->AddPoint(p0, p1, p5, p4, NULL);
        TPolyGon* f4 = new TPolyGon(RGB(230, 190, 60)); f4->AddPoint(p2, p3, p7, p6, NULL);
        cube->AddFace(f1); cube->AddFace(f2); cube->AddFace(f3); cube->AddFace(f4);
        cube->MovObj(TVect(0.0, 0.0, 450.0));
        cube->CentreGrav();
        cube->RotCtrSCUObj(0, 0.45);
        cube->RotCtrSCUObj(1, 0.65);

        axeX = new TPolyLine(RGB(220, 40, 40), 2); axeX->AddPoint(new TVect(0,0,450), new TVect(120,0,450), NULL);
        axeY = new TPolyLine(RGB(40, 180, 40), 2); axeY->AddPoint(new TVect(0,0,450), new TVect(0,120,450), NULL);
        axeZ = new TPolyLine(RGB(40, 80, 220), 2); axeZ->AddPoint(new TVect(0,0,450), new TVect(0,0,570), NULL);
        repereCercle = new TCircle(new TVect(0, 0, 450), 95, 95, 0, RGB(150, 150, 150), RGB(120, 120, 140), 1);
    }

    void SetCameraMode(int mode) {
        camMode = mode;
        if (mode == 0) docCoo->CamDoc = camO;
        else if (mode == 1) { camP->focale = focale; docCoo->CamDoc = camP; }
        else { camF->Ray = fishRay; docCoo->CamDoc = camF; }
        Refresh();
    }

    void OnPaint(wxPaintEvent&) {
        printf("ONPAINT CALLED!\n"); fflush(stdout); wxPaintDC dc(this);
        wxSize sz = GetClientSize();
        dc.SetBrush(*wxWHITE_BRUSH);
        dc.DrawRectangle(sz);

        CDC hudDC(&dc);
        const char* names[] = {"Orthogonale (TCameraO)", "Perspective (TCameraP)", "Fisheye (TCamFish)"};
        CString hud;
        hud.Format("Camera: %s | Echelle: %.2f | Clic Droit (ou F1/F2/F3/F4): Cameras & Dialog | Clic Gauche: Rotation | Molette: Zoom", names[camMode], docCoo->GetScalDoc());
        hudDC.SetTextColor(RGB(20, 30, 50));
        hudDC.TextOut(15, 12, hud);

        dc.SetDeviceOrigin(sz.x / 2, sz.y / 2);
        CDC mfcDC(&dc);
        // repereCercle->Draw(&mfcDC, docCoo);
        axeX->Draw(&mfcDC, docCoo);
        axeY->Draw(&mfcDC, docCoo);
        axeZ->Draw(&mfcDC, docCoo);
        cube->Draw(&mfcDC, docCoo);
    }
};

class SourisGuiApp : public wxApp {
public:
    virtual bool OnInit() override {
        SourisFrame* frame = new SourisFrame();
        frame->Show(true);
        return true;
    }
};
wxIMPLEMENT_APP(SourisGuiApp);
