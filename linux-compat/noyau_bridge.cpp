#include "noyau_bridge.h"
#include <cstdlib>
#include <cstring>

extern "C" {
    void* noyau_cursor_open(const char* user, const char* pass, const char* db,
                            const char* sql, int* out_nchp);
    int noyau_cursor_col_meta(void* handle, int col, char* out_name, int name_sz, int* out_type, int* out_lng);
    int noyau_cursor_fetch(void* handle, void** out_row_ptrs);
    void noyau_cursor_close(void* handle);
}

TLectNoyau::TLectNoyau(TObjRDBMS* app, const char* user, const char* pass, const char* db, const char* sql)
    : TLectG(app, 1, (char*)"NOYAU"), handle_(NULL), opened_(false) {
    this->pGen = app;
    this->TypeLecture = FETCH;
    this->FirstTme = 1;
    std::strcpy(this->ReqName, "NOYAU");
    this->poslect = 0;
    this->Nchp = 0;
    this->NfmtI = 0;
    this->NfmtO = 0;
    this->FmtI = NULL;
    this->FmtO = NULL;
    this->Data = NULL;
    this->NbLine = 0;
    this->CurLine = 0;
    this->SDat = NULL;
    this->NRupt = 0;
    this->nfilters = 0;
    this->TreeCond = NULL;
    this->CTLLink = NULL;
    this->WHEN = NULL;
    this->Bad = NULL;
    this->Dis = NULL;

    int nchp = 0;
    handle_ = noyau_cursor_open(user, pass, db, sql, &nchp);
    if (!handle_ || nchp <= 0) {
        this->status = KO;
        return;
    }

    this->Nchp = static_cast<short>(nchp);
    this->NfmtI = static_cast<short>(nchp);
    this->FmtI = static_cast<UTI_TYPI*>(std::calloc(nchp, sizeof(UTI_TYPI)));
    this->Data = static_cast<void**>(std::calloc(nchp, sizeof(void*)));

    for (int c = 0; c < nchp; ++c) {
        char cname[64] = {0};
        int ctype = 0, clng = 0;
        noyau_cursor_col_meta(handle_, c, cname, sizeof(cname), &ctype, &clng);
        this->FmtI[c].Name = strdup(cname);
        this->FmtI[c].Type = static_cast<short>(ctype);
        this->FmtI[c].Lng  = clng;
    }

    this->status = OK;
    opened_ = true;
}

TLectNoyau::~TLectNoyau() {
    if (handle_) {
        noyau_cursor_close(handle_);
        handle_ = NULL;
    }
    if (this->FmtI) {
        for (int c = 0; c < this->Nchp; ++c) {
            if (this->FmtI[c].Name) std::free(this->FmtI[c].Name);
        }
        std::free(this->FmtI);
        this->FmtI = NULL;
    }
    if (this->Data) {
        std::free(this->Data);
        this->Data = NULL;
    }
}

int TLectNoyau::FetchOrRead() {
    if (!opened_ || !handle_) return FIN;
    int st = noyau_cursor_fetch(handle_, this->Data);
    if (st == OK) {
        this->NbLine++;
        this->CurLine = this->NbLine - 1;
        this->status = OK;
        return OK;
    }
    this->status = FIN;
    return FIN;
}
