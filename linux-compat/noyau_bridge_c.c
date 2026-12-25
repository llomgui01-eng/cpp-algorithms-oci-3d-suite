#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "noyau_util.h"

typedef struct {
    DSO_xGen Gen;
    UTI_LECT* l1;
    int initialized;
} NoyauCursorHandle;

void* noyau_cursor_open(const char* user, const char* pass, const char* db,
                        const char* sql, int* out_nchp) {
    NoyauCursorHandle* h = (NoyauCursorHandle*)calloc(1, sizeof(NoyauCursorHandle));
    if (!h) return NULL;

    char arg0[] = "souris3dbms_bridge";
    char arg1[512];
    snprintf(arg1, sizeof(arg1),
             "/user=%s/passwd=%s/base=%s/module=BENCH/app=SOURIS3/date=25-12-2026:13.00/source=ORACLE/heure=2359/delai=1/oramod=1/trace=0",
             user, pass, db);
    char* argv[] = { arg0, arg1 };

    if (DSO_InitApp(&h->Gen, "/user/passwd/base/module/app/date/source/heure/delai/oramod/trace", 2, argv) != OK) {
        DSO_FinApp(&h->Gen);
        free(h);
        return NULL;
    }
    h->initialized = 1;

    if (UtiLectCreateFAuto(h->Gen.MainUname, h->Gen.MainPassw, h->Gen.MainInsta,
                           &h->l1, &h->Gen, (char*)sql, "LECT_GENERIC") != OK) {
        DSO_FinApp(&h->Gen);
        free(h);
        return NULL;
    }

    if (out_nchp) *out_nchp = h->l1->Nchp;
    return h;
}

int noyau_cursor_col_meta(void* handle, int col, char* out_name, int name_sz, int* out_type, int* out_lng) {
    NoyauCursorHandle* h = (NoyauCursorHandle*)handle;
    if (!h || !h->l1 || col < 0 || col >= h->l1->Nchp) return -1;
    if (out_name && name_sz > 0) {
        strncpy(out_name, h->l1->FmtI[col].Name ? h->l1->FmtI[col].Name : "", name_sz - 1);
        out_name[name_sz - 1] = '\0';
    }
    if (out_type) *out_type = h->l1->FmtI[col].Type;
    if (out_lng)  *out_lng  = h->l1->FmtI[col].Lng;
    return 0;
}

int noyau_cursor_fetch(void* handle, void** out_row_ptrs) {
    NoyauCursorHandle* h = (NoyauCursorHandle*)handle;
    if (!h || !h->l1) return KO;

    int st = h->l1->FetchOrRead(h->l1);
    if (st != OK) return st;

    int r = h->l1->Curline;
    for (int c = 0; c < h->l1->Nchp; ++c) {
        out_row_ptrs[c] = h->l1->Data[r][c];
    }
    return OK;
}

void noyau_cursor_close(void* handle) {
    NoyauCursorHandle* h = (NoyauCursorHandle*)handle;
    if (!h) return;
    if (h->initialized) {
        DSO_FinApp(&h->Gen);
    }
    free(h);
}
