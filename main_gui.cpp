#include <wx/wx.h>
#include <wx/spinctrl.h>
#include <chrono>
#include <cmath>
#include <vector>
#include <cstdlib>
#include "stdafx.h"
#include "Classb.h"
#include "cmaths.h"
#include "igraph.h"
#include "GeoMath.h"
#include "SigNetworks.h"
#include "SigSurfaces.h"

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
    int sigMode = 0, pccSrcIdx = 1, pccDstIdx = 7;
    std::vector<TGeoSurface*> rootSurfaces;
    std::vector<TGeoSurface*> allSurfaces;
    TGeoSurface* hoveredSurface = nullptr;

    void ClearSurfaces() {
        for (auto* s : allSurfaces) delete s;
        allSurfaces.clear();
        rootSurfaces.clear();
        hoveredSurface = nullptr;
    }

    void BuildDemoSurfaces() {
        ClearSurfaces();
        auto makePoly = [&](TGeoSurface* s, std::initializer_list<std::pair<double,double>> pts) {
            for (const auto& p : pts) s->AddVertex(p.first, p.second);
            s->CloseAndComputeMetrics();
            allSurfaces.push_back(s);
            return s;
        };
        if (sigMode == 1) {
            auto* bRhone = makePoly(new TBassinVersant(100, "Bassin Rhone-Saone", 1700.0, false),
                {{72, 152}, {138, 162}, {198, 136}, {215, 78}, {194, 22}, {212, -38},
                 {188, -112}, {152, -182}, {82, -185}, {68, -115}, {84, -48}, {64, 18}, {86, 88}});
            auto* sbSaone = makePoly(new TBassinVersant(101, "Sous-Bassin Saone-Doubs", 480.0, false),
                {{92, 144}, {148, 148}, {196, 124}, {202, 74}, {168, 44}, {118, 38}, {88, 72}, {102, 112}});
            sbSaone->LinkToParent(bRhone, REL_HYDRO_DRAINAGE);
            auto* retVouglans = makePoly(new TBassinVersant(102, "Retenue Vouglans", 120.0, true),
                {{142, 118}, {182, 114}, {192, 86}, {176, 62}, {152, 68}, {164, 88}, {146, 102}});
            retVouglans->LinkToParent(sbSaone, REL_HYDRO_DRAINAGE);
            auto* isoJura = makePoly(new TIsohypse(103, "Isohypse +400m", 400.0),
                {{154, 112}, {178, 108}, {186, 88}, {174, 70}, {160, 74}, {168, 92}});
            isoJura->LinkToParent(retVouglans, REL_TOPO_ISOHYPSE);

            auto* bSeine = makePoly(new TBassinVersant(110, "Bassin Seine-Normandie", 560.0, false),
                {{-148, 178}, {-65, 192}, {18, 182}, {62, 146}, {88, 92}, {104, 24},
                 {58, 2}, {8, 16}, {-38, 62}, {-95, 98}, {-152, 128}});
            auto* sbYonne = makePoly(new TBassinVersant(111, "Sous-Bassin Yonne", 110.0, false),
                {{28, 82}, {74, 86}, {96, 48}, {82, 12}, {42, 14}, {22, 46}});
            sbYonne->LinkToParent(bSeine, REL_HYDRO_DRAINAGE);

            rootSurfaces.push_back(bRhone);
            rootSurfaces.push_back(bSeine);
        } else {
            auto* depRhone = makePoly(new TZoneAdmin(200, "Dept Rhone (69)", "69", ADMIN_DEPARTEMENT, 1880000),
                {{52, 8}, {112, 18}, {158, -12}, {164, -68}, {132, -108}, {72, -102}, {48, -54}, {64, -22}});
            auto* cantLyon = makePoly(new TZoneAdmin(201, "Canton Lyon-Centre", "6901", ADMIN_CANTON, 165000),
                {{72, -22}, {122, -18}, {142, -52}, {126, -88}, {82, -86}, {68, -56}});
            cantLyon->LinkToParent(depRhone, REL_ADMIN_INCLUSION);
            auto* comPartDieu = makePoly(new TZoneAdmin(202, "Commune Lyon-Part-Dieu", "69383", ADMIN_COMMUNE, 58000),
                {{86, -38}, {116, -36}, {124, -58}, {112, -74}, {88, -72}, {82, -54}});
            comPartDieu->LinkToParent(cantLyon, REL_ADMIN_INCLUSION);

            auto* depParis = makePoly(new TZoneAdmin(210, "Dept Paris-IDF (75)", "75", ADMIN_DEPARTEMENT, 2140000),
                {{-48, 148}, {12, 164}, {76, 148}, {84, 96}, {52, 54}, {-16, 52}, {-54, 88}, {-42, 118}});
            auto* cantNord = makePoly(new TZoneAdmin(211, "Canton Paris-Nord-Est", "7510", ADMIN_CANTON, 310000),
                {{-18, 144}, {34, 148}, {66, 126}, {58, 94}, {12, 92}, {-22, 112}});
            cantNord->LinkToParent(depParis, REL_ADMIN_INCLUSION);

            rootSurfaces.push_back(depRhone);
            rootSurfaces.push_back(depParis);
        }
    }
    wxPanel* canvas = nullptr;
    double pccTotalCost = 0.0;
    TList *pccArcs = nullptr;
    void RecomputePCC() {
        pccArcs = new TList();
        long n = geoNodes ? geoNodes->Cardinal() : 0;
        if (n < 2) return;
        pccTotalCost = geoGraph->ShortestPath((TGraphNode*)geoNodes->GotObj(pccSrcIdx % n), (TGraphNode*)geoNodes->GotObj(pccDstIdx % n), pccArcs);
    }

    double rfAx = -180.0, rfAy = -55.0, rfBx = 160.0, rfBy = 45.0, pkX = 20.0, pkY = 135.0;
    int rfOrientA = 1, rfOrientB = 0, activeHandle = 0;
    bool dragging=false,panning=false;
    wxPoint lastMouse,panOffset{0,0};

    SourisFrame() : wxFrame(nullptr, wxID_ANY, "Souris3DBMS - 3D, AVL & Graphes", wxDefaultPosition, wxSize(980, 680)) {
        docCoo = new TDocCoo(MM_TEXT); docCoo->Scale(1.6);
        camO = new TCameraO(3, 0.0); camP = new TCameraP(focale, 800.0, 600.0, 3); camF = new TCamFish(fishRay);
        docCoo->CamDoc = camO;
        BuildScene3D(); BuildSceneAVL(); BuildSceneGraph(); BuildSceneAB();
        wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
        wxPanel* bar = new wxPanel(this, wxID_ANY);
        bar->SetBackgroundColour(wxColour(238, 242, 248));
        wxBoxSizer* hs = new wxBoxSizer(wxHORIZONTAL);
        auto addB = [&](const char* lbl, auto fn) {
            wxButton* b = new wxButton(bar, wxID_ANY, lbl, wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT);
            b->Bind(wxEVT_BUTTON, [this, fn](wxCommandEvent&) { fn(); if (canvas) canvas->Refresh(); });
            hs->Add(b, 0, wxALL | wxALIGN_CENTER_VERTICAL, 3);
        };
        addB("1: 3D", [this]() { sceneMode = 0; });
        addB("2: AVL", [this]() { sceneMode = 1; SetCameraMode(0); });
        addB("3: Graphe", [this]() { sceneMode = 2; SetCameraMode(0); });
        addB("4: Arbre(2,4)", [this]() { sceneMode = 3; SetCameraMode(0); });
        addB("5: GeoMath", [this]() { sceneMode = 4; SetCameraMode(0); });
        addB("SIG [G]", [this]() { sceneMode = 2; sigMode = (sigMode + 1) % 3; BuildSceneGraph(); SetCameraMode(0); });
        addB("PCC [S]", [this]() { sceneMode = 2; long n = geoNodes->Cardinal(); pccSrcIdx = rand() % n; pccDstIdx = (pccSrcIdx + 1 + rand() % (n - 1)) % n; RecomputePCC(); });
        addB("+Cle AVL", [this]() { InsertRandomAVL(); });
        addB("Flip [W]", [this]() { sceneMode = 4; if (activeHandle == 2) rfOrientB = 1 - rfOrientB; else rfOrientA = 1 - rfOrientA; });
        addB("Reset", [this]() { if (docCoo->GetScalDoc() > 0) docCoo->Scale(1.6 / docCoo->GetScalDoc()); panOffset = wxPoint(0, 0); });
        bar->SetSizer(hs);
        canvas = new wxPanel(this, wxID_ANY);
        canvas->SetBackgroundStyle(wxBG_STYLE_PAINT);
        mainSizer->Add(bar, 0, wxEXPAND);
        mainSizer->Add(canvas, 1, wxEXPAND);
        SetSizer(mainSizer);

        canvas->Bind(wxEVT_PAINT, &SourisFrame::OnPaint, this);
        canvas->Bind(wxEVT_LEFT_DOWN, [this](wxMouseEvent& e) {
            canvas->SetFocus(); lastMouse = e.GetPosition();
            if (sceneMode == 4 && !e.ShiftDown()) {
                wxSize sz = canvas->GetClientSize();
                double mx = e.GetPosition().x - (sz.x / 2.0 + panOffset.x), my = e.GetPosition().y - (sz.y / 2.0 + panOffset.y);
                double cxA = rfAx + (rfOrientA == 1 ? -28.0 : 28.0), cyA = rfAy;
                double cxB = rfBx + (rfOrientB == 1 ? -28.0 : 28.0), cyB = rfBy;
                if (std::fabs(mx - cxA) <= 38.0 && std::fabs(my - cyA) <= 44.0) { activeHandle = 1; dragging = true; return; }
                if (std::fabs(mx - cxB) <= 38.0 && std::fabs(my - cyB) <= 44.0) { activeHandle = 2; dragging = true; return; }
                if (std::hypot(mx - pkX, my - pkY) <= 24.0) { activeHandle = 3; dragging = true; return; }
                activeHandle = 0;
            }
            if (e.ShiftDown() || sceneMode != 0) panning = true; else dragging = true;
        });
        canvas->Bind(wxEVT_LEFT_UP, [this](wxMouseEvent&) { dragging=false; panning=false; });
        canvas->Bind(wxEVT_MOTION, [this](wxMouseEvent& e) {
            if (sceneMode == 2 && !rootSurfaces.empty()) {
                wxSize sz = canvas->GetClientSize();
                double sc = docCoo->GetScalDoc();
                if (sc > 1e-6) {
                    double wx = (e.GetX() - (sz.x / 2.0 + panOffset.x)) / sc;
                    double wy = -(e.GetY() - (sz.y / 2.0 + panOffset.y)) / sc;
                    double edgeTol = 8.0 / sc;
                    for (auto* s : allSurfaces) { s->IsHovered = false; s->IsNearEdge = false; }
                    TGeoSurface* hit = nullptr;
                    for (auto* r : rootSurfaces) {
                        TGeoSurface* cand = r->FindDeepestAt(wx, wy, edgeTol);
                        if (cand && (!hit || cand->ZOrder >= hit->ZOrder)) hit = cand;
                    }
                    if (hit != hoveredSurface || hit != nullptr) {
                        hoveredSurface = hit;
                        canvas->Refresh(false);
                    }
                }
            }
            if(panning&&e.Dragging()){wxPoint c=e.GetPosition();panOffset.x+=c.x-lastMouse.x;panOffset.y+=c.y-lastMouse.y;lastMouse=c;if (canvas) canvas->Refresh(); else Refresh();}else if(dragging&&e.Dragging()&&sceneMode==4&&activeHandle>0){
                wxPoint c=e.GetPosition(); double dx=c.x-lastMouse.x, dy=c.y-lastMouse.y; lastMouse=c;
                if(activeHandle==1){rfAx+=dx;rfAy+=dy;}else if(activeHandle==2){rfBx+=dx;rfBy+=dy;}else{pkX+=dx;pkY+=dy;}
                if (canvas) canvas->Refresh();
            }else if(dragging&&e.Dragging()&&sceneMode==0){
                wxPoint cur = e.GetPosition();
                cube->RotCtrSCUObj(1, (cur.x - lastMouse.x) * 0.015);
                cube->RotCtrSCUObj(0, (cur.y - lastMouse.y) * 0.015);
                lastMouse = cur; if (canvas) canvas->Refresh(); else Refresh();
            }
        });
        canvas->Bind(wxEVT_MOUSEWHEEL, [this](wxMouseEvent& e) { docCoo->Scale(e.GetWheelRotation() > 0 ? 1.15 : 0.87); if (canvas) canvas->Refresh(); else Refresh(); });
        auto openParams = [this]() {
            CameraDialog dlg(this, focale, fishRay, docCoo->GetScalDoc());
            if (dlg.ShowModal() == wxID_OK) {
                focale = dlg.spFocale->GetValue(); fishRay = dlg.spRayon->GetValue();
                if (docCoo->GetScalDoc() > 0) docCoo->Scale(dlg.spScale->GetValue() / docCoo->GetScalDoc());
                SetCameraMode(camMode);
            }
        };

        canvas->Bind(wxEVT_RIGHT_DOWN, [this, openParams](wxMouseEvent&) {
            wxMenu menu;
            menu.AppendRadioItem(201, "Scene 1 : Cube 3D & Axes [F7]")->Check(sceneMode == 0);
            menu.AppendRadioItem(202, "Scene 2 : Arbre AVL (TGBTree::Draw) [F8]")->Check(sceneMode == 1);
            menu.AppendRadioItem(203, "Scene 3 : Graphe Geographique (TGraphe) [F9]")->Check(sceneMode == 2);
            menu.AppendRadioItem(205, "Scene 4 : Arbre (2,4) (TABTree::Draw)")->Check(sceneMode == 3);
            menu.AppendRadioItem(206, "Scene 5 : GeoMath (Routage RFCNX & PK) [5]")->Check(sceneMode == 4);
            menu.Append(204, "  -> Inserer cle aleatoire dans AVL [F10]");
                        menu.AppendSeparator();
            menu.AppendRadioItem(301, "SIG : Routier (non oriente) [G]")->Check(sceneMode==2 && sigMode==0);
            menu.AppendRadioItem(302, "SIG : Fluvial (oriente) [G]")->Check(sceneMode==2 && sigMode==1);
            menu.AppendRadioItem(303, "SIG : Ferroviaire (oriente) [G]")->Check(sceneMode==2 && sigMode==2);
            menu.Append(304, "  -> Nouveau trajet PCC aleatoire [S]");
            menu.Append(305, "  -> Lancer Bench PCC (10 000 Dijkstra) [K]");
            menu.AppendSeparator();
            menu.AppendRadioItem(101, "Camera Orthogonale (TCameraO) [F1]")->Check(camMode == 0);
            menu.AppendRadioItem(102, "Camera Perspective (TCameraP) [F2]")->Check(camMode == 1);
            menu.AppendRadioItem(103, "Camera Fisheye (TCamFish) [F3]")->Check(camMode == 2);
            menu.AppendSeparator();
            menu.Append(104, "Parametres Camera & Echelle... [F4]");
            menu.Append(105, "Reinitialiser la vue [F5]");
            menu.Append(106, "Lancer Bench 3D (1000 frames) [F6]");
            int sel = GetPopupMenuSelectionFromUser(menu);
            if (sel == 201) { sceneMode = 0; if (canvas) canvas->Refresh(); else Refresh(); }
            else if (sel == 202) { sceneMode = 1; SetCameraMode(0); }
            else if (sel == 203) { sceneMode = 2; SetCameraMode(0); }
            else if (sel == 205) { sceneMode = 3; SetCameraMode(0); }
            else if (sel == 206) { sceneMode = 4; SetCameraMode(0); }
            else if (sel == 204) InsertRandomAVL();
            else if (sel == 301) { sceneMode=2; sigMode=0; BuildSceneGraph(); SetCameraMode(0); }
            else if (sel == 302) { sceneMode=2; sigMode=1; BuildSceneGraph(); SetCameraMode(0); }
            else if (sel == 303) { sceneMode=2; sigMode=2; BuildSceneGraph(); SetCameraMode(0); }
            else if (sel == 304) { sceneMode=2; long n=geoNodes->Cardinal(); pccSrcIdx=rand()%n; pccDstIdx=(pccSrcIdx+1+rand()%(n-1))%n; RecomputePCC(); if (canvas) canvas->Refresh(); else Refresh(); }
            else if (sel == 305) { using C=std::chrono::high_resolution_clock; auto t0=C::now(); long n=geoNodes->Cardinal(); for(int i=0;i<10000;++i) geoGraph->ShortestPath((TGraphNode*)geoNodes->GotObj(i%n),(TGraphNode*)geoNodes->GotObj((i*7+3)%n),nullptr); double ms=std::chrono::duration<double,std::milli>(C::now()-t0).count(); CString msg; msg.Format("Bench PCC (%s): 10000 req en %.2f ms (%.2f us/req)",(const char*)geoGraph->Nom,ms,ms*0.1); wxMessageBox((const char*)msg,"Bench PCC",wxOK|wxICON_INFORMATION,this); }

            else if (sel == 101) SetCameraMode(0);
            else if (sel == 102) SetCameraMode(1);
            else if (sel == 103) SetCameraMode(2);
            else if (sel == 104) openParams();
            else if (sel == 105) { if (docCoo->GetScalDoc() > 0) docCoo->Scale(1.6/docCoo->GetScalDoc()); panOffset=wxPoint(0,0); if (canvas) canvas->Refresh(); else Refresh(); }
            else if (sel == 106) RunBench3D();
        });

        Bind(wxEVT_CHAR_HOOK, [this, openParams](wxKeyEvent& e) {
            int k = e.GetKeyCode();
            if(e.ShiftDown()||sceneMode!=0){if(k==WXK_LEFT)panOffset.x-=25;if(k==WXK_RIGHT)panOffset.x+=25;if(k==WXK_UP)panOffset.y-=25;if(k==WXK_DOWN)panOffset.y+=25;}else if(k==WXK_LEFT)cube->RotCtrSCUObj(1,-0.1);
            if (k == WXK_RIGHT && sceneMode == 0) cube->RotCtrSCUObj(1,  0.1);
            if (k == WXK_UP && sceneMode == 0)    cube->RotCtrSCUObj(0, -0.1);
            if (k == WXK_DOWN && sceneMode == 0)  cube->RotCtrSCUObj(0,  0.1);
            if (k == '1') { sceneMode = 0; if (canvas) canvas->Refresh(); else Refresh(); return; }
            if (k == '2') { sceneMode = 1; SetCameraMode(0); return; }
            if (k == '3') { sceneMode = 2; SetCameraMode(0); return; }
            if (k == '4') { sceneMode = 3; SetCameraMode(0); return; }
            if (k == '+' || k == '=' || k == WXK_SPACE) { InsertRandomAVL(); return; }
            if (k == 'O' || k == 'o') { SetCameraMode(0); return; }
            if (k == 'P' || k == 'p') { SetCameraMode(1); return; }
            if (k == 'F' || k == 'f') { SetCameraMode(2); return; }
            if (k == 'C' || k == 'c') { openParams(); return; }
            if (k == 'R' || k == 'r') { if (docCoo->GetScalDoc() > 0) docCoo->Scale(1.6/docCoo->GetScalDoc()); panOffset=wxPoint(0,0); if (canvas) canvas->Refresh(); else Refresh(); return; }
                        if(k=='G'||k=='g'){sceneMode=2;sigMode=(sigMode+1)%3;BuildSceneGraph();SetCameraMode(0);return;}
            if(k=='S'||k=='s'){sceneMode=2;long n=geoNodes->Cardinal();pccSrcIdx=rand()%n;pccDstIdx=(pccSrcIdx+1+rand()%(n-1))%n;RecomputePCC();if (canvas) canvas->Refresh(); else Refresh();return;}
            if(k=='K'||k=='k'){using C=std::chrono::high_resolution_clock;auto t0=C::now();double acc=0;long n=geoNodes->Cardinal();for(int i=0;i<10000;++i)acc+=geoGraph->ShortestPath((TGraphNode*)geoNodes->GotObj(i%n),(TGraphNode*)geoNodes->GotObj((i*7+3)%n),nullptr);double ms=std::chrono::duration<double,std::milli>(C::now()-t0).count();CString m;m.Format("Bench PCC (%s): 10000 req en %.2f ms (%.2f us/req)",(const char*)geoGraph->Nom,ms,ms*0.1);wxMessageBox((const char*)m,"Bench PCC",wxOK|wxICON_INFORMATION,this);return;}
            if (k == 'B' || k == 'b') { RunBench3D(); return; }
            if (k == WXK_F1)  { SetCameraMode(0); return; }
            if (k == WXK_F2)  { SetCameraMode(1); return; }
            if (k == WXK_F3)  { SetCameraMode(2); return; }
            if (k == WXK_F4)  { openParams(); return; }
            if (k == WXK_F5)  { if (docCoo->GetScalDoc() > 0) docCoo->Scale(1.6/docCoo->GetScalDoc()); panOffset=wxPoint(0,0); if (canvas) canvas->Refresh(); else Refresh(); return; }
            if (k == WXK_F6)  { RunBench3D(); return; }
            if (k == WXK_F7)  { sceneMode = 0; if (canvas) canvas->Refresh(); else Refresh(); return; }
            if (k == WXK_F8)  { sceneMode = 1; SetCameraMode(0); return; }
            if (k == WXK_F9)  { sceneMode = 2; SetCameraMode(0); return; }
            if (k == WXK_F10) { InsertRandomAVL(); return; }
            if (canvas) canvas->Refresh(); else Refresh();
        });
    }
        TPolyEdre* BuildDod(double sc){
        double ph=(1.0+sqrt(5.0))/2.0, ip=1.0/ph;
        double r[20][3]={{1,1,1},{1,1,-1},{1,-1,1},{1,-1,-1},{-1,1,1},{-1,1,-1},{-1,-1,1},{-1,-1,-1},{0,ip,ph},{0,ip,-ph},{0,-ip,ph},{0,-ip,-ph},{ip,ph,0},{ip,-ph,0},{-ip,ph,0},{-ip,-ph,0},{ph,0,ip},{ph,0,-ip},{-ph,0,ip},{-ph,0,-ip}};
        std::vector<TVect*> v(20); for(int i=0;i<20;i++) v[i]=new TVect(r[i][0]*sc, r[i][1]*sc, r[i][2]*sc);
        int f[12][5]={{0,8,10,2,16},{0,16,17,1,12},{0,12,14,4,8},{1,17,3,11,9},{1,9,5,14,12},{2,10,6,15,13},{2,13,3,17,16},{3,13,15,7,11},{4,14,5,19,18},{4,18,6,10,8},{5,9,11,7,19},{6,18,19,7,15}};
        COLORREF c[12]={RGB(220,75,75),RGB(75,180,105),RGB(75,130,220),RGB(230,185,55),RGB(170,90,210),RGB(60,190,195),RGB(235,125,55),RGB(120,195,70),RGB(215,85,155),RGB(95,150,230),RGB(200,160,80),RGB(110,110,215)};
        TPolyEdre* d=new TPolyEdre();
        for(int i=0;i<12;i++){ TPolyGon* g=new TPolyGon(c[i]); g->AddPoint(v[f[i][0]],v[f[i][1]],v[f[i][2]],v[f[i][3]],v[f[i][4]],NULL); d->AddFace(g); }
        return d;
    }
    void BuildScene3D() {
        double s = 60.0;
        TVect *p0 = new TVect(-s, -s, -s), *p1 = new TVect(s, -s, -s), *p2 = new TVect(s, s, -s), *p3 = new TVect(-s, s, -s);
        TVect *p4 = new TVect(-s, -s, s), *p5 = new TVect(s, -s, s), *p6 = new TVect(s, s, s), *p7 = new TVect(-s, s, s);
        cube = new TPolyEdre();
        TPolyGon* f1 = new TPolyGon(RGB(220, 80, 80));  f1->AddPoint(p0, p1, p2, p3, NULL);
        TPolyGon* f2 = new TPolyGon(RGB(80, 180, 100)); f2->AddPoint(p4, p5, p6, p7, NULL);
        TPolyGon* f3 = new TPolyGon(RGB(80, 130, 220)); f3->AddPoint(p0, p1, p5, p4, NULL);
        TPolyGon* f4 = new TPolyGon(RGB(230, 190, 60)); f4->AddPoint(p2, p3, p7, p6, NULL);
        cube->AddFace(f1); cube->AddFace(f2); cube->AddFace(f3); cube->AddFace(f4);
        cube->MovObj(TVect(0.0, 0.0, 0.0)); cube->CentreGrav();
        cube=BuildDod(55.0); cube->MovObj(TVect(0.0, 0.0, 0.0)); cube->CentreGrav(); cube->RotCtrSCUObj(0,0.45); cube->RotCtrSCUObj(1,0.65);
        axeX = new TPolyLine(RGB(220, 40, 40), 2); axeX->AddPoint(new TVect(0.0, 0.0, 0.0), new TVect(120.0, 0.0, 0.0), NULL);
        axeY = new TPolyLine(RGB(40, 180, 40), 2); axeY->AddPoint(new TVect(0.0, 0.0, 0.0), new TVect(0.0, 120.0, 0.0), NULL);
        axeZ = new TPolyLine(RGB(40, 80, 220), 2); axeZ->AddPoint(new TVect(0.0, 0.0, 0.0), new TVect(0.0, 0.0, 120.0), NULL);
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

    void InsertRandomAVL() { int v = 1 + rand() % 99; if (sceneMode == 3) { abTree->InsKey(new TKeyObj(new TLong((long)v), NULL)); } else { sceneMode = 1; avlTree->InsKey(new TReel((double)v), NULL); } if (canvas) canvas->Refresh(); else Refresh(); }
    void BuildSceneGraph() {
        geoGraph = new TGraphe(sigMode==0?"SIG Routier":(sigMode==1?"SIG Fluvial":"SIG Ferroviaire"), sigMode!=0);
        geoNodes = geoGraph->Nodes; geoArcs = geoGraph->Arcs;
        auto mkN=[&](const char* nm,double x,double y,int sz,COLORREF c){TVect pt(x,y);auto* n=new TGraphGraphicNode(nm,pt,sz,sz/2,c);geoNodes->Append(n,NULL);};
        auto mkA=[&](int i,int j,double w,int ep,COLORREF c){auto* u=(TGraphGraphicNode*)geoNodes->GotObj(i);auto* v=(TGraphGraphicNode*)geoNodes->GotObj(j);TList* pts=new TList();pts->Append(new TVect(*(u->position)),NULL);pts->Append(new TVect(*(v->position)),NULL);auto* ar=new TGraphGraphicArc(pts,ep,c);ar->FromNode=u;ar->ToNode=v;ar->cost=w;ar->longueur=w;geoArcs->Append(ar,NULL);};
        if(sigMode==0){
            const char* nm[]={"PARIS","LILLE","ROUEN","RENNES","NANTES","BORDEAUX","TOULOUSE","MARSEILLE","LYON","DIJON","STRASBOURG","CLERMONT"};
            double xy[][2]={{0,90},{25,180},{-75,130},{-165,75},{-150,15},{-110,-105},{-30,-155},{115,-150},{95,-35},{90,45},{195,110},{15,-45}};
            for(int i=0;i<12;i++) mkN(nm[i],xy[i][0],xy[i][1],i==0?32:24,i==0?RGB(220,50,50):RGB(50,130,210));
            int e[][3]={{0,1,220},{0,2,135},{2,3,250},{3,4,110},{0,4,380},{4,5,330},{0,5,580},{5,6,245},{6,7,405},{8,7,315},{0,8,465},{0,9,310},{9,8,195},{9,10,330},{0,10,490},{0,11,420},{11,8,165},{11,6,370}};
            for(auto& x:e) mkA(x[0],x[1],x[2],3,RGB(70,130,210)); pccSrcIdx=1; pccDstIdx=7;
        } else if(sigMode==1){
            struct FN { const char* nm; double x, y; HydroNodeType tp; };
            FN nodes[] = {
                {"SRC SEINE", 85, 65, HYDRO_SOURCE}, {"YONNE", 55, 20, HYDRO_SOURCE},
                {"MONTEREAU", 35, 60, HYDRO_CONFLUENT}, {"MARNE", 40, 125, HYDRO_SOURCE},
                {"CONFL. CHARENTON", 5, 95, HYDRO_CONFLUENT}, {"OISE", -25, 165, HYDRO_SOURCE},
                {"CONFL. ANDRESY", -35, 115, HYDRO_CONFLUENT}, {"ECL. ROUEN", -75, 130, HYDRO_ECLUSE},
                {"ESTUAIRE HAVRE", -125, 145, HYDRO_EMBOUCHURE}, {"SRC SAONE", 130, 125, HYDRO_SOURCE},
                {"DOUBS", 175, 85, HYDRO_SOURCE}, {"CONFL. VERDUN", 115, 65, HYDRO_CONFLUENT},
                {"HAUT RHONE", 185, -5, HYDRO_SOURCE}, {"CONFL. LYON", 100, -30, HYDRO_CONFLUENT},
                {"ISERE", 165, -65, HYDRO_SOURCE}, {"CONFL. VALENCE", 102, -75, HYDRO_CONFLUENT},
                {"DELTA CAMARGUE", 112, -165, HYDRO_EMBOUCHURE}
            };
            for (const auto& nd : nodes) { TVect pt(nd.x, nd.y); geoNodes->Append(new TFluvialNode(nd.nm, pt, nd.tp), NULL); }
            int e[][3] = {
                {0,2,85},{1,2,70},{2,4,65},{3,4,90},{4,6,55},{5,6,80},{6,7,75},{7,8,85},
                {9,11,95},{10,11,85},{11,13,120},{12,13,130},{13,15,95},{14,15,80},{15,16,140},
                {2,11,180}
            };
            for (auto& x : e) {
                auto* u = (TGraphGraphicNode*)geoNodes->GotObj(x[0]);
                auto* v = (TGraphGraphicNode*)geoNodes->GotObj(x[1]);
                TList* pts = new TList(); pts->Append(new TVect(*(u->position)), NULL); pts->Append(new TVect(*(v->position)), NULL);
                auto* ar = new TFluvialArc(pts, 1, x[2], true);
                ar->FromNode = u; ar->ToNode = v; ar->cost = x[2]; ar->longueur = x[2];
                geoArcs->Append(ar, NULL);
            }
            ComputeHydroHierarchy(geoGraph);
            pccSrcIdx = 0; pccDstIdx = 16;
            BuildDemoSurfaces();
        } else {
            struct RN { const char* nm; double x, y; FerroNodeType tp; };
            RN nodes[] = {
                {"GARE NORD", 0, 115, FERRO_GARE}, {"BIF. BOBIGNY", 45, 130, FERRO_BIFURCATION},
                {"GARE LILLE", 25, 185, FERRO_GARE}, {"GARE STRASBOURG", 185, 115, FERRO_GARE},
                {"GARE LYON", 15, 80, FERRO_GARE}, {"BIF. CREUSOT", 80, -5, FERRO_BIFURCATION},
                {"PART-DIEU", 100, -55, FERRO_GARE}, {"GARE MARSEILLE", 115, -155, FERRO_GARE},
                {"BIF. COURTALAIN", -65, 55, FERRO_BIFURCATION}, {"GARE BORDEAUX", -145, -45, FERRO_GARE},
                {"HALTE DIJON", 95, 45, FERRO_HALTE}
            };
            for (const auto& nd : nodes) { TVect pt(nd.x, nd.y); geoNodes->Append(new TFerroNode(nd.nm, pt, nd.tp), NULL); }
            struct RE { int u, v; double w; FerroTrackType tt; };
            RE e[] = {
                {0,1,25,VOIE_LGV},{1,2,180,VOIE_LGV},{1,3,310,VOIE_LGV},{0,4,15,DOUBLE_VOIE},
                {4,5,240,VOIE_LGV},{5,6,95,VOIE_LGV},{6,7,260,VOIE_LGV},{4,8,140,VOIE_LGV},
                {8,9,320,VOIE_LGV},{4,10,280,DOUBLE_VOIE},{10,6,190,DOUBLE_VOIE},{8,6,410,VOIE_UNIQUE}
            };
            for (const auto& x : e) {
                auto* u = (TGraphGraphicNode*)geoNodes->GotObj(x.u);
                auto* v = (TGraphGraphicNode*)geoNodes->GotObj(x.v);
                TList* pts = new TList(); pts->Append(new TVect(*(u->position)), NULL); pts->Append(new TVect(*(v->position)), NULL);
                auto* ar = new TFerroArc(pts, x.tt, true);
                ar->FromNode = u; ar->ToNode = v; ar->cost = x.w; ar->longueur = x.w;
                geoArcs->Append(ar, NULL);
            }
            pccSrcIdx = 2; pccDstIdx = 7;
            BuildDemoSurfaces();
        }
        RecomputePCC();
    }
    void SetCameraMode(int mode) {
        camMode = mode;
        if (mode == 0) docCoo->CamDoc = camO;
        else if (mode == 1) { camP->focale = focale; camP->Orig->data[0][2] = 450.0; docCoo->CamDoc = camP; }
        else { camF->Ray=fishRay; camF->Orig->data[0][2]=310.0; docCoo->CamDoc=camF; }
        if (canvas) canvas->Refresh(); else Refresh();
    }

    void RunBench3D() {
        using Clk = std::chrono::high_resolution_clock;
        wxClientDC dc(this); wxSize sz = canvas->GetClientSize();
        auto t0 = Clk::now();
        for (int i = 0; i < 1000; ++i) {
            cube->RotCtrSCUObj(1, 0.02); cube->RotCtrSCUObj(0, 0.013);
            dc.SetDeviceOrigin(0, 0); dc.SetBrush(*wxWHITE_BRUSH); dc.DrawRectangle(sz);
            dc.SetDeviceOrigin(sz.x/2+panOffset.x,sz.y/2+panOffset.y); CDC mfcDC(&dc);
            axeX->Draw(&mfcDC, docCoo); axeY->Draw(&mfcDC, docCoo); axeZ->Draw(&mfcDC, docCoo); cube->Draw(&mfcDC, docCoo);
        }
        double ms = std::chrono::duration<double, std::milli>(Clk::now() - t0).count();
        CString msg; msg.Format("1000 frames en %.2f ms (%.1f FPS)", ms, 1000000.0 / ms);
        wxMessageBox((const char*)msg, "Bench 3D", wxOK | wxICON_INFORMATION, this); if (canvas) canvas->Refresh(); else Refresh();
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
            const char* sc[] = {"1: Cube 3D", "2: Arbre AVL (TGBTree)", "3: Graphe Geo (TGraphe)", "4: Arbre (2,4) (TABTree)", "5: GeoMath (RFCNX & PK)"};
            CString hud; hud.Format("Souris3DBMS - Scene %s | Portage Linux wxWidgets", sc[sceneMode]);
            hudDC.SetTextColor(RGB(20, 30, 50)); if(sceneMode==2&&geoNodes&&geoNodes->Cardinal()>1){long n=geoNodes->Cardinal();CString p2;p2.Format("%s (%s) | PCC: %s -> %s | Cout: %.0f | Clic Droit = Menu SIG/Bench",(const char*)geoGraph->Nom,geoGraph->Oriented?"Oriente":"Non oriente",(const char*)((TGraphNode*)geoNodes->GotObj(pccSrcIdx%n))->NmNode,(const char*)((TGraphNode*)geoNodes->GotObj(pccDstIdx%n))->NmNode,pccTotalCost);if (hoveredSurface) {
                CString hInfo;
                hInfo.Format("  ||  Survol: %s (Aire=%.0f%s)",
                    (const char*)hoveredSurface->BuildHierarchyBreadcrumb(),
                    hoveredSurface->Area,
                    hoveredSurface->IsNearEdge ? " | PROCHE CONTOUR" : "");
                p2 += hInfo;
            }
            hudDC.TextOut(15, 64, p2);}
        hudDC.TextOut(15, 44, hud);
            dc.SetDeviceOrigin(490, 340);
            CDC mfcDC(&dc);
            if (sceneMode == 0) { axeX->Draw(&mfcDC, docCoo); axeY->Draw(&mfcDC, docCoo); axeZ->Draw(&mfcDC, docCoo); cube->Draw(&mfcDC, docCoo); }
            else if (sceneMode == 1) avlTree->Draw(&mfcDC, docCoo);
            else if (sceneMode == 2) {
                for (long i = 0; i < geoArcs->Cardinal(); ++i) { auto* ar=(TGraphGraphicArc*)&((*geoArcs)[i]); ar->Draw(&mfcDC,docCoo); if(geoGraph->Oriented&&ar->FromNode&&ar->ToNode){ CPoint a=docCoo->ToPoint(*((TGraphGeoNode*)ar->FromNode)->position),b=docCoo->ToPoint(*((TGraphGeoNode*)ar->ToNode)->position); double ang=atan2(b.y-a.y,b.x-a.x); CPoint mid((a.x+b.x)/2,(a.y+b.y)/2); dc.SetPen(wxPen(wxColour(40,40,40),2)); dc.DrawLine(mid.x,mid.y,mid.x-(int)(10*cos(ang-0.45)),mid.y-(int)(10*sin(ang-0.45))); dc.DrawLine(mid.x,mid.y,mid.x-(int)(10*cos(ang+0.45)),mid.y-(int)(10*sin(ang+0.45))); } } if(pccArcs) for(long i=0;i<pccArcs->Cardinal();++i){ auto* ar=(TGraphGraphicArc*)&((*pccArcs)[i]); COLORREF oc=ar->ArcColor; int oe=ar->Epaisseur; ar->ArcColor=RGB(255,180,0); ar->Epaisseur=8; ar->Draw(&mfcDC,docCoo); ar->ArcColor=oc; ar->Epaisseur=oe; }
                for (long i = 0; i < geoNodes->Cardinal(); ++i) ((TGraphGraphicNode*)&((*geoNodes)[i]))->Draw(&mfcDC, docCoo);
            } else abTree->Draw(&mfcDC, docCoo);
            dc.SelectObject(wxNullBitmap);
            bmp.SaveFile(files[m], wxBITMAP_TYPE_PNG);
        }
    }

    void OnPaint(wxPaintEvent&) {
        wxPaintDC dc(canvas); wxSize sz = canvas->GetClientSize();
        dc.SetBrush(*wxWHITE_BRUSH); dc.DrawRectangle(sz);
        CDC hudDC(&dc);
        const char* sc[] = {"1: Cube 3D", "2: Arbre AVL (TGBTree)", "3: Graphe Geo (TGraphe)", "4: Arbre (2,4) (TABTree)", "5: GeoMath (RFCNX & PK)"};
        CString hud; hud.Format("Scene: %s | Zoom: %.2f | Clic Droit ou [1]=3D [2]=AVL [3]=Graphe [4]=Arbre(a,b) [5]=GeoMath [Espace/+]=+Cle [O/P/F]=Cam [C]=Params [R]=Reset [B]=Bench", sc[sceneMode], docCoo->GetScalDoc());
        hudDC.SetTextColor(RGB(20, 30, 50)); if(sceneMode==2&&geoNodes&&geoNodes->Cardinal()>1){long n=geoNodes->Cardinal();CString p2;p2.Format("%s (%s) | PCC: %s -> %s | Cout: %.0f | Clic Droit = Menu SIG/Bench",(const char*)geoGraph->Nom,geoGraph->Oriented?"Oriente":"Non oriente",(const char*)((TGraphNode*)geoNodes->GotObj(pccSrcIdx%n))->NmNode,(const char*)((TGraphNode*)geoNodes->GotObj(pccDstIdx%n))->NmNode,pccTotalCost);if (hoveredSurface) {
                CString hInfo;
                hInfo.Format("  ||  Survol: %s (Aire=%.0f%s)",
                    (const char*)hoveredSurface->BuildHierarchyBreadcrumb(),
                    hoveredSurface->Area,
                    hoveredSurface->IsNearEdge ? " | PROCHE CONTOUR" : "");
                p2 += hInfo;
            }
            hudDC.TextOut(15, 64, p2);}
        hudDC.TextOut(15, 44, hud);
        dc.SetDeviceOrigin(sz.x/2+panOffset.x,sz.y/2+panOffset.y); CDC mfcDC(&dc);
        if (sceneMode == 0) { axeX->Draw(&mfcDC, docCoo); axeY->Draw(&mfcDC, docCoo); axeZ->Draw(&mfcDC, docCoo); cube->Draw(&mfcDC, docCoo); }
        else if (sceneMode == 1) avlTree->Draw(&mfcDC, docCoo);
        else if (sceneMode == 3) abTree->Draw(&mfcDC, docCoo);
        else if (sceneMode == 4) {
            auto toPt = [](const TVect& v) -> wxPoint {
                double x = const_cast<TVect&>(v)[0], y = const_cast<TVect&>(v)[1];
                return wxPoint((int)x, (int)y);
            };
            double lead = 36.0, clr = 52.0;
            double dA = (rfOrientA == 0) ? -1.0 : 1.0, dB = (rfOrientB == 0) ? -1.0 : 1.0;
            double x1 = rfAx, y1 = rfAy, x2 = x1 + dA * lead, x6 = rfBx, y6 = rfBy, x5 = x6 + dB * lead;
            bool ca = (rfOrientA == 0) ? (x5 > x2) : (x5 < x2), cb = (rfOrientB == 0) ? (x2 > x5) : (x2 < x5);
            std::vector<wxPoint> wpts{{(int)x1, (int)y1}, {(int)x2, (int)y1}};
            if (!ca && !cb) {
                double mx = 0.5 * (x2 + x5);
                wpts.push_back({(int)mx, (int)y1}); wpts.push_back({(int)mx, (int)y6});
            } else if (ca != cb) {
                double xg = (dA > 0 || dB > 0) ? std::max(x2, x5) : std::min(x2, x5);
                wpts.push_back({(int)xg, (int)y1}); wpts.push_back({(int)xg, (int)y6});
            } else {
                double yr = std::min(y1, y6) - clr;
                wpts.push_back({(int)x2, (int)yr}); wpts.push_back({(int)x5, (int)yr});
            }
            wpts.push_back({(int)x5, (int)y6}); wpts.push_back({(int)x6, (int)y6});
            int bxA = (rfOrientA == 1) ? (int)rfAx - 56 : (int)rfAx, bxB = (rfOrientB == 1) ? (int)rfBx - 56 : (int)rfBx;
            dc.SetBrush(wxBrush(wxColour(230, 238, 252)));
            dc.SetPen(wxPen(activeHandle==1 ? wxColour(235,150,10) : wxColour(45,90,160), activeHandle==1 ? 3 : 2));
            dc.DrawRectangle(bxA, (int)rfAy - 36, 56, 72);
            dc.SetPen(wxPen(activeHandle==2 ? wxColour(235,150,10) : wxColour(45,90,160), activeHandle==2 ? 3 : 2));
            dc.DrawRectangle(bxB, (int)rfBy - 36, 56, 72);
            dc.DrawText("CMP_A", bxA + 6, (int)rfAy - 28); dc.DrawText("CMP_B", bxB + 6, (int)rfBy - 28);
            dc.SetBrush(*wxBLACK_BRUSH); dc.DrawCircle((int)rfAx, (int)rfAy, 4); dc.DrawCircle((int)rfBx, (int)rfBy, 4);
            
            if (wpts.size() >= 2) { dc.SetPen(wxPen(wxColour(220, 40, 40), 4)); dc.DrawLines((int)wpts.size(), wpts.data()); }

            auto drawSegLbl = [&](wxPoint a, wxPoint b, const wxString& txt, wxColour fg) {
                double dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx, dy);
                if (len < 28.0) return;
                double ang = -std::atan2(dy, dx) * 180.0 / M_PI;
                if (ang > 90.0) ang -= 180.0; else if (ang < -90.0) ang += 180.0;
                double rad = -ang * M_PI / 180.0, nx = -dy / len, ny = dx / len;
                wxSize ts = dc.GetTextExtent(txt);
                double mx = 0.5 * (a.x + b.x) + nx * 13.0, my = 0.5 * (a.y + b.y) + ny * 13.0;
                int tx = (int)std::lround(mx - (ts.x * 0.5 * std::cos(rad) - ts.y * 0.5 * std::sin(rad)));
                int ty = (int)std::lround(my - (ts.x * 0.5 * std::sin(rad) + ts.y * 0.5 * std::cos(rad)));
                dc.SetTextForeground(fg); dc.DrawRotatedText(txt, tx, ty, ang);
            };
            std::vector<wxPoint> trk{{-280, 155}, {-90, 110}, {85, 175}, {280, 125}};
            dc.SetPen(wxPen(wxColour(20, 130, 200), 3)); dc.DrawLines((int)trk.size(), trk.data());
            double pkCur = 100.0;
            for (size_t i = 0; i + 1 < trk.size(); ++i) {
                double segL = std::hypot(trk[i+1].x - trk[i].x, trk[i+1].y - trk[i].y);
                drawSegLbl(trk[i], trk[i+1], wxString::Format("T%zu: %.0fm [PK %.0f]", i + 1, segL, pkCur), wxColour(15, 85, 145));
                pkCur += segL;
            }
            double bestD = 1e18, bestPK = 100.0, bestLat = 0.0, accL = 100.0; wxPoint pp = trk[0];
            for (size_t i = 0; i + 1 < trk.size(); ++i) {
                double ax = trk[i].x, ay = trk[i].y, bx = trk[i+1].x, by = trk[i+1].y, dx = bx - ax, dy = by - ay, L = std::hypot(dx, dy);
                double t = (L > 1e-6) ? std::max(0.0, std::min(1.0, ((pkX - ax)*dx + (pkY - ay)*dy) / (L*L))) : 0.0;
                double qx = ax + t * dx, qy = ay + t * dy, d = std::hypot(pkX - qx, pkY - qy);
                if (d < bestD) { bestD = d; bestPK = accL + t * L; bestLat = (L > 1e-6) ? ((pkX - ax)*(-dy) + (pkY - ay)*dx) / L : 0.0; pp = wxPoint((int)std::lround(qx), (int)std::lround(qy)); }
                accL += L;
            }
            dc.SetPen(wxPen(wxColour(220, 40, 40), 1, wxPENSTYLE_SHORT_DASH)); dc.DrawLine((int)pkX, (int)pkY, pp.x, pp.y);
            dc.SetBrush(wxBrush(wxColour(30, 160, 90))); dc.SetPen(wxPen(activeHandle==3 ? wxColour(235,150,10) : *wxBLACK, 2));
            dc.DrawCircle((int)pkX, (int)pkY, 7);
            dc.SetBrush(*wxRED_BRUSH); dc.DrawCircle(pp.x, pp.y, 5);
            int nSeg = wpts.size() >= 2 ? (int)wpts.size() - 1 : 0;
            dc.DrawText(wxString::Format("RFCNX: %d segments (ca=%d cb=%d S=%.0f) | PK=%.1fm (deport=%.1fm)",
                nSeg, ca, cb, ((ca?1:0)+(cb?1:0))*clr, bestPK, bestLat), -310, 205);
        } else {
            for (auto* surf : allSurfaces) {
                if (surf && surf != hoveredSurface) surf->Draw(&mfcDC, docCoo);
            }
            if (hoveredSurface) hoveredSurface->Draw(&mfcDC, docCoo);
            for (long i = 0; i < geoArcs->Cardinal(); ++i) ((TGraphGraphicArc*)&((*geoArcs)[i]))->Draw(&mfcDC, docCoo);
            long n = geoNodes ? geoNodes->Cardinal() : 0;
            if (pccArcs && pccArcs->Cardinal() > 0 && n > 1) {
                std::vector<TVect> ch;
                TGraphNode* cur = (TGraphNode*)geoNodes->GotObj(pccSrcIdx % n);
                auto* gp0 = ((TGraphGeoNode*)cur)->position;
                if (gp0) ch.emplace_back((*gp0)[0], (*gp0)[1]);
                std::vector<bool> u(pccArcs->Cardinal(), false);
                for (long st = 0; st < pccArcs->Cardinal(); ++st)
                    for (long i = 0; i < pccArcs->Cardinal(); ++i) {
                        if (u[i]) continue;
                        auto* ar = (TGraphGeoArc*)pccArcs->GotObj(i);
                        TGraphNode* nx = (ar->FromNode == cur) ? ar->ToNode : ((!geoGraph->Oriented && ar->ToNode == cur) ? ar->FromNode : nullptr);
                        if (nx && ((TGraphGeoNode*)nx)->position && ((TGraphGeoNode*)nx)->position->data) {
                            u[i] = true; cur = nx;
                            auto* gpn = ((TGraphGeoNode*)cur)->position;
                            ch.emplace_back((*gpn)[0], (*gpn)[1]);
                            break;
                        }
                    }
                if (ch.size() >= 2) {
                    std::vector<wxPoint> sp;
                    for (const auto& v : ch) {
                        double sc = docCoo->GetScalDoc();
                        sp.emplace_back((int)std::lround((double)const_cast<TVect&>(v)[0] * sc), (int)std::lround(-(double)const_cast<TVect&>(v)[1] * sc));
                    }
                    double d = 7.0;
                    std::vector<wxPoint> bev;
                    auto segN = [&](size_t k) -> std::pair<double,double> {
                        double dx = sp[k+1].x - sp[k].x, dy = sp[k+1].y - sp[k].y, l = std::hypot(dx, dy);
                        return (l < 1e-6) ? std::make_pair(0.0,0.0) : std::make_pair(-dy/l, dx/l);
                    };
                    auto n0 = segN(0);
                    bev.emplace_back((int)std::lround(sp[0].x + n0.first * d), (int)std::lround(sp[0].y + n0.second * d));
                    for (size_t k = 1; k + 1 < sp.size(); ++k) {
                        auto n1 = segN(k - 1), n2 = segN(k);
                        double qx = sp[k].x + n1.first * d, qy = sp[k].y + n1.second * d;
                        double px = sp[k].x + n2.first * d, py = sp[k].y + n2.second * d;
                        double bx = n1.first + n2.first, by = n1.second + n2.second, bl = std::hypot(bx, by);
                        double cosH = (bl > 1e-6) ? ((bx/bl)*n2.first + (by/bl)*n2.second) : 0.0;
                        if (bl > 1e-6 && cosH > 0.75) {
                            double sc = d / (bl * cosH);
                            bev.emplace_back((int)std::lround(sp[k].x + bx * sc), (int)std::lround(sp[k].y + by * sc));
                        } else {
                            bev.emplace_back((int)std::lround(qx), (int)std::lround(qy));
                            bev.emplace_back((int)std::lround(px), (int)std::lround(py));
                        }
                    }
                    auto nL = segN(sp.size() - 2);
                    bev.emplace_back((int)std::lround(sp.back().x + nL.first * d), (int)std::lround(sp.back().y + nL.second * d));
                    if (bev.size() >= 2) {
                        dc.SetPen(wxPen(wxColour(245, 170, 15), 4));
                        dc.DrawLines((int)bev.size(), bev.data());
                        for (size_t k = 0; k + 1 < sp.size(); ++k) {
                            double dx = sp[k+1].x - sp[k].x, dy = sp[k+1].y - sp[k].y, len = std::hypot(dx, dy);
                            if (len < 34.0) continue;
                            double ang = -std::atan2(dy, dx) * 180.0 / M_PI;
                            if (ang > 90.0) ang -= 180.0; else if (ang < -90.0) ang += 180.0;
                            double rad = -ang * M_PI / 180.0, nx = -dy / len, ny = dx / len;
                            wxString lbl = wxString::Format("%.0f km", len / docCoo->GetScalDoc());
                            wxSize ts = dc.GetTextExtent(lbl);
                            double mx = 0.5 * (sp[k].x + sp[k+1].x) + nx * 16.0, my = 0.5 * (sp[k].y + sp[k+1].y) + ny * 16.0;
                            int tx = (int)std::lround(mx - (ts.x * 0.5 * std::cos(rad) - ts.y * 0.5 * std::sin(rad)));
                            int ty = (int)std::lround(my - (ts.x * 0.5 * std::sin(rad) + ts.y * 0.5 * std::cos(rad)));
                            dc.SetTextForeground(wxColour(165, 95, 0)); dc.DrawRotatedText(lbl, tx, ty, ang);
                        }
                    }
                }
            }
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
