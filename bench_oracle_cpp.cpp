#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <vector>
#include "stdafx.h"
#include "Classb.h"
#include "cmaths.h"
#include "noyau_bridge.h"


int main() {
    using Clk = std::chrono::high_resolution_clock;
    auto ms = [](Clk::time_point a, Clk::time_point b) {
        return std::chrono::duration<double, std::milli>(b - a).count();
    };

    printf("=== BENCHMARK ORACLE 23ai -> Souris3DBMS (via libnoyau.so) ===\n");

    std::vector<NoyauBenchRow> rows;
    const char* sql = "SELECT id_ligne, code_cat, libelle, montant FROM BENCH_DATA";

    auto t0 = Clk::now();
    bool ok = NoyauBridge::FetchBenchData("dso_test", "DsoTest123", "FREEPDB1", sql, rows);
    double t_fetch = ms(t0, Clk::now());

    long n_rows = static_cast<long>(rows.size());
    double throughput = (t_fetch > 0.0) ? (n_rows / (t_fetch / 1000.0)) : 0.0;
    printf("[1] FetchBenchData (Pro*C)     : %ld lignes | %.2f ms | %.0f lignes/s\n",
           n_rows, t_fetch, throughput);
    if (!ok || n_rows == 0) return 1;

    t0 = Clk::now();
    TGBTree avl;
    for (long i = 0; i < n_rows; ++i) {
        avl.InsKey(new TKeyObj(new TLong(rows[i].id_ligne)));
    }
    double t_avl = ms(t0, Clk::now());
    printf("[2] Indexation TGBTree (AVL)   : %ld cles   | %.2f ms\n",
           (long)avl.Cardinal(), t_avl);

    t0 = Clk::now();
    TMatrice M(n_rows, (long)2);
    double somme = 0.0;
    for (long i = 0; i < n_rows; ++i) {
        M.data[i][0] = (double)rows[i].id_ligne;
        M.data[i][1] = rows[i].montant;
        somme += rows[i].montant;
    }
    double t_mat = ms(t0, Clk::now());
    printf("[3] Chargement TMatrice (%ldx2): %.2f ms | Somme montants = %.2f\n",
           n_rows, t_mat, somme);

    return (n_rows == 50000) ? 0 : 2;
}
