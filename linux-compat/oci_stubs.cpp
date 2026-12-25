#include "ociapr.h"
#include <cstring>
const char* oci_func_tab[128] = {"OCI_STUB"};
extern "C" {
#ifndef REAL_ORACLE_OCI
sword olog(Lda_Def *lda, ub1*, text*, sword, text*, sword, text*, sword, ub4) { if(lda) memset(lda,0,sizeof(*lda)); return 0; }
sword ologof(Lda_Def*) { return 0; }
sword oopen(Cda_Def *cda, Lda_Def*, text*, sword, sword, text*, sword) { if(cda) memset(cda,0,sizeof(*cda)); return 0; }
sword oclose(Cda_Def*) { return 0; }
sword oparse(Cda_Def*, text*, sb4, sword, ub4) { return 0; }
sword obndrn(Cda_Def*, sword, ub1*, sword, sword, sword, sb2*, text*, sword, sword) { return 0; }
sword obndrv(Cda_Def*, text*, sword, ub1*, sword, sword, sword, sb2*, text*, sword, sword) { return 0; }
sword odefin(Cda_Def*, sword, ub1*, sword, sword, sword, sb2*, text*, sword, sword, ub2*, ub2*) { return 0; }
sword odescr(Cda_Def*, sword, sb4 *ds, sb2 *dt, sb1*, sb4*, sb4*, sb2*, sb2*, sb2*) { if(ds)*ds=10; if(dt)*dt=1; return 0; }
sword oexec(Cda_Def*) { return 0; }
sword ofetch(Cda_Def *cda) { if(cda) cda->rc = 1403; return 1403; }
sword oerhms(Lda_Def*, sb2, text *buf, sword sz) { if(buf && sz>0) strncpy((char*)buf, "ORA-0000: stub", sz-1); return 0; }
sword ocom(Lda_Def*) { return 0; }
sword orol(Lda_Def*) { return 0; }
sword osql3(Cda_Def*, text*, sword) { return 0; }
#endif
}
extern "C" {
sword obndra(Cda_Def*, text*, sword, ub1*, sword, sword, sword, sb2*, ub2*, ub2*, ub4, ub4*, text*, sword, sword) { return 0; }
sword oexn(Cda_Def*, sword, sword) { return 0; }
sword ofen(Cda_Def *cda, sword) { if(cda) cda->rc = 1403; return 1403; }
}
#include "stdafx.h"
#include "applirdbms.h"
TLectG* TObjRDBMS::FindLectG(char*) { return NULL; }
