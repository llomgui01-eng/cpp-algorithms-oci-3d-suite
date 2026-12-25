#ifndef NOYAU_BRIDGE_H
#define NOYAU_BRIDGE_H

#include "stdafx.h"
#include "Classb.h"
#include "applirdbms.h"

class TLectNoyau : public TLectG {
private:
    void* handle_;
    bool opened_;

public:
    TLectNoyau(TObjRDBMS* app, const char* user, const char* pass, const char* db, const char* sql);
    virtual ~TLectNoyau();

    bool IsOpen() const { return opened_; }
    virtual int FetchOrRead() override;
    virtual short UtiWrite(short evnS, short status) override { return KO; }
    virtual TContenu* GetLineAddr() override { return NULL; }
};

#endif
