#ifndef NOYAU_BRIDGE_H
#define NOYAU_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DSO_SCur DSO_SCur;
typedef struct DSO_UTI_LECT DSO_UTI_LECT;

int       oracle_connect(DSO_SCur *Cur);
DSO_SCur* NewCursor(DSO_UTI_LECT *pLect, char *user, char *pass, char *base, char *DynStmt);
int       OpenCursor(DSO_SCur *Cur);
int       FetchLine(DSO_UTI_LECT *pTLect);
int       CloseCursor(DSO_SCur *Cur, short should_release, short should_commit);
char*     SysGetDateTime(void);

#ifdef __cplusplus
}
#endif
#endif
