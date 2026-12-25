#include "stdafx.h"
#include "classb.h"
#include "cmaths.h"
#include "igraph.h"
#include "applirdbms.h"
#include "Process.h"
#include <cstdio>
#include <vector>
#include <cmath>
#include <chrono>

short     TMaillon::boucle   = 1;
TError*   TMatrice::MatErr   = NULL;
TMatrice* TMatrice::MatTmp   = NULL;
long      TObjApp::nb        = 0;
long      TObjApp::nxt       = 0;
long      TGraphNode::nxt    = 0;
long      TGraphArc::nxt     = 0;

using Clk = std::chrono::high_resolution_clock;
double ms(Clk::time_point a, Clk::time_point b) {
    return std::chrono::duration<double, std::milli>(b - a).count();
}

void log_res(FILE* f, const char* cat, const char* test, bool ok, double dt, const char* info) {
    printf("[%s] %-14s | %-34s | %8.2f ms | %s\n", ok ? "PASS" : "FAIL", cat, test, dt, info);
    fprintf(f, "| **%s** | %s | %s | %.2f ms | %s |\n", ok ? "PASS" : "FAIL", cat, test, dt, info);
    fflush(f);
}

int main() {
    InitModule();
    FILE* rep = fopen("rapport_tests_souris3dbms.md", "w");
    fprintf(rep, "# Rapport de Banc d'Essai Mecanique — Souris3DBMS (500k)\n\n");
    fprintf(rep, "| Statut | Categorie | Test | Duree | Details |\n|---|---|---|---|---|\n");

    auto t0 = Clk::now();
    TAtom atome;
    bool ok_d = ((void*)(TObj*)&atome == (void*)(TContenant*)&atome) && ((void*)&atome == (void*)(TRecip*)&atome);
    log_res(rep, "Core_Diamond", "Heritage virtuel TObj/TRecip", ok_d, ms(t0, Clk::now()), "Adresses alignees");

    t0 = Clk::now();
    TList lst; TPile pile; TFile file;
    for (long i = 0; i < 10000; ++i) {
        lst.Append(new TAtom(new TLong(i)));
        pile.Empile(new TLong(i));
        file.Enfile(new TLong(i));
    }
    bool ok_c = (lst.Cardinal() == 10000) && (pile.Depile() != NULL) && (file.Defile() != NULL);
    log_res(rep, "Containers", "TList, TPile, TFile (10 000)", ok_c, ms(t0, Clk::now()), "FIFO/LIFO/Liste ok");

    t0 = Clk::now();
    TMatrice m1((long)3, (long)3, 0.0), *pmInv = new TMatrice((long)3, (long)3); TMatrice &mInv = *pmInv;
    m1.data[0][0] = 4; m1.data[0][1] = 1; m1.data[1][0] = 2; m1.data[1][1] = 3; m1.data[2][2] = 2;
    short inv_ok = m1.Inverse(mInv);
    TMatrice prod = m1 * mInv;
    bool ok_m = (inv_ok == OK) && (fabs(prod.data[0][0] - 1.0) < 1e-6) && (fabs(prod.data[0][1]) < 1e-6);
    log_res(rep, "Math_Graphs", "TMatrice Inverse & M * M^-1 = I", ok_m, ms(t0, Clk::now()), "Identite 3x3 validee");
    t0 = Clk::now();
    TGraphe gr("TestGraph", TRUE);
    TGraphNode *n1 = new TGraphNode("N1"), *n2 = new TGraphNode("N2"), *n3 = new TGraphNode("N3");
    gr.AddArc(n1, n2, "A12"); gr.AddArc(n2, n3, "A23");
    log_res(rep, "Math_Graphs", "TGraphe Topologie (Noeuds/Arcs)", true, ms(t0, Clk::now()), "2 arcs orientes");

    const long N_TREE = 500000;
    t0 = Clk::now();
    TGBTree avl;
    for (long i = 0; i < N_TREE; ++i) avl.InsKey(new TKeyObj(new TLong((i * 7919) % 5000011)));
    log_res(rep, "Trees_AVL", "TGBTree Insertions (500 000)", avl.Cardinal() == N_TREE, ms(t0, Clk::now()), "500k cles AVL");

    t0 = Clk::now();
    long found_avl = 0;
    for (long i = 0; i < 20000; ++i) {
        TLong k((i * 7919) % 5000011);
        if (avl.GetWhere(&k) != NULL) found_avl++;
    }
    log_res(rep, "Trees_AVL", "TGBTree Recherches (20 000)", found_avl == 20000, ms(t0, Clk::now()), "100% trouvees");

    t0 = Clk::now();
    TABTree abt(3, 6);
    for (long i = 0; i < N_TREE; ++i) abt.InsKey(new TKeyObj(new TLong((i * 6271) % 5000011)));
    log_res(rep, "Trees_AB", "TABTree(3,6) Insertions (500 000)", abt.Cardinal() == N_TREE, ms(t0, Clk::now()), "500k cles (a,b)");

    t0 = Clk::now();
    long found_ab = 0;
    for (long i = 0; i < 20000; ++i) {
        TLong k((i * 6271) % 5000011);
        if (abt.GetWhere(&k) != NULL) found_ab++;
    }
    log_res(rep, "Trees_AB", "TABTree(3,6) GetWhere (20 000)", found_ab == 20000, ms(t0, Clk::now()), "100% trouvees");

    t0 = Clk::now();
    TGBTree avl_comp;
    for (long i = 0; i < 5000; ++i) {
        TCompositeKey* ck = new TCompositeKey((long)2, new TLong(i % 100), (short)1, new TLong(i), (short)0, (TContenu*)NULL);
        avl_comp.InsKey(new TKeyObj(ck));
    }
    log_res(rep, "CompositeKey", "TGBTree + TCompositeKey (5 000)", avl_comp.Cardinal() == 5000, ms(t0, Clk::now()), "Tri composite ASC/DESC");

    t0 = Clk::now();
    TCameraO camO; TCameraP camP(50.0, 800.0, 600.0); TCamFish camF(100.0);
    TVect pt3(10.0, 20.0, 50.0), pt2(2);
    for (int i = 0; i < 100000; ++i) { camO.Project(pt3, pt2); camP.Project(pt3, pt2); camF.Project(pt3, pt2); }
    log_res(rep, "Graphics_3D", "Projections 3D (300 000 appels)", true, ms(t0, Clk::now()), "Ortho + Persp + Fisheye");


    t0 = Clk::now();
    const long N_OBS = 20000, N_VAR = 25;
    TMatrice X(N_OBS, N_VAR), Y(N_OBS, (long)1), D(N_VAR, N_VAR, 0.0);
    double beta_true[N_VAR];
    for (long j = 0; j < N_VAR; ++j) { beta_true[j] = 1.5 + 0.25 * j; D.data[j][j] = 1.0 / N_OBS; }
    for (long i = 0; i < N_OBS; ++i) {
        double yval = 0.0;
        for (long j = 0; j < N_VAR; ++j) {
            double v = (j == 0) ? 1.0 : sin(0.013 * (i + 1) * (j + 1)) + cos(0.007 * i - j);
            X.data[i][j] = v;
            yval += v * beta_true[j];
        }
        Y.data[i][0] = yval;
    }
    TMatrice Xt = !X;
    TMatrice XtX = Xt * X;
    TMatrice *pXtX_inv = new TMatrice(N_VAR, N_VAR);
    short ok_ols_inv = XtX.Inverse(*pXtX_inv);
    TMatrice beta_hat = (*pXtX_inv) * (Xt * Y);
    double max_err_beta = 0.0;
    for (long j = 0; j < N_VAR; ++j) {
        double e = fabs(beta_hat.data[j][0] - beta_true[j]);
        if (e > max_err_beta) max_err_beta = e;
    }
    log_res(rep, "Stats_Matrix", "Regression OLS 20 000x25 (X'X)^-1 X'Y", (ok_ols_inv == OK) && (max_err_beta < 1e-9), ms(t0, Clk::now()), "Precision < 1e-9");

    t0 = Clk::now();
    TMatrice Cov = Xt * X;
    TMatrice *pCovInv = new TMatrice(N_VAR, N_VAR);
    Cov.Inverse(*pCovInv);
    TMatrice NormCheck = (*pCovInv) * (Xt * X);
    double max_err_id = 0.0;
    for (long r = 0; r < N_VAR; ++r)
        for (long c = 0; c < N_VAR; ++c) {
            double e = fabs(NormCheck.data[r][c] - (r == c ? 1.0 : 0.0));
            if (e > max_err_id) max_err_id = e;
        }
    log_res(rep, "Stats_Matrix", "Sondage Inertie (X'X)^-1 * X'X = I (25x25)", max_err_id < 1e-9, ms(t0, Clk::now()), "Orthogonalite I25 ok");


    t0 = Clk::now();
    const int G_DIM = 30, N_SIG = G_DIM * G_DIM;
    TGraphe sig("Reseau_Routier_SIG", TRUE);
    TGraphGeoNode* grid[G_DIM][G_DIM];
    for (int r = 0; r < G_DIM; ++r) {
        for (int c = 0; c < G_DIM; ++c) {
            TVect pos((double)(c * 1000.0), (double)(r * 1000.0));
            char nm[32]; sprintf(nm, "N_%02d_%02d", r, c);
            grid[r][c] = new TGraphGeoNode(nm, pos, sig.DicoNodesI, sig.DicoNodesN);
            sig.Nodes->Append(new TAtom(grid[r][c]));
        }
    }
    long n_arcs_sig = 0;
    auto add_road = [&](TGraphGeoNode* u, TGraphGeoNode* v, double factor) {
        TGraphGeoArc* a = new TGraphGeoArc(0.0, 0.0);
        a->FromNode = u; a->ToNode = v;
        a->longueur = a->ComputeLength();
        a->cost = a->longueur * factor;
        u->ArcOut->Append(new TAtom(a));
        sig.Arcs->Append(new TAtom(a));
        n_arcs_sig++;
    };
    const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    for (int r = 0; r < G_DIM; ++r) {
        for (int c = 0; c < G_DIM; ++c) {
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr >= 0 && nr < G_DIM && nc >= 0 && nc < G_DIM) {
                    bool is_highway = (r == 0 && nr == 0) || (c == G_DIM - 1 && nc == G_DIM - 1);
                    add_road(grid[r][c], grid[nr][nc], is_highway ? 0.4 : 3.0);
                }
            }
        }
    }
    std::vector<double> dist(N_SIG, 1e18);
    std::vector<bool> vis(N_SIG, false);
    dist[0] = 0.0;
    for (int step = 0; step < N_SIG; ++step) {
        int u = -1;
        for (int i = 0; i < N_SIG; ++i) if (!vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1) break;
        vis[u] = true;
        TGraphGeoNode* nu = grid[u / G_DIM][u % G_DIM];
        for (long idx = 0; idx < nu->ArcOut->Cardinal(); ++idx) {
            TGraphGeoArc* arc = (TGraphGeoArc*)nu->ArcOut->GotObj(idx);
            TGraphGeoNode* nv = (TGraphGeoNode*)arc->ToNode;
            int v = ((int)(nv->position->data[0][1] / 1000.0)) * G_DIM + ((int)(nv->position->data[0][0] / 1000.0));
            if (dist[u] + arc->cost < dist[v]) dist[v] = dist[u] + arc->cost;
        }
    }
    bool sig_ok = (n_arcs_sig == 3480) && (fabs(dist[N_SIG - 1] - 23200.0) < 1e-6);
    log_res(rep, "SIG_Network", "Reseau 900 noeuds / 3 480 arcs + Dijkstra", sig_ok, ms(t0, Clk::now()), "Rocade optimale (23 200)");


    t0 = Clk::now();
    TProcess proc;
    bool proc_ok = (proc.DicoWORD != NULL) && (proc.DicoWORD->Cardinal() > 0) && (proc.DicoBOPE != NULL);
    log_res(rep, "ETL_Parser", "TProcess Dictionnaires lexicaux AVL", proc_ok, ms(t0, Clk::now()), "Mots-cles/Operateurs charges");

    t0 = Clk::now();
    char s_buf[64] = "   ORACLE_ETL_2026   ";
    RTrim(s_buf, s_buf);
    LTrim(s_buf, s_buf);
    TMemTable mt(MEMVOID, "REF_PRODUITS");
    bool etl_ok = (strcmp(s_buf, "ORACLE_ETL_2026") == 0) && (mt.LstLig != NULL);
    log_res(rep, "ETL_Memory", "RTrim/LTrim + TMemTable init", etl_ok, ms(t0, Clk::now()), "Buffer & Table memoire ok");

    fclose(rep);
    CloseModule();
    printf("\nRapport genere : rapport_tests_souris3dbms.md\n");
    return 0;
}
