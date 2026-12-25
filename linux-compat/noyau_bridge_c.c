#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "noyau_util.h"

typedef void (*NoyauRowCallback)(long id_ligne, const char* code_cat, const char* libelle, double montant, void* user_data);

int noyau_fetch_bench_c(const char* user, const char* pass, const char* db,
                        const char* sql, NoyauRowCallback cb, void* user_data) {
    DSO_xGen Gen;
    memset(&Gen, 0, sizeof(DSO_xGen));
    UTI_LECT* l1 = NULL;

    char arg0[] = "souris3dbms_bridge";
    char arg1[512];
    snprintf(arg1, sizeof(arg1),
             "/user=%s/passwd=%s/base=%s/module=BENCH/app=SOURIS3/date=25-12-2026:13.00/source=ORACLE/heure=2359/delai=1/oramod=1/trace=0",
             user, pass, db);
    char* argv[] = { arg0, arg1 };

    if (DSO_InitApp(&Gen, "/user/passwd/base/module/app/date/source/heure/delai/oramod/trace", 2, argv) != OK) {
        fprintf(stderr, "[NoyauBridge] Echec DSO_InitApp\n");
        DSO_FinApp(&Gen);
        return -1;
    }

    if (UtiLectCreateFAuto(Gen.MainUname, Gen.MainPassw, Gen.MainInsta,
                           &l1, &Gen, (char*)sql, "LECT_BENCH") != OK) {
        fprintf(stderr, "[NoyauBridge] Echec UtiLectCreateFAuto\n");
        DSO_FinApp(&Gen);
        return -2;
    }

    while (l1->FetchOrRead(l1) == OK) {
        int r = l1->Curline;
        long id_ligne = 0;
        const char* code_cat = "";
        const char* libelle = "";
        double montant = 0.0;

        if (l1->Data[r][0]) {
            id_ligne = (l1->FmtI[0].Type == ORA_FLO)
                ? (long)(*(double*)l1->Data[r][0])
                : (*(long*)l1->Data[r][0]);
        }
        if (l1->Data[r][1]) code_cat = (const char*)l1->Data[r][1];
        if (l1->Data[r][2]) libelle  = (const char*)l1->Data[r][2];
        if (l1->Data[r][3]) {
            montant = (l1->FmtI[3].Type == ORA_FLO)
                ? (*(double*)l1->Data[r][3])
                : (double)(*(long*)l1->Data[r][3]);
        }

        cb(id_ligne, code_cat, libelle, montant, user_data);
    }

    DSO_FinApp(&Gen);
    return 0;
}
