#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include "stdafx.h"
#include "Classb.h"
#include "applirdbms.h"

int main() {
    using Clk = std::chrono::high_resolution_clock;
    auto ms = [](Clk::time_point a, Clk::time_point b) {
        return std::chrono::duration<double, std::milli>(b - a).count();
    };

    printf("=== BENCHMARK ORACLE 23ai RDBMS C++ (Souris3DBMS) ===\n");
    TObjRDBMS app;
    TConnection *cnx = new TConnection();
    auto t0 = Clk::now();
    sword st = cnx->Connect(&app, (char*)"dso_test", (char*)"DsoTest123", (char*)"FREEPDB1");
    double t_cnx = ms(t0, Clk::now());
    printf("[1] Connexion OCI7 Oracle 23ai : status=%d | %.2f ms\n", (int)st, t_cnx);
    if (st != OK && st != 0) return 1;

    t0 = Clk::now();
    char sql[] = "SELECT id_ligne, code_cat, libelle, montant FROM BENCH_DATA";
    TMemTable *tbl = cnx->LoadTable(MEMVOID, sql);
    double t_load = ms(t0, Clk::now());
    long n_rows = (tbl && tbl->LstLig) ? tbl->LstLig->Cardinal() : 0;
    double throughput = (t_load > 0.0) ? (n_rows / (t_load / 1000.0)) : 0.0;
    printf("[2] LoadTable(BENCH_DATA)      : %ld lignes | %.2f ms | %.0f lignes/s\n",
           n_rows, t_load, throughput);

    cnx->disconnect();
    return (n_rows == 50000) ? 0 : 2;
}
