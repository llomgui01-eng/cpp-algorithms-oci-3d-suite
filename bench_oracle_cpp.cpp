#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include "noyau_bridge.h"
#include "cmaths.h"

static long get_rss_kb() {
    FILE* f = fopen("/proc/self/status", "r");
    if (!f) return -1;
    char line[256];
    long rss = -1;
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "VmRSS:", 6) == 0) {
            sscanf(line + 6, "%ld", &rss);
            break;
        }
    }
    fclose(f);
    return rss;
}

int main() {
    using Clk = std::chrono::high_resolution_clock;
    auto ms = [](Clk::time_point a, Clk::time_point b) {
        return std::chrono::duration<double, std::milli>(b - a).count();
    };

    printf("=== COMPARATIF MEMVOID vs MEMOBJE (ORACLE 23ai -> Souris3DBMS) ===\n");

    TObjRDBMS app;
    app.TbLect = new TList();
    app.Log = new TFichier();
    const char* sql = "SELECT id_ligne, code_cat, libelle, montant FROM BENCH_DATA";

    long rss_base = get_rss_kb();

    // 1. Mode MEMVOID (pointeurs C void** encapsules dans TLineVoid)
    auto t0 = Clk::now();
    TLectNoyau lectV(&app, "dso_test", "DsoTest123", "FREEPDB1", sql);
    TMemTable* mtV = lectV.LoadTable(MEMVOID, (char*)"ID_LIGNE", (char*)"CODE_CAT", NULL);
    double t_void = ms(t0, Clk::now());
    long rss_void = get_rss_kb();
    long n_void = (mtV && mtV->LstLig) ? mtV->LstLig->Cardinal() : 0;
    printf("[1] Mode MEMVOID (TLineVoid) : %ld lignes | %.2f ms (%.0f l/s) | Delta RSS = +%.2f Mo\n",
           n_void, t_void, n_void / (t_void / 1000.0), (rss_void - rss_base) / 1024.0);
    delete mtV;

    long rss_mid = get_rss_kb();

    // 2. Mode MEMOBJE (objets C++ complets TLineObj : TReel / TString)
    t0 = Clk::now();
    TLectNoyau lectO(&app, "dso_test", "DsoTest123", "FREEPDB1", sql);
    TMemTable* mtO = lectO.LoadTable(MEMOBJE, (char*)"ID_LIGNE", (char*)"CODE_CAT", NULL);
    double t_obje = ms(t0, Clk::now());
    long rss_obje = get_rss_kb();
    long n_obje = (mtO && mtO->LstLig) ? mtO->LstLig->Cardinal() : 0;
    printf("[2] Mode MEMOBJE (TLineObj)  : %ld lignes | %.2f ms (%.0f l/s) | Delta RSS = +%.2f Mo\n",
           n_obje, t_obje, n_obje / (t_obje / 1000.0), (rss_obje - rss_mid) / 1024.0);

    double target_id = 42424.0;
    t0 = Clk::now();
    TList* found = mtO->FindLine(FALSE, 1, (char*)"ID_LIGNE", &target_id);
    double t_find = ms(t0, Clk::now());
    long n_found = found ? found->Cardinal() : 0;
    printf("[3] FindLine(ID_LIGNE=42424) : %ld trouvee en %.4f ms\n", n_found, t_find);
    delete found;
    delete mtO;

    return (n_void == 50000 && n_obje == 50000 && n_found == 1) ? 0 : 2;
}
