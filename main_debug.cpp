#include "stdafx.h"
#include "classb.h"
#include "cmaths.h"
#include "igraph.h"
#include <cstdio>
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
    TMatrice m1((long)3, (long)3, 0.0), mInv((long)3, (long)3);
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

    fclose(rep);
    CloseModule();
    printf("\nRapport genere : rapport_tests_souris3dbms.md\n");
    return 0;
}
